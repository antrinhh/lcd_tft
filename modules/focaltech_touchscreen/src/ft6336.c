#include <string.h>
#include "ft6336.h"
#include "ft6336_config.h"
#include "log.h"

static fts_t fts_core_data;

void fts_disable_irq(void)
{
    HAL_NVIC_DisableIRQ(EXTI5_IRQn);
}

void fts_enable_irq(void)
{
    __HAL_GPIO_EXTI_CLEAR_IT(FTS_IRQ_PIN);
    HAL_NVIC_ClearPendingIRQ(EXTI5_IRQn);
    HAL_NVIC_EnableIRQ(EXTI5_IRQn);
}

static void fts_reset(void)
{
    HAL_GPIO_WritePin(FTS_RST_PORT, FTS_RST_PIN, GPIO_PIN_RESET);
    HAL_Delay(5);
    HAL_GPIO_WritePin(FTS_RST_PORT, FTS_RST_PIN, GPIO_PIN_SET);
    HAL_Delay(300);

    LOG_INFO("fts reset");
}

void fts_init(void)
{
    fts_core_data.i2c.address = FTS_ADDRESS;
    fts_core_data.i2c.handle = &FTS_I2C_HANDLE;

    fts_reset();

    LOG_INFO("fts init done");
}

static int fts_read_reg_data(void)
{
    uint8_t buff[FTS_DATA_LENGTH];
    memset(buff, 0, sizeof(buff));
    int ret = i2c_read_bytes(fts_core_data.i2c.handle, FTS_DATA_REG_START, buff, sizeof(buff));
    if (ret)
    {
        LOG_DEBUG("i2c read failed");
        return -1;
    }
    fts_core_data.touch_num = buff[0] & 0x0F;
    for (int i = 0; i < FTS_MAX_TOUCH; i++)
    {
        uint8_t *datain = &buff[1 + FTS_DATA_BULK * i];
        fts_core_data.data[i].flag = (datain[0] >> 6) & 0x03;
        fts_core_data.data[i].id = (datain[2] >> 4) & 0x0F;
        fts_core_data.data[i].x = ((datain[0] & 0x0F) << 8) | datain[1];
        fts_core_data.data[i].y = ((datain[2] & 0x0F) << 8) | datain[3];
    }
    return 0;
}

void fts_get_data(uint8_t *touch_num, fts_data_t *out_data)
{
    if (touch_num == NULL || out_data == NULL)
    {
        return;
    }
    int ret = fts_read_reg_data();
    if (ret)
    {
        LOG_DEBUG("Read data failed");
        return;
    }
    *touch_num = fts_core_data.touch_num;
    memcpy(out_data, fts_core_data.data, sizeof(fts_core_data.data));
}