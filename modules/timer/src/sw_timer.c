#include "sw_timer.h"
#include "log.h"
#include "tim.h"

static sw_timer_handle_t *timer_head;
static volatile uint32_t last_count;

static uint32_t enter_critical(void)
{
    uint32_t key = __get_PRIMASK();
    __disable_irq();
    return key;
}

static void exit_critical(uint32_t key)
{
    __set_PRIMASK(key);
}

static uint32_t get_timer(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}

static void set_timer(uint32_t value)
{
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, value);
}

static int start_backend_timer(void)
{
    return (HAL_TIM_OC_Start_IT(&htim2, TIM_CHANNEL_1) == HAL_OK) ? 0 : -1;
}

static void set_timer_irq(void)
{
    HAL_TIM_GenerateEvent(&htim2, TIM_EVENTSOURCE_CC1);
}

int sw_timer_init(void)
{
    timer_head = NULL;
    int ret = start_backend_timer();
    if (ret)
    {
        LOG_DEBUG("Cannot start backend timer");
        return ret;
    }
    last_count = get_timer();
    // start backend timer
    return 0;
}

static void set_timer_compare(void)
{
    if (timer_head == NULL)
    {
        return;
    }
    uint32_t next_time = last_count + timer_head->delta;
    set_timer(next_time);
    uint32_t curr_time = get_timer();
    if (curr_time - last_count >= timer_head->delta)
    {
        set_timer_irq();
    }
}

static void update_delta_list(void)
{
    uint32_t current_time = get_timer();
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
    uint32_t key = enter_critical();
    update_delta_list();

    while (timer_head != NULL && timer_head->delta == 0)
    {
        sw_timer_handle_t *local = timer_head;
        sw_timer_cb_t callback = local->callback;
        timer_head = local->next;
        local->next = NULL;
        exit_critical(key);
        if (callback)
        {
            callback();
        }
        key = enter_critical();
        update_delta_list();
    }
    set_timer_compare();
    exit_critical(key);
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
    uint32_t key = enter_critical();
    sw_timer_handle_t *local = timer_head;
    while (local != NULL)
    {
        if (local == handle)
        {
            exit_critical(key);
            return 1;
        }
        local = local->next;
    }
    exit_critical(key);
    return 0;
}

int sw_timer_start(sw_timer_handle_t *handle, uint32_t timeout, sw_timer_cb_t callback)
{
    if (handle == NULL || callback == NULL || timeout == 0)
    {
        return -1;
    }
    uint32_t key = enter_critical();
    if (sw_timer_is_running(handle))
    {
        exit_critical(key);
        LOG_DEBUG("Timer is running already");
        return -1;
    }

    int ret = create_timer(handle, timeout, callback);
    exit_critical(key);
    return ret;
}

int sw_timer_stop(sw_timer_handle_t *handle)
{
    if (handle == NULL)
    {
        return -1;
    }
    uint32_t key = enter_critical();
    sw_timer_handle_t *local = timer_head;
    sw_timer_handle_t *prev = NULL;
    while (local != NULL && local != handle)
    {
        prev = local;
        local = local->next;
    }
    if (local == NULL)
    {
        exit_critical(key);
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
    local->next = NULL;
    if (prev == NULL)
    {
        set_timer_compare();
    }
    exit_critical(key);
    return 0;
}
