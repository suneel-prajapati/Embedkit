

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define BUFFER_SIZE 8u
#define BUFFER_MASK (BUFFER_SIZE - 1u)

#define RB_OK 0u
#define RB_ERR_FULL 1u
#define RB_ERR_EMPTY 2u

typedef struct
{
    uint8_t data[BUFFER_SIZE]; // Storage array
    uint8_t head;              // Next write index
    uint8_t tail;              // Next read index
    uint8_t count;             // Number of bytes currently stored
} RingBuffer;

/* API */

void rb_init(RingBuffer *rb)
{
    rb->head = 0u;
    rb->tail = 0u;
    rb->count = 0u;
}

uint8_t rb_count(const RingBuffer *rb)
{
    return rb->count;
}

bool rb_is_full(const RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}

bool rb_is_empty(const RingBuffer *rb)
{
    return (rb->count == 0u);
}

uint8_t rb_write(RingBuffer *rb, uint8_t byte)
{
    if (rb_is_full(rb))
    {
        return RB_ERR_FULL;
    }
    rb->data[rb->head] = byte;
    rb->head = (rb->head + 1u) & BUFFER_MASK;
    rb->count++;
    return RB_OK;
}

uint8_t rb_read(RingBuffer *rb, uint8_t *out)
{
    if (rb_is_empty(rb))
    {
        return RB_ERR_EMPTY;
    }
    *out = rb->data[rb->tail];
    rb->tail = (rb->tail + 1u) & BUFFER_MASK;
    rb->count--;
    return RB_OK;
}

int main(void)
{
    RingBuffer rb;
    uint8_t byte;
    uint8_t result;
    uint8_t i;

    rb_init(&rb);

    /* Step 1: Write 8 bytes */
    for (i = 0u; i < BUFFER_SIZE; i++)
    {
        result = rb_write(&rb, 0x41u + i);
        if (result == RB_OK)
        {
            printf("[WRITE] 0x%02X->OK (count=%u)\n",
                   (0x41u + i), rb_count(&rb));
        }
    }
    if (rb_is_full(&rb))
    {
        printf("FULL\n");
    }

    /* Step 2: Overflow write */
    result = rb_write(&rb, 0x99u);
    if (result == RB_ERR_FULL)
    {
        printf("[WRITE] 0x99->FAIL (buffer full)\n");
    }

    /* Step 3: Read 3 bytes */
    for (i = 0u; i < 3u; i++)
    {
        result = rb_read(&rb, &byte);
        if (result == RB_OK)
        {
            printf("[READ]->0x%02X (count=%u)\n", byte, rb_count(&rb));
        }
    }

    /* Step 4: Write 3 new bytes */
    uint8_t new_data[3] = {0x49u, 0x4Au, 0x4Bu};
    for (i = 0u; i < 3u; i++)
    {
        result = rb_write(&rb, new_data[i]);
        if (result == RB_OK)
        {
            printf("[WRITE] 0x%02X->OK (count=%u)\n",
                   new_data[i], rb_count(&rb));
        }
    }

    /* Step 5: Read all 8 remaining bytes */
    while (!rb_is_empty(&rb))
    {
        result = rb_read(&rb, &byte);
        if (result == RB_OK)
        {
            printf("[READ]->0x%02X (count=%u)\n", byte, rb_count(&rb));
        }
    }
    if (rb_is_empty(&rb))
    {
        printf("EMPTY\n");
    }

    /* Step 6: Underflow read */
    result = rb_read(&rb, &byte);
    if (result == RB_ERR_EMPTY)
    {
        printf("[READ] (empty)->FAIL (buffer empty)\n");
    }

    return 0;
}