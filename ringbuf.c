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
int rb_is_empty(RingBuffer *rb)
{
    return (rb->count == 0);
}

int rb_is_full(RingBuffer *rb)
{
    return (rb->count == BUFFER_SIZE);
}
uint8_t rb_count(RingBuffer *rb)
{
    return rb->count;
}
int rb_write(RingBuffer *rb, uint8_t data)
{
    if(rb_is_full(rb))
    {
        return RB_ERROR;
    }

    rb->buffer[rb->head] = data;

    rb->head = (rb->head + 1) & (BUFFER_SIZE - 1);

    rb->count++;

    return RB_OK;
}
int rb_read(RingBuffer *rb, uint8_t *data)
{
    if(rb_is_empty(rb))
    {
        return RB_ERROR;
    }

    *data = rb->buffer[rb->tail];

    rb->tail = (rb->tail + 1) & (BUFFER_SIZE - 1);

    rb->count--;

    return RB_OK;
}
int main()
{
    RingBuffer rb;
    uint8_t data;

    rb_init(&rb);

        uint8_t write_data[] =
    {
        0x41, 0x42, 0x43, 0x44,
        0x45, 0x46, 0x47, 0x48
    };

    for(int i = 0; i < 8; i++)
    {
        rb_write(&rb, write_data[i]);

        printf("[WRITE] 0x%02X -> OK (count=%d)",
               write_data[i],
               rb_count(&rb));

        if(rb_is_full(&rb))
        {
            printf(" FULL");
        }

        printf("\n");
    }
    if(rb_write(&rb, 0x99) == RB_ERROR)
{
    printf("[WRITE] 0x99 -> FAIL (buffer full)\n");
}
for(int i = 0; i < 3; i++)
{
    if(rb_read(&rb, &data) == RB_OK)
    {
        printf("[READ] -> 0x%02X (count=%d)\n",
               data,
               rb_count(&rb));
    }
}
uint8_t new_data[] =
{
    0x49, 0x4A, 0x4B
};

for(int i = 0; i < 3; i++)
{
    rb_write(&rb, new_data[i]);

    printf("[WRITE] 0x%02X -> OK (count=%d)\n",
           new_data[i],
           rb_count(&rb));
}
for(int i = 0; i < 8; i++)
{
    if(rb_read(&rb, &data) == RB_OK)
    {
        printf("[READ] -> 0x%02X (count=%d)\n",
               data,
               rb_count(&rb));
    }
}

if(rb_read(&rb, &data) == RB_ERROR)
{
    printf("[READ] (empty) -> FAIL (buffer empty)\n");
}



    return 0;
}