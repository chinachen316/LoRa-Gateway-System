#ifndef __INTGPSAT6558R_H__
#define __INTGPSAT6558R_H__

#include "usart.h"
#include "gpio.h"
#include "ComDebug.h"

// 接收数据定义

#define gps_buff_max_len 512
extern uint8_t gps_buff[gps_buff_max_len];
extern uint16_t gps_buff_len;

#define dma_buff_max_len 512
extern uint8_t dma_buff[dma_buff_max_len];
extern uint16_t dma_buff_len;


// cmd自定义
#define GPS_AT6558R_MODE "$PCAS04,3*1A\r\n" // 定位的模式，有北斗，gps
#define GPS_AT6558R_FREAD "$PCAS02,1000*2E\r\n" // 定位的更新率
#define GPS_AT6558R_BanBen "$PCAS06,0*1B\r\n" // 查询产品信息

void Int_gps_AT6558R_Init(void);


void Int_gps_AT6558R_Read(void);



#endif
