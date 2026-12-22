#include <string.h>
#include "simple_queue.h"
#include "log.h"

int queue_init(queue_t *q, void *buff, uint8_t capacity, uint8_t element_size)
{
    if (q == NULL || buff == NULL || capacity == 0 || element_size == 0)
    {
        LOG_DEBUG("Invalid params");
        return -1;
    }
    q->data_buff = buff;
    q->capacity = capacity;
    q->element_size = element_size;
    q->count = 0;
    q->head = 0;
    q->tail = 0;
    return 0;
}

bool queue_full(queue_t *q)
{
    if (q == NULL)
    {
        LOG_DEBUG("NULL queue");
        return false;
    }
    return (q->count == q->capacity);
}

bool queue_empty(queue_t *q)
{
    if (q == NULL)
    {
        LOG_DEBUG("NULL queue");
        return false;
    }
    return (q->count == 0);
}

int queue_push(queue_t *q, const void *data)
{
    if (q == NULL || data == NULL)
    {
        LOG_DEBUG("NULL queue or data");
        return -1;
    }
    if (queue_full(q))
    {
        return -1;
    }
    memcpy(q->data_buff + q->head * q->element_size, data, q->element_size);
    if (q->head == q->capacity - 1)
    {
        q->head = 0;
    }
    else
    {
        q->head++;
    }
    q->count++;
    return 0;
}

int queue_pop(queue_t *q, void *data)
{
    if (q == NULL || data == NULL)
    {
        LOG_DEBUG("NULL queue or data");
        return -1;
    }
    if (queue_empty(q))
    {
        return -1;
    }
    memcpy(data, q->data_buff + q->tail * q->element_size, q->element_size);
    if (q->tail == q->capacity - 1)
    {
        q->tail = 0;
    }
    else
    {
        q->tail++;
    }
    q->count--;
    return 0;
}

int queue_make_empty(queue_t *q)
{
    if (q == NULL)
    {
        return -1;
    }
    q->head = 0;
    q->tail = 0;
    q->count = 0;
    return 0;
}