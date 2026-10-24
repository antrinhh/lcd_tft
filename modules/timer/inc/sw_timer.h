#ifndef _SW_TIMER_H_
#define _SW_TIMER_H_

#include <stdint.h>

typedef struct sw_timer_handle sw_timer_handle_t;
typedef void (*sw_timer_cb_t)(void);

struct sw_timer_handle
{
    sw_timer_handle_t *next;
    uint32_t delta;
    sw_timer_cb_t callback;
};

int sw_timer_backend_init(void);
int sw_timer_start(sw_timer_handle_t *handle, uint32_t timeout, sw_timer_cb_t callback);
int sw_timer_stop(sw_timer_handle_t *handle);
int sw_timer_is_running(sw_timer_handle_t *handle);
void timer_irq_process(void);

#endif // _SW_TIMER_H_