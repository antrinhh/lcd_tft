#ifndef _TOUCH_CORE_H_
#define _TOUCH_CORE_H_

#include <stdint.h>
#include <stdbool.h>

#define TOUCH_DOWN 0
#define TOUCH_UP 1
#define TOUCH_CONTACT 2

#define MAX_OFFSET 30
#define MIN_OFFSET 10

#define COLLECT_TIME 500 // ms
typedef struct
{
    int x;
    int y;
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
    GESTURE_NONE,
} gesture_t;

typedef struct
{
    touch_pos_t pos;
    uint8_t flag;
    uint8_t id;
} touch_raw_data_t;

typedef struct
{
    union
    {
        touch_pos_t pos;
        gesture_t gesture;
    } data;
    bool is_gesture;
} event_data_t;

bool get_event_flag(void);
void set_event_flag(bool value);
void touch_core_init(void);
void touch_data_collector(touch_raw_data_t pos);
event_data_t touch_core_process_event(void);

#endif // _TOUCH_CORE_H_