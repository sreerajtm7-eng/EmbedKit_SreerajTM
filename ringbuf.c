#include "ringbuf.h"

void ringbuf_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

int ringbuf_is_empty(RingBuffer *rb)
{
    return (rb->count == 0);
}

int ringbuf_is_full(RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}

uint8_t ringbuf_count(RingBuffer *rb)
{
    return rb->count;
}

int ringbuf_write(RingBuffer *rb, uint8_t data)
{
    if(ringbuf_is_full(rb))
    {
        return FAILURE;
    }

    rb->buffer[rb->head] = data;
    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);
    rb->count++;

    return SUCCESS;
}

int ringbuf_read(RingBuffer *rb, uint8_t *data)
{
    if(ringbuf_is_empty(rb))
    {
        return FAILURE;
    }

    *data = rb->buffer[rb->tail];
    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);
    rb->count--;

    return SUCCESS;
}
