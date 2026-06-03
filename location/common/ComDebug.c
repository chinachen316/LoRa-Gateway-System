#include "ComDebug.h"


void ComDebug_Init(void)
{
    // 初始化
    MX_USART1_UART_Init();
}


int fputc(int Ch,FILE *File)
{
    // 让printf方法重定向，使用串口usart1传输到电脑
    HAL_UART_Transmit(&huart1, (uint8_t *)&Ch, 1, 60000);
    return Ch;
}
