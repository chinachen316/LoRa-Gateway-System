#ifndef __APP_TASK_H__
#define __APP_TASK_H__

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "IntGPSAT6558R.h"
#include "Int_DS35535.h"
#include "ComConfig.h"
#include "int_QS100.h"
#include "int_LoRa.h"

extern volatile uint8_t gps_rx_finish_flag;
extern volatile uint16_t gps_rx_len;

extern volatile uint8_t nb_rx_finish_flag;
extern volatile uint16_t nb_rx_len;

// #define max_buff_len 128
// extern uint8_t buff[max_buff_len];
// extern uint16_t buff_len;

// #define max_full_buff_len 512
// extern uint8_t full_buff[max_full_buff_len];
// extern uint16_t full_buff_len;
extern RingBuffer_t gps_rb;


void App_Task_Init();


#endif // !__APP_TASK_H__
