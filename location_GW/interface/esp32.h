#ifndef __ESP32_H_
#define __ESP32_H_

#include "usart.h"
#include "string.h"
#include "stdio.h"
#include "ComDebug.h"
#include "ComConfig.h"

#define responeBuff_MAX_LEN 512
extern uint8_t responeBuff[responeBuff_MAX_LEN];
extern uint16_t responelen;

#define dmaBuff_MAX_LEN 512
extern uint8_t dmaBuff[dmaBuff_MAX_LEN];
extern uint16_t dmalen;

extern volatile uint8_t chuankoubiaozhiwei;

void ESP32_Init(void);
void ESP32_Send_CMD(uint8_t *cmd, uint16_t cmdLength);
uint8_t ESP32_ReadResponse(void);
uint8_t ESP32_Parser(uint8_t *chaxun);

#endif
