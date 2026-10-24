#include "sw_timer.h"
#include "log.h"

static sw_timer_handle_t *timer_head;
static volatile uint32_t last_count;

int sw_timer_init(void)
{
    timer_head = NULL;
    last_count = 0;
    // should be init hardware backend timer
}

static void set_timer_compare(void)
{
    if (timer_head == NULL)
    {
        return;
    }
    uint32_t next_time = last_count + timer_head->delta;
    // HAL set timer
}

static void update_delta_list(void)
{
    // uint32_t current_time  = get_timer();
    uint32_t count_update = current_time - last_count;
    sw_timer_handle_t *local = timer_head;
    while (local != NULL && count_update > 0)
    {
        if (count_update < local->delta)
        {
            local->delta -= count_update;
            break;
        }
        count_update -= local->delta;
        local->delta = 0;
        local = local->next;
    }
    last_count = current_time;
}

void timer_irq_process(void)
{
    update_delta_list();
    while (timer_head != NULL && timer_head->delta == 0)
    {
        sw_timer_handle_t *local = timer_head;
        sw_timer_cb_t callback = local->callback;
        timer_head = local->next;
        local->next = NULL;
        if (callback)
        {
            callback();
        }
        update_delta_list();
    }
    set_timer_compare();
}

static int create_timer(sw_timer_handle_t *handle, uint32_t timeout, sw_timer_cb_t callback)
{
    if (handle == NULL)
    {
        LOG_DEBUG("NULL handle");
        return -1;
    }
    update_delta_list();
    if (timer_head != NULL)
    {
        sw_timer_handle_t *prev = NULL;
        sw_timer_handle_t *current = timer_head;
        while (current != NULL && timeout >= current->delta)
        {
            timeout -= current->delta;
            prev = current;
            current = current->next;
        }
        if (prev != NULL)
        {
            prev->next = handle;
        }
        else
        {
            timer_head = handle;
        }
        if (current != NULL)
        {
            current->delta -= timeout;
        }
        handle->next = current;
    }
    else
    {
        timer_head = handle;
        handle->next = NULL;
    }
    handle->delta = timeout;
    handle->callback = callback;
    if (handle == timer_head)
    {
        set_timer_compare();
    }
    return 0;
}

int sw_timer_is_running(sw_timer_handle_t *handle)
{
    if (handle == NULL)
    {
        return 0;
    }
    sw_timer_handle_t *local = timer_head;
    while (local != NULL)
    {
        if (local == handle)
        {
            return 1;
        }
        local = local->next;
    }
    return 0;
}

int sw_timer_start(sw_timer_handle_t *handle, uint32_t timeout, sw_timer_cb_t callback)
{
    if (handle == NULL || callback == NULL)
    {
        return -1;
    }
    if (sw_timer_is_running(handle))
    {
        LOG_DEBUG("Timer is running already");
        return -1;
    }
    return create_timer(handle, timeout, callback);
}

int sw_timer_stop(sw_timer_handle_t *handle)
{
    if (handle == NULL)
    {
        return -1;
    }
    sw_timer_handle_t *local = timer_head;
    sw_timer_handle_t *prev = NULL;
    while (local != NULL && local != handle)
    {
        prev = local;
        local = local->next;
    }
    if (local == NULL)
    {
        LOG_DEBUG("No running timer");
        return -1;
    }
    update_delta_list();

    if (prev != NULL)
    {
        prev->next = local->next;
    }
    else
    {
        timer_head = local->next;
    }
    if (local->next != NULL)
    {
        local->next->delta += local->delta;
    }
    if (prev == NULL)
    {
        set_timer_compare();
    }
    local->next = NULL;
    return 0;
}
