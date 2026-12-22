#include <stdio.h>
#include "app.h"
#include "log.h"
#include "ft6336.h"
#include "sw_timer.h"
#include "touch_core.h"

void app_init(void)
{
    log_info("\n\n\n");
    log_info("App init");
    fts_init();
    sw_timer_init();
    touch_core_init();
}

void app_process(void)
{
    if (get_irq_flag())
    {
        // process data with input touch
        fts_get_data_report();
    }
    if (get_event_flag())
    {
        LOG_DEBUG("Processing event");
        touch_core_process_event();
    }
}