#include <string.h>
#include "ft6336.h"
#include "ft6336_config.h"
#include "log.h"
#include "sw_timer.h"
#include "touch_core.h"

#define INVALID_ID 0x0F

static fts_t fts_core_data;
static volatile bool irq_flag = false;

void fts_disable_irq(void)
{
    HAL_NVIC_DisableIRQ(EXTI5_IRQn);
}

void fts_enable_irq(void)
{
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

static void set_irq_flag(bool value)
{
    irq_flag = value;
}

bool get_irq_flag(void)
{
    return irq_flag;
}

void fts_irq_handler(void)
{
    set_irq_flag(true);
    fts_disable_irq();
}

static void fts_irq_handled(void)
{
    set_irq_flag(false);
    fts_enable_irq();
}

static int fts_read_reg_data(void)
{
    uint8_t buff[FTS_DATA_LENGTH];
    int ret = i2c_read_bytes(&fts_core_data.i2c, FTS_DATA_REG_START, buff, sizeof(buff));
    if (ret)
    {
        LOG_DEBUG("i2c read failed");
        return -1;
    }
    uint8_t touch_num = buff[0] & 0x0F;
    if (touch_num > FTS_MAX_TOUCH)
    {
        LOG_DEBUG("Invalid touch num");
        return -1;
    }
    fts_core_data.touch_num = touch_num;
    for (int i = 0; i < FTS_MAX_TOUCH; i++)
    {
        const uint8_t *datain = &buff[1 + FTS_DATA_BULK * i];
        fts_core_data.data[i].flag = (datain[0] >> 6) & 0x03;
        fts_core_data.data[i].id = (datain[2] >> 4) & 0x0F;
        fts_core_data.data[i].x = ((datain[0] & 0x0F) << 8) | datain[1];
        fts_core_data.data[i].y = ((datain[2] & 0x0F) << 8) | datain[3];
    }
    return 0;
}

static void fts_parse_data(void)
{
    // read data point base on touch num and decide to push to queue
    for (int i = 0; i < FTS_MAX_TOUCH; i++)
    {
        const fts_data_t *data = &fts_core_data.data[i];
        if (data->flag == FTS_NONE || data->id == INVALID_ID)
        {
            continue;
        }
        touch_raw_data_t rdata = {.pos = {.x = data->x, .y = data->y},
                                  .flag = data->flag,
                                  .id = data->id};
        touch_data_collector(rdata);
    }
}

void fts_get_data_report()
{
    int ret = fts_read_reg_data();
    if (ret)
    {
        LOG_DEBUG("Read data from registers failed");
    }
    else
    {
        fts_parse_data();
    }
    fts_irq_handled();
}