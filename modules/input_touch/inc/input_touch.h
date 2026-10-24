#ifndef _INPUT_TOUCH_H_
#define _INPUT_TOUCH_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    uint8_t x;
    uint8_t y;
} touch_pos_t;

typedef enum
{
    SWIPE_LEFT,
    SWIPE_RIGHT,
    SWIPE_UP,
    SWIPE_DOWN,
    DOUBLE_SWIPE_UP,
    DOUBLE_SWIPE_DOWN,
    DOUBLE_SWIPE_LEFT,
    DOUBLE_SWIPE_RIGHT,
} gesture_t;

typedef struct
{
    union data
    {
        touch_pos_t pos;
        gesture_t gesture;
    };
    bool is_gesture;
} event_data_t;

event_data_t read_touch_event(void);

#endif // _INPUT_TOUCH_H_