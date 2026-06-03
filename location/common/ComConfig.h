#ifndef __COMCONFIG_H__
#define __COMCONFIG_H__
#include "stm32f1xx.h"
#define RING_BUFF_SIZE 1024

typedef struct 
{
    uint8_t buffer[RING_BUFF_SIZE];
    uint16_t head;
    uint16_t tail;
}RingBuffer_t;


typedef enum
{
    COMMON_ERROR,
    COMMON_OK,
}Commonstatus;


// 定义一个结构体，用于存放需要的数据
typedef struct 
{
    // 定位信息
    double WeiDu; //维度
    uint8_t WeiDuFangXiang[2]; // 维度方向

    double JingDu; // 经度
    uint8_t JingDuFangXiang[2]; // 经度方向

    // 时间
    uint8_t Time[20]; // 2020-01-01 12:12:12

}Up_GPS_Data_Struct;

typedef struct 
{
    // 计步信息
    uint32_t step;

}Up_JIBU_Data_Struct;

typedef struct 
{
    // 最终整理信息
    uint8_t data[128];
    uint16_t datalen;

}UpData_Struct;


void RingBuffer_Init(RingBuffer_t *rb);

void RingBuffer_Write(RingBuffer_t *rb, uint8_t *data, uint16_t len);

uint8_t RingBuffer_Read(RingBuffer_t *rb);

void RingBuffer_Clear(RingBuffer_t *rb);






    


#endif // !
