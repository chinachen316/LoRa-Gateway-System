#ifndef __WIFI_H
#define __WIFI_H

#include "esp32.h"

#define wifiRxBuff_MAX_LEN 512
extern uint8_t wifiRxBuff[wifiRxBuff_MAX_LEN];
extern uint16_t wifiRxlen;

#define wifiDmaBuff_MAX_LEN 512
extern uint8_t wifiDmaBuff[wifiDmaBuff_MAX_LEN];
extern uint16_t wifiDmalen;

extern volatile uint8_t chuankoubiaozhiwei;

void WIFI_Init(void);
void WIFI_STA_MODE(void);
void WIFI_AP_MODE(void);
void WIFI_StartTcpServer(void);
uint8_t WIFI_ReadTcpData(void);
uint8_t WIFI_Parser(uint8_t *chaxun, uint8_t rxBuff[], uint8_t *id, uint8_t *ip, uint16_t *port, uint16_t *realReceveSize);
void WIFI_SendTcpData(uint8_t id, uint8_t *msg, uint16_t size);
uint8_t WIFI_ConnectServer(uint8_t *serverIp, uint16_t port);
void WIFI_DisconnectServer(void);
uint8_t WIFI_IsServerConnected(void);
uint8_t WIFI_SendToServer(uint8_t *serverIp, uint16_t port, uint8_t *msg, uint16_t size);

#endif
