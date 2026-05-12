#ifndef __COMCONFIG_H__
#define __COMCONFIG_H__
#include "stm32f1xx.h"
#include "esp32.h"
#define RING_BUFF_SIZE 1024

typedef struct 
{
    uint8_t buffer[RING_BUFF_SIZE];
    uint16_t head;
    uint16_t tail;
}RingBuffer_t;

extern RingBuffer_t ring_buff;


void RingBuffer_Init(RingBuffer_t *rb);

void RingBuffer_Write(RingBuffer_t *rb, uint8_t *data, uint16_t len);

uint8_t RingBuffer_Read(RingBuffer_t *rb);






    


#endif // !
