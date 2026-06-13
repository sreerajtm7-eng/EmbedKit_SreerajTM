#include "ringbuf.h"

int main(void)
{
    RingBuffer rb;
    uint8_t data;

    ringbuf_init(&rb);

    ringbuf_write(&rb, 0x41);
    ringbuf_write(&rb, 0x42);
    ringbuf_write(&rb, 0x43);
    ringbuf_write(&rb, 0x44);
    ringbuf_write(&rb, 0x45);
    ringbuf_write(&rb, 0x46);
    ringbuf_write(&rb, 0x47);
    ringbuf_write(&rb, 0x48);

    ringbuf_write(&rb, 0x99);

    ringbuf_read(&rb, &data);
    ringbuf_read(&rb, &data);
    ringbuf_read(&rb, &data);

    ringbuf_write(&rb, 0x49);
    ringbuf_write(&rb, 0x4A);
    ringbuf_write(&rb, 0x4B);

    while(!ringbuf_is_empty(&rb))
    {
        ringbuf_read(&rb, &data);
    }

    ringbuf_read(&rb, &data);

    while(1);

    return 0;
}
