#ifndef _SIMPLE_QUEUE_H_
#define _SIMPLE_QUEUE_H_

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    uint8_t *data_buff;
    uint8_t capacity;
    uint8_t element_size;
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} queue_t;

int queue_init(queue_t *q, void *buff, uint8_t capacity, uint8_t element_size);
int queue_push(queue_t *q, const void *data);
int queue_pop(queue_t *q, void *data);
int queue_make_empty(queue_t *q);
bool queue_full(queue_t *q);
bool queue_empty(queue_t *q);
#endif // _SIMPLE_QUEUE_H_