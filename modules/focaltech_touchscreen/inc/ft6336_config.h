#ifndef _FT6336_CONFIG_H_
#define _FT6336_CONFIG_H_

#include "stm32h523xx.h"
#include "i2c.h"

#define FTS_IRQ_PORT GPIOB
#define FTS_IRQ_PIN GPIO_PIN_5

#define FTS_RST_PORT GPIOB
#define FTS_RST_PIN GPIO_PIN_4

extern I2C_HandleTypeDef hi2c1;
#define FTS_I2C_HANDLE hi2c1

#endif // _FT6336_CONFIG_H_