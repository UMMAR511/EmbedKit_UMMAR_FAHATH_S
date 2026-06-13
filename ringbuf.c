#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8
#define RB_OK 0
#define RB_ERROR -1

typedef struct
{
    uint8_t buffer[BUFFER_SIZE];
    uint8_t head;
    uint8_t tail;
    uint8_t count;
} RingBuffer;

void rb_init(RingBuffer *rb)
{
    rb->head = 0;
    rb->tail = 0;
    rb->count = 0;
}

int rb_is_full(const RingBuffer *rb)
{
    return rb->count == BUFFER_SIZE;
}

int rb_is_empty(const RingBuffer *rb)
{
    return rb->count == 0;
}

uint8_t rb_count(const RingBuffer *rb)
{
    return rb->count;
}

int rb_write(RingBuffer *rb, uint8_t data)
{
    if (rb_is_full(rb))
    {
        return RB_ERROR;
    }

    rb->buffer[rb->head] = data;

    /* Faster than modulo. Works because BUFFER_SIZE is a power of 2. */
    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);

    rb->count++;

    return RB_OK;
}

int rb_read(RingBuffer *rb, uint8_t *data)
{
    if (rb_is_empty(rb))
    {
        return RB_ERROR;
    }

    *data = rb->buffer[rb->tail];

    /* Faster than modulo. Works because BUFFER_SIZE is a power of 2. */
    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);

    rb->count--;

    return RB_OK;
}

int main(void)
{
    RingBuffer rb;
    uint8_t data;

    rb_init(&rb);

    uint8_t first_data[] =
    {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    for (int i = 0; i < 8; i++)
    {
        if (rb_write(&rb, first_data[i]) == RB_OK)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)",
                   first_data[i],
                   rb_count(&rb));

            if (rb_is_full(&rb))
            {
                printf(" FULL");
            }

            printf("\n");
        }
    }

    if (rb_write(&rb, 0x99) == RB_ERROR)
    {
        printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
    }

    for (int i = 0; i < 3; i++)
    {
        if (rb_read(&rb, &data) == RB_OK)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   data,
                   rb_count(&rb));
        }
    }

    uint8_t second_data[] = {0x49, 0x4A, 0x4B};

    for (int i = 0; i < 3; i++)
    {
        if (rb_write(&rb, second_data[i]) == RB_OK)
        {
            printf("[WRITE] 0x%02X -> OK (count=%u)\n",
                   second_data[i],
                   rb_count(&rb));
        }
    }

    while (!rb_is_empty(&rb))
    {
        if (rb_read(&rb, &data) == RB_OK)
        {
            printf("[READ] -> 0x%02X (count=%u)\n",
                   data,
                   rb_count(&rb));
        }
    }

    if (rb_read(&rb, &data) == RB_ERROR)
    {
        printf("[READ] (empty) -> FAIL (buffer empty)\n");
    }

    return 0;
}