// #include "int_QS100.h"

// uint8_t dma_nb_buff[max_dma_nb_buff_len];
// uint16_t dma_nb_buff_len;

// uint8_t buff[max_buff_len];
// uint16_t buff_len;


// /**
//  * @brief 发送命令
//  * @param 无
//  * @return 无
//  */
// void QS100_SendCMD(uint8_t *cmd)
// {
//     HAL_UART_Transmit(&huart3, cmd, strlen((char *)cmd), 1000);
// }

// /**
//  * @brief 接收回应
//  * @param 无
//  * @return 无
//  */
// Commonstatus QS100_ReadResponse(char *target)
// {
//     uint8_t ch = 0;
//     uint16_t index = 0;
//     memset(buff, 0, sizeof(buff));
//     while (1)
//     {
//         while (nb_rb.head != nb_rb.tail)
//         {
//             ch = RingBuffer_Read(&nb_rb);

//             if (index >= sizeof(buff) - 1)
//             {
//                 Debug_printf("\r\n数组越界\r\n");
//                 return COMMON_ERROR;
//             }
            

//             buff[index++] = ch;

//             /* 必须实时结束 */
//             buff[index] = '\0';

//             /* 成功 */
//             if (strstr((char *)buff, target))
//             {
//                 Debug_printf("\r\n成功\r\n");
//                 return COMMON_OK;
//             }
//             /* ERROR */
//             if (strstr((char *)buff, "ERROR"))
//             {
//                 Debug_printf("\r\n失败\r\n");
//                 return COMMON_ERROR;
//             }
//         }
//         Debug_printf("\r\nbuff:%s", buff);
//         Debug_printf("\r\nstrlen(buff):%d", strlen(buff));
//         ComDelayMs(1000);
//     }
    
// }


// /**
//  * @brief 唤醒
//  * @param 无
//  * @return 无
//  */
// void QS100_WKUP()
// {
//     HAL_GPIO_WritePin(NB_WKUP_GPIO_Port, NB_WKUP_Pin, GPIO_PIN_SET);

//     ComDelayMs(5);

//     HAL_GPIO_WritePin(NB_WKUP_GPIO_Port, NB_WKUP_Pin, GPIO_PIN_RESET);

//     ComDelayMs(5);
// }
// /**
//  * @brief 软重启
//  * @param 无
//  * @return 无
//  */
// void QS100_RESET()
// {
//     RingBuffer_Init(&nb_rb);
//     memset(buff, 0, max_buff_len);
//     QS100_SendCMD("AT+RB\r\n");
//     QS100_ReadResponse("^SIMST:1"); 
//     memset(buff, 0, max_buff_len);
// }




// /**
//  * @brief 附着，判断nb能否联网
//  * @param 无
//  * @return 无
//  */
// Commonstatus QS100_FuZhe()
// {
//     int16_t count = 200;
//     Commonstatus err = COMMON_ERROR;
//     RingBuffer_Clear(&nb_rb);

//     memset(buff,0,sizeof(buff));
//     QS100_SendCMD((uint8_t *)"AT+CGATT?\r\n");
//     while (1)
//     {
//         err = QS100_ReadResponse("+CGATT:1");

//         if (err == COMMON_OK && count >= 0)
//         {
//             Debug_printf("\r\n附着成功\r\n");
//             return err;
//         }
//         /* 超时 */
//         if (count < 0)
//         {
//             Debug_printf("\r\n超时\r\n");
//             return COMMON_ERROR;
//         }
//         count--;
//         ComDelayMs(1000);
//     }  
// }

// /**
//  * @brief 创建客服端
//  * @param socket
//  * @return 返回状态
//  */
// Commonstatus QS100_CreateClient(uint8_t *socket)
// {
//     Commonstatus ret;

//     QS100_SendCMD(CreateClient);

//     ret = QS100_ReadResponse("OK");

//     // char *tmp = strstr((char *)full_buff, "+NSOCR:");
//     *socket = strstr((char *)buff, "+NSOCR:")[7] - 48;

//     Debug_printf("%s", buff);
//     Debug_printf("socket:%d", *socket);
//     memset(buff, 0, max_buff_len);
//     return ret;
// }

// // // 连接服务端
// // Commonstatus QS100_ConnectSersve()
// // {
// //     // AT+NSOCO=0,139.224.112.6,10005
// //     // 这里的“0”，是socket，“139.224.112.6”与“10005”分别是ip地址与端口号，需要实现拼接。
// //     uint8_t cmd[30];
// //     sprintf((char *)cmd, "AT+NSOCO=%d,%s", 0, IP_PORT);
// //     QS100_SendCMD(cmd);

// //     if (strstr((char *)buff, "OK") == NULL)
// //     {
// //         return COMMON_ERROR;
// //     }

// //     return COMMON_OK;
// // }

// // // 进入ES，可以发送信息
// // // AT+NSOSD=0,2,4444,0x200,1需要拼接，“0”是socket，“2”是要发送的数据的十进制长度， "4444"以十六进制字符串格式发送的数据
// // // “0x200”以十六进制字符串格式发送的数据。“1”是否需要确认的数据包的发送状态。（0是否）
// // // 拼接命令
// // uint8_t cmd[512] = {0};
// // Commonstatus QS100_senddatatosever(uint8_t *data, uint8_t socket, uint8_t datalen)
// // {
// //     // 需要将数据转换为16进制字符串
// //     uint8_t len = datalen * 2 + 1;
// //     uint8_t hex_data[len];
// //     memset(hex_data, 0, len);
// //     for (uint8_t i = 0; i < datalen; i++)
// //     {
// //         sprintf((char *)hex_data + i * 2, "%02X", data[i]);
// //     }

// //     sprintf((char *)cmd, "AT+NSOSD=%d,%d,%s,0x200,%d\r\n", socket, datalen, hex_data, 1);

// //     QS100_SendCMD(cmd);

// //     memset(cmd, 0, sizeof(cmd));

// //     if (strstr((char *)buff, "OK") == NULL)
// //     {
// //         return COMMON_ERROR;
// //     }

// //     return COMMON_OK;
// // }

// // // 关闭服务
// // // 需要拼接命令 AT+NSOCL=<socket>\r\n
// // Commonstatus QS100_STOP(uint8_t socket)
// // {
// //     uint8_t *cmd;
// //     sprintf((char *)cmd, "AT+NSOCL=%d\r\n", socket);
// //     QS100_SendCMD(cmd);

// //     if (strstr((char *)buff, "OK") == NULL)
// //     {
// //         return COMMON_ERROR;
// //     }

// //     Debug_printf("关闭成功");
// //     return COMMON_OK;
// // }

// // QS100初始化
// void int_QS100_Init(void)
// {
//     /* 串口初始化 */
//     // MX_USART3_UART_Init();
//     /* 启动dma */
//     HAL_UARTEx_ReceiveToIdle_DMA(&huart3, dma_nb_buff, sizeof(dma_nb_buff));
//     /* 芯片唤醒 */
//     QS100_WKUP();
//     /* 软重启 */
//     QS100_RESET();
//     /* 测试命令发送 */
//     QS100_SendCMD(CIMI);
//     QS100_ReadResponse("OK");
//     memset(buff, 0, buff_len);

//     Debug_printf("================qs100初始化完成========================");
// }

// // // 使用TCP发送信息到服务端
// // void int_QS100_Senddata(uint8_t *data, uint16_t len)
// // {
// //     // 0. 在这之前，还需要特殊的附着命令,判断是否能够连接外网
// //     Commonstatus status = COMMON_ERROR;
// //     int8_t count = lian_jie_ji_shu;
// //     while (status == COMMON_ERROR && count > 0)
// //     {
// //         status = QS100_FuZhe();
// //         if (status == COMMON_OK)
// //         {
// //             break;
// //         }

// //         count--;
// //     }
// //     if (count == 0)
// //     {
// //         Debug_printf("连接超时");
// //     }

// //     // 1. 初始化，创建客户端
// //     status = COMMON_ERROR;
// //     count = lian_jie_ji_shu;

// //     uint8_t socket = 0xff;
// //     while (status == COMMON_ERROR && count > 0)
// //     {
// //         status = QS100_CreateClient(&socket);
// //         ComDelayMs(100);
// //         count--;
// //     }

// //     if (count == 0)
// //     {
// //         Debug_printf("客户端创建超时");
// //     }

// //     // 2. 连接服务端
// //     status = COMMON_ERROR;
// //     count = lian_jie_ji_shu;
// //     while (count > 0 && status == COMMON_ERROR)
// //     {
// //         status = QS100_ConnectSersve();
// //         ComDelayMs(100);
// //         count--;
// //     }

// //     if (count == 0)
// //     {
// //         Debug_printf("连接服务端超时");
// //     }

// //     // 3. 进入ES状态，可以互相发送信息

// //     status = COMMON_ERROR;
// //     count = lian_jie_ji_shu;

// //     while (count > 0 && status == COMMON_ERROR)
// //     {
// //         status = QS100_senddatatosever(data, socket, len);
// //         ComDelayMs(100);
// //         count--;
// //     }
// //     if (count == 0)
// //     {
// //         Debug_printf("发送信息失败");
// //     }

// //     // 4. 关闭

// //     status = COMMON_ERROR;
// //     count = lian_jie_ji_shu;

// //     while (count > 0 && status == COMMON_ERROR)
// //     {
// //         status = QS100_STOP(socket);
// //         ComDelayMs(100);
// //         count--;
// //     }

// //     if (count == 0)
// //     {
// //         Debug_printf("关闭失败");
// //     }
// // }
