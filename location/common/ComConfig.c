#include "ComConfig.h"



void RingBuffer_Init(RingBuffer_t *rb)
{
    rb->head = 0;
    rb->tail = 0;
}

void RingBuffer_Clear(RingBuffer_t *rb)
{
    rb->head = rb->tail;
}


void RingBuffer_Write(RingBuffer_t *rb, uint8_t *data, uint16_t len)
{
    for (uint16_t i = 0; i < len; i++)
    {
        rb->buffer[rb->head] = data[i];

        rb->head++;

        if (rb->head >= RING_BUFF_SIZE)
        {
            rb->head = 0;
        }
        
    }
    
}

uint8_t RingBuffer_Read(RingBuffer_t *rb)
{
    uint8_t data;
    data = rb->buffer[rb->tail];

    rb->tail++;

    if (rb->tail >= RING_BUFF_SIZE)
    {
        rb->tail = 0;
    }

    return data;
    
}
