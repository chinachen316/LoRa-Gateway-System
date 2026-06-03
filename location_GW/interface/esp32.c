#include "esp32.h"

uint8_t responeBuff[responeBuff_MAX_LEN];
uint16_t responelen;

uint8_t dmaBuff[dmaBuff_MAX_LEN];
uint16_t dmalen;

volatile uint8_t chuankoubiaozhiwei = 0;

static void ESP32_ClearResponseBuffer(void)
{
    memset(responeBuff, 0, sizeof(responeBuff));
    responelen = 0;
}

/**
 * @brief esp32初始化
 * @param 无
 * @return 无
 */
void ESP32_Init(void)
{
    RingBuffer_Init(&ring_buff);
    ESP32_ClearResponseBuffer();
    memset(dmaBuff, 0, sizeof(dmaBuff));
    dmalen = 0;
    chuankoubiaozhiwei = 0;

    HAL_UARTEx_ReceiveToIdle_DMA(&huart2, dmaBuff, dmaBuff_MAX_LEN);
    __HAL_DMA_DISABLE_IT(huart2.hdmarx, DMA_IT_HT);

    HAL_Delay(2000);
}

/**
 * @brief esp32发送命令
 * @param 无
 * @return 无
 */
void ESP32_Send_CMD(uint8_t *cmd, uint16_t cmdLength)
{
    if ((cmd == NULL) || (cmdLength == 0U))
    {
        return;
    }

    HAL_UART_Transmit(&huart2, cmd, cmdLength, 1000);
}

/**
 * @brief esp32接收反馈
 * @param 无
 * @return 无
 */
uint8_t ESP32_ReadResponse(void)
{
    uint8_t ch = 0;
    uint16_t index = 0;

    ESP32_ClearResponseBuffer();

    while (ring_buff.head != ring_buff.tail)
    {
        ch = RingBuffer_Read(&ring_buff);

        if (index >= (sizeof(responeBuff) - 1U))
        {
            ESP32_ClearResponseBuffer();
            Debug_printf("responeBuff overflow");
            return 0;
        }

        responeBuff[index++] = ch;
    }

    responeBuff[index] = '\0';
    responelen = index;

    if (responelen == 0U)
    {
        return 0;
    }

    Debug_printf("responeBuff:%s", responeBuff);
    return 1;
}

/**
 * @brief esp32反馈信息处理
 * @param 无
 * @return 无
 */
uint8_t ESP32_Parser(uint8_t *chaxun)
{
    if ((chaxun == NULL) || (responelen == 0U))
    {
        return 0;
    }

    if (strstr((char *)responeBuff, (char *)chaxun) != NULL)
    {
        return 1;
    }

    return 0;
}
