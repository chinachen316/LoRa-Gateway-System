#ifndef __APP_LOCATION_H__
#define __APP_LOCATION_H__


#include "Int_LoRa.h"
#include "ComDebug.h"
#include "wifi.h"

#define Ip ((uint8_t *)"115.120.239.161")
// 115.120.239.161:21416


void App_GW_Init(void);

void App_GW_Receive_LoRa_Data(void);
void App_GW_Send_Data_To_Sever(void);






#endif // !


