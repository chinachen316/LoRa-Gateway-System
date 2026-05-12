#include "IntGPSAT6558R.h"

uint8_t gps_buff[gps_buff_max_len];
uint16_t gps_buff_len;

uint8_t dma_buff[dma_buff_max_len];
uint16_t dma_buff_len;



// 发送命令
void GPS_AT6558R_Send_CMD(uint8_t *cmd)
{
    HAL_UART_Transmit(&huart2, cmd, strlen((char *)cmd), 1000);
}

// $$GNGGA,,,,,,0,00,25.5,,,,,,*64
// $GNGLL,,,,,,V,N*7A
// $GNGSA,A,1,,,,,,,,,,,,,25.5,25.5,25.5,1*01
// $GNGSA,A,1,,,,,,,,,,,,,25.5,25.5,25.5,4*04
// $GPGSV,1,1,00,0*65
// $BDGSV,1,1,00,0*74

// $GNRMC,,V,,,,,,,,,,N,V*37
// 维度 维度方向，经度，经度方向，时间
// $GNVTG,,,,,,,,,N*2E
// $GNZDA,,,,,,*56
// $GPTXT,01,01,01,ANTENNA OPEN*25

// 接收反馈
// void GPS_AT6558R_ReceiveState()
// {
    
// }

void Int_gps_AT6558R_Init(void)
{
    // 1底层驱动初始化
    MX_USART2_UART_Init();
    // 2通用接口初始化
    HAL_GPIO_WritePin(GPS_EN_GPIO_Port, GPS_EN_Pin, GPIO_PIN_SET);
    // 3gps芯片自定义设置
    GPS_AT6558R_Send_CMD(GPS_AT6558R_MODE);
    // GPS_AT6558R_ReceiveState();

    GPS_AT6558R_Send_CMD(GPS_AT6558R_FREAD);
    // GPS_AT6558R_ReceiveState();

    // GPS_AT6558R_Send_CMD(GPS_AT6558R_BanBen);
    // GPS_AT6558R_ReceiveState();
    Debug_printf("=============================GPS初始化成功=====================================\n");
}

void Int_gps_AT6558R_Read(void)
{

    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, dma_buff, sizeof(dma_buff));

}
