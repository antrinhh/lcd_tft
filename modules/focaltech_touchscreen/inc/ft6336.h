#ifndef _FT6336_H_
#define _FT6336_H_

#include <stdbool.h>
#include <stdint.h>
#include "ft6336_core.h"
#include "i2c_wrapper.h"

typedef enum
{
    FTS_DOWN,
    FTS_UP,
    FTS_CONTACT,
    FTS_NONE,
} fts_flag_t;

typedef struct
{
    uint16_t x;
    uint16_t y;
    uint8_t id;
    fts_flag_t flag;
} fts_data_t;

typedef struct
{
    i2c_handle_t i2c;
    fts_data_t data[FTS_MAX_TOUCH];
    uint8_t touch_num;
} fts_t;

bool get_irq_flag(void);
void fts_irq_handler(void);
void fts_init(void);
void fts_enable_irq(void);
void fts_disable_irq(void);
void fts_get_data_report(void);

#endif // _FT6336_H_