#include "esp32.h"

uint8_t responeBuff[responeBuff_MAX_LEN];
uint16_t responelen;

uint8_t dmaBuff[dmaBuff_MAX_LEN];
uint16_t dmalen;

volatile uint8_t chuankoubiaozhiwei = 0;


void ESP32_Init(void)
{
    /* 串口初始化 */
    // HAL_UART_Init();
    MX_USART2_UART_Init();
    memset(dmaBuff, 0, dmaBuff_MAX_LEN);
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, dmaBuff, dmaBuff_MAX_LEN);
    /* 重启esp32 */
    // uint8_t atCMD[] = "AT+RST\r\n";
    // ESP32_Send_CMD(atCMD, strlen((char *)atCMD));
    HAL_Delay(2000);
}
void ESP32_Send_CMD(uint8_t *cmd, uint16_t cmdLength)
{
    HAL_UART_Transmit(&huart2, cmd, cmdLength, 1000);
}

void ESP32_ReadResponse()
{
    uint8_t ch = 0;
    static uint16_t index = 0;

    while (ring_buff.head != ring_buff.tail)
    {
        ch = RingBuffer_Read(&ring_buff);

        if (index >= sizeof(responeBuff) - 1)
        {
            index = 0;
            memset(responeBuff, 0, sizeof(responeBuff));
            Debug_printf("responeBuff overflow");
            break;
        }

        responeBuff[index++] = ch;  
    }

    responeBuff[index] = '\0';
    Debug_printf("responeBuff:%s", responeBuff);

    index = 0;
    memset(responeBuff, 0, sizeof(responeBuff));
    // memset(responeBuff, 0, sizeof(responeBuff));
}

void ESP32_Parser()
{
    if (strstr((char *)responeBuff, "OK") != NULL)
    {
        Debug_printf("responeBuff:%s", responeBuff);
        memset(responeBuff, 0, sizeof(responeBuff));
    }

}

