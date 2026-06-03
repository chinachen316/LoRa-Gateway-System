#include "app_location.h"




uint8_t lora_data_full_buff[512];
uint16_t lora_data_len = 0;

void App_GW_Init(void)
{
    Int_LoRa_Init();
}

void App_GW_Receive_LoRa_Data(void)
{
    Int_LoRa_Receive_Data(lora_data_full_buff, &lora_data_len);

    if (lora_data_len > 0)
    {
        Debug_printf("网关接收到的数据：%s", lora_data_full_buff);
        // 发送完成之后  删除数据
        // memset(lora_data_full_buff, 0, sizeof(lora_data_full_buff));
        // lora_data_len = 0;
    }
}

void App_GW_Send_Data_To_Sever(void)
{

    if(lora_data_len > 0)
    {
        uint8_t tmp = 0;

        tmp = WIFI_SendToServer(Ip, 21416, lora_data_full_buff, lora_data_len);
        if (tmp == 1)
        {
            memset(lora_data_full_buff, 0, sizeof(lora_data_full_buff));
            lora_data_len = 0;
        }
    }

    
}

