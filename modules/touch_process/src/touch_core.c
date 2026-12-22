#include "touch_core.h"
#include "sw_timer.h"
#include "simple_queue.h"
#include "log.h"
#include <stdlib.h>

#define MAX_TOUCH 2
#define QUEUE_SIZE 8

static sw_timer_handle_t event_timer;
static uint8_t active_mask = 0;
static queue_t event_queue[MAX_TOUCH];
static touch_raw_data_t event_data_queue[MAX_TOUCH][QUEUE_SIZE];
static gesture_t all_single_gesture[MAX_TOUCH];
static volatile bool event_ready = false;
static volatile bool timer_timeout = false;

typedef struct
{
    touch_pos_t start;
    touch_pos_t end;
    bool has_down;
    bool has_up;
} touch_status_t;

static void event_timer_cb(void)
{
    LOG_DEBUG("Collect time's up");
    event_ready = true;
    timer_timeout = true;
}

bool get_event_flag(void)
{
    return event_ready;
}

void set_event_flag(bool value)
{
    event_ready = value;
}

void touch_core_init(void)
{
    for (int i = 0; i < MAX_TOUCH; i++)
    {
        queue_init(&event_queue[i], event_data_queue[i], QUEUE_SIZE, sizeof(touch_raw_data_t));
    }
}

static gesture_t single_gesture_gen(touch_pos_t start, touch_pos_t end)
{
    int dx = start.x - end.x;
    int dy = start.y - end.y;
    gesture_t ret = GESTURE_NONE;
    if (abs(dy) < MAX_OFFSET)
    {
        if (dx < -MIN_OFFSET)
        {
            ret = SWIPE_RIGHT;
        }
        else if (dx > MIN_OFFSET)
        {
            ret = SWIPE_LEFT;
        }
    }
    else if (abs(dx) < MAX_OFFSET)
    {
        if (dy < -MIN_OFFSET)
        {
            ret = SWIPE_UP;
        }
        else if (dy > MIN_OFFSET)
        {
            ret = SWIPE_DOWN;
        }
    }
    return ret;
}

static gesture_t double_gesture_gen(gesture_t *data)
{
    gesture_t ret = GESTURE_NONE;
    if (data[0] == SWIPE_DOWN && data[1] == SWIPE_DOWN)
    {
        ret = DOUBLE_SWIPE_DOWN;
    }
    else if (data[0] == SWIPE_UP && data[1] == SWIPE_UP)
    {
        ret = DOUBLE_SWIPE_UP;
    }
    else if (data[0] == SWIPE_LEFT && data[1] == SWIPE_LEFT)
    {
        ret = DOUBLE_SWIPE_LEFT;
    }
    else if (data[0] == SWIPE_RIGHT && data[1] == SWIPE_RIGHT)
    {
        ret = DOUBLE_SWIPE_RIGHT;
    }
    return ret;
}

static event_data_t touch_classify_process(touch_status_t *data)
{
    event_data_t ret = {0};
    static const char *const gesture_names[] = {
        [SWIPE_LEFT] = "SWIPE_LEFT",
        [SWIPE_RIGHT] = "SWIPE_RIGHT",
        [SWIPE_UP] = "SWIPE_UP",
        [SWIPE_DOWN] = "SWIPE_DOWN",
        [DOUBLE_SWIPE_UP] = "DOUBLE_SWIPE_UP",
        [DOUBLE_SWIPE_DOWN] = "DOUBLE_SWIPE_DOWN",
        [DOUBLE_SWIPE_LEFT] = "DOUBLE_SWIPE_LEFT",
        [DOUBLE_SWIPE_RIGHT] = "DOUBLE_SWIPE_RIGHT",
        [GESTURE_NONE] = "GESTURE_NONE",
    };
    for (int i = 0; i < MAX_TOUCH; i++)
    {
        if (data[i].has_down && data[i].has_up)
        {
        }
    }
}

event_data_t touch_core_process_event(void)
{
    if (timer_timeout)
    {
    }
    touch_status_t all_touch_stat[MAX_TOUCH] = {0};
    for (int i = 0; i < MAX_TOUCH; i++)
    {
        uint8_t pair = 0;
        while (!queue_empty(&event_queue[i]))
        {
            touch_raw_data_t data;
            queue_pop(&event_queue[i], &data);
            if (data.flag == TOUCH_DOWN)
            {
                all_touch_stat[i].start = data.pos;
                all_touch_stat[i].has_down = true;
                pair = 1;
            }
            else if (data.flag == TOUCH_UP && pair)
            {
                all_touch_stat[i].end = data.pos;
                all_touch_stat[i].has_up = true;
            }
        }
    }
    return touch_classify_process(all_touch_stat);
}

void touch_data_collector(touch_raw_data_t pos)
{
    if (pos.flag == TOUCH_CONTACT)
    {
        return;
    }
    // push queue
    int ret = queue_push(&event_queue[pos.id], &pos);
    if (ret)
    {
        LOG_DEBUG("Push queue fail");
        return;
    }
    uint8_t mask = (1 << pos.id);
    if (pos.flag == TOUCH_DOWN)
    {
        if (active_mask == 0)
        {
            sw_timer_start(&event_timer, COLLECT_TIME, event_timer_cb);
            LOG_DEBUG("Start timer");
        }
        active_mask |= mask;
        LOG_DEBUG("mask = %d", active_mask);
    }
    if (pos.flag == TOUCH_UP)
    {
        active_mask &= ~mask;
        if (active_mask == 0 && sw_timer_is_running(&event_timer))
        {
            sw_timer_stop(&event_timer);
            // process data soon because last finger is up
            event_ready = true;
            LOG_DEBUG("Stop timer and process data");
        }
        LOG_DEBUG("mask = %d", active_mask);
    }
}
