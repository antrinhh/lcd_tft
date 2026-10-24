#ifndef _FT6336_H_
#define _FT6336_H_

#include <stdint.h>
#include "ft6336_core.h"
#include "i2c_wrapper.h"

typedef struct
{
    uint16_t x;
    uint16_t y;
    uint8_t id;
    uint8_t flag;
} fts_data_t;

typedef struct
{
    i2c_handle_t i2c;
    fts_data_t data[FTS_MAX_TOUCH];
    uint8_t touch_num;
} fts_t;

void fts_init(void);
void fts_enable_irq(void);
void fts_disable_irq(void);
int fts_get_data(fts_t *data);

#endif // _FT6336_H_