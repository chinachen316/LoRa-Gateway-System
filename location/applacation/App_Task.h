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

extern RingBuffer_t gps_rb;



void App_Task_Init();


#endif // !__APP_TASK_H__
