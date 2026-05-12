// #ifndef  ___INT_QS100_H__
// #define  ___INT_QS100_H__

// #include "main.h"
// #include "usart.h"
// #include "gpio.h"
// #include "stdio.h"
// #include "string.h"
// #include "ComDebug.h"
// #include "ComTool.h"
// #include "ComConfig.h"
// #include "ComTool.h"
// #include "Int_DS35535.h"
// #include "App_Task.h"

// // cmd
// #define CIMI "AT+CIMI\r\n"
// #define Software "AT+SWVER\r\n"
// #define RuanCongQi "AT+RB\r\n"
// #define SIM "AT+CPIN?\r\n"
// #define XinHao "AT+CSQ\r\n"
// #define ZhuCe "AT+CREG?\r\n"
// #define YunYingShang "AT+COPS=2\r\n"
// #define YunYingShangState "AT+COPS?\r\n"
// #define FuZhe "AT+CGATT?\r\n"
// #define CreateClient "AT+NSOCR=STREAM,6,0,0\r\n"
// #define IP_PORT "115.120.239.161,21644\r\n"

// #define max_buff_len 128
// extern uint8_t buff[max_buff_len];
// extern uint16_t buff_len;

// #define max_full_buff_len 512
// extern uint8_t full_buff[max_full_buff_len];
// extern uint16_t full_buff_len;

// #define lian_jie_ji_shu 100



// void int_QS100_Init(void);

// // void QS100_SendCMD(uint8_t *cmd);

// void int_QS100_Senddata(uint8_t *data, uint16_t len); 

// void QS100_WKUP();

// void QS100_Reset();

// void QS100_SendCMD(uint8_t *cmd);

// Commonstatus QS100_FuZhe();

// Commonstatus QS100_CreateClient(uint8_t *socket);

// Commonstatus QS100_ConnectSersve();

// Commonstatus QS100_senddatatosever(uint8_t *data, uint8_t socket, uint8_t datalen);

// Commonstatus QS100_STOP(uint8_t socket);



// #endif // !
