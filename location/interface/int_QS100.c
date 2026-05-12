// #include "int_QS100.h"

// uint8_t buff[max_buff_len];
// uint16_t buff_len;

// uint8_t full_buff[max_full_buff_len];
// uint16_t full_buff_len;



// // 唤醒
// void QS100_WKUP()
// {
//     HAL_GPIO_WritePin(NB_WKUP_GPIO_Port, NB_WKUP_Pin, GPIO_PIN_SET);

//     ComDelayMs(5);

//     HAL_GPIO_WritePin(NB_WKUP_GPIO_Port, NB_WKUP_Pin, GPIO_PIN_RESET);

//     ComDelayMs(5);
// }

// // 软重启
// void QS100_Reset()
// {
//     HAL_UARTEx_ReceiveToIdle_DMA(&huart3, buff, sizeof(buff));

//     memset(full_buff, 0, sizeof(full_buff));
//     full_buff_len = 0;

//     HAL_UART_Transmit(&huart3, (uint8_t *)"AT+RB\r\n", strlen("AT+RB\r\n"), 1000);

//     while (1)
//     {
//         if (nb_rx_finish_flag)
//         {
//             nb_rx_finish_flag = 0;

//             memcpy(&full_buff[full_buff_len], buff, nb_rx_len);

//             full_buff_len += nb_rx_len;

//             full_buff[full_buff_len] = '\0';

//             // Debug_printf("当前数据:%s", full_buff);

//             if (strstr((char *)full_buff, "^SIMST:1") != NULL)
//             {
//                 Debug_printf("软件重启成功");
//                 HAL_UART_DMAStop(&huart3);
//                 break;
//             }

//             memset(buff, 0, sizeof(buff));
//         }
//     }
// }

// // 发送命令
// void QS100_SendCMD(uint8_t *cmd)
// {
//     HAL_UARTEx_ReceiveToIdle_DMA(&huart3, buff, sizeof(buff));

//     memset(full_buff, 0, sizeof(full_buff));
//     full_buff_len = 0;

//     HAL_UART_Transmit(&huart3, cmd, strlen((char *)cmd), 1000);

//     while (1)
//     {
//         if (nb_rx_finish_flag)
//         {
//             nb_rx_finish_flag = 0;

//             memcpy(&full_buff[full_buff_len], buff, nb_rx_len);

//             full_buff_len += nb_rx_len;

//             full_buff[full_buff_len] = '\0';

//             if (strstr((char *)full_buff, "OK") != NULL)
//             {
                
//                 HAL_UART_DMAStop(&huart3);
//                 break;
//             }
//             else
//             {
//                 HAL_UART_DMAStop(&huart3);
//                 break;
//             }
//             memset(buff, 0, sizeof(buff));
//         }
        
//     }
//     Debug_printf("%s", full_buff);
// }

// // 接收芯片返回信息，打印，然后清除
// //  void QS100_InitReceiveState()
// //  {
// //      Debug_printf("qs100初始化：%s\n", buff);
// //      memset(buff, 0, buff_len);
// //  }
// // 接收芯片返回信息，打印，然后清除
// //  void QS100_ReceiveState()
// //  {
// //      Debug_printf("qs100：%s\n", buff);
// //      memset(buff, 0, buff_len);
// //  }

// // 附着
// Commonstatus QS100_FuZhe()
// {
//     QS100_SendCMD(FuZhe);

//     if (strstr((char *)full_buff, "+CGATT:1") == NULL)
//     {
//         return COMMON_ERROR;
//     }
//     else
//     {
//         return COMMON_OK;
//     }
// }

// // 创建客户端
// Commonstatus QS100_CreateClient(uint8_t *socket)
// {
//     QS100_SendCMD(CreateClient);

//     if (strstr((char *)full_buff, "OK") == NULL)
//     {
//         return COMMON_ERROR;
//     }

//     // char *tmp = strstr((char *)full_buff, "+NSOCR:");
//     *socket = strstr((char *)full_buff, "+NSOCR:")[7] - 48;

//     Debug_printf("socket:%d", *socket);
//     return COMMON_OK;
// }

// // 连接服务端
// Commonstatus QS100_ConnectSersve()
// {
//     // AT+NSOCO=0,139.224.112.6,10005
//     // 这里的“0”，是socket，“139.224.112.6”与“10005”分别是ip地址与端口号，需要实现拼接。
//     uint8_t cmd[30];
//     sprintf((char *)cmd, "AT+NSOCO=%d,%s", 0, IP_PORT);
//     QS100_SendCMD(cmd);

//     if (strstr((char *)full_buff, "OK") == NULL)
//     {
//         return COMMON_ERROR;
//     }

//     return COMMON_OK;
// }

// // 进入ES，可以发送信息
// // AT+NSOSD=0,2,4444,0x200,1需要拼接，“0”是socket，“2”是要发送的数据的十进制长度， "4444"以十六进制字符串格式发送的数据
// // “0x200”以十六进制字符串格式发送的数据。“1”是否需要确认的数据包的发送状态。（0是否）
// // 拼接命令
// uint8_t cmd[512] = {0};
// Commonstatus QS100_senddatatosever(uint8_t *data, uint8_t socket, uint8_t datalen)
// {
//     // 需要将数据转换为16进制字符串
//     uint8_t len = datalen * 2 + 1;
//     uint8_t hex_data[len];
//     memset(hex_data, 0, len);
//     for (uint8_t i = 0; i < datalen; i++)
//     {
//         sprintf((char *)hex_data + i * 2, "%02X", data[i]);
//     }

//     sprintf((char *)cmd, "AT+NSOSD=%d,%d,%s,0x200,%d\r\n", socket, datalen, hex_data, 1);

//     QS100_SendCMD(cmd);

//     memset(cmd, 0, sizeof(cmd));

//     if (strstr((char *)full_buff, "OK") == NULL)
//     {
//         return COMMON_ERROR;
//     }

//     return COMMON_OK;
// }

// // 关闭服务
// // 需要拼接命令 AT+NSOCL=<socket>\r\n
// Commonstatus QS100_STOP(uint8_t socket)
// {
//     uint8_t *cmd;
//     sprintf((char *)cmd, "AT+NSOCL=%d\r\n", socket);
//     QS100_SendCMD(cmd);

//     if (strstr((char *)full_buff, "OK") == NULL)
//     {
//         return COMMON_ERROR;
//     }

//     Debug_printf("关闭成功");
//     return COMMON_OK;
// }

// // QS100初始化
// void int_QS100_Init(void)
// {
//     // 串口初始化
//     // MX_USART3_UART_Init();
//     // 芯片唤醒
//     QS100_WKUP();
//     // 一些必要设置

//     QS100_Reset();

//     QS100_SendCMD(CIMI);

//     QS100_SendCMD(Software);

//     QS100_SendCMD(SIM);

//     QS100_SendCMD(YunYingShang);

//     QS100_SendCMD(YunYingShangState);

//     QS100_SendCMD(XinHao);

//     QS100_SendCMD(FuZhe);

    

//     QS100_SendCMD("AT+CEREG?\r\n");


    

//     Debug_printf("================qs100初始化完成========================");
// }

// // 使用TCP发送信息到服务端
// void int_QS100_Senddata(uint8_t *data, uint16_t len)
// {
//     // 0. 在这之前，还需要特殊的附着命令,判断是否能够连接外网
//     Commonstatus status = COMMON_ERROR;
//     int8_t count = lian_jie_ji_shu;
//     while (status == COMMON_ERROR && count > 0)
//     {
//         status = QS100_FuZhe();
//         if (status == COMMON_OK)
//         {
//             break;
//         }
        
//         count--;

//     }
//     if (count == 0)
//     {
//         Debug_printf("连接超时");
//     }

//     // 1. 初始化，创建客户端
//     status = COMMON_ERROR;
//     count = lian_jie_ji_shu;

//     uint8_t socket = 0xff;
//     while (status == COMMON_ERROR && count > 0)
//     {
//         status = QS100_CreateClient(&socket);
//         ComDelayMs(100);
//         count--;
//     }

//     if (count == 0)
//     {
//         Debug_printf("客户端创建超时");
//     }

//     // 2. 连接服务端
//     status = COMMON_ERROR;
//     count = lian_jie_ji_shu;
//     while (count > 0 && status == COMMON_ERROR)
//     {
//         status = QS100_ConnectSersve();
//         ComDelayMs(100);
//         count--;
//     }

//     if (count == 0)
//     {
//         Debug_printf("连接服务端超时");
//     }

//     // 3. 进入ES状态，可以互相发送信息

//     status = COMMON_ERROR;
//     count = lian_jie_ji_shu;

//     while (count > 0 && status == COMMON_ERROR)
//     {
//         status = QS100_senddatatosever(data, socket, len);
//         ComDelayMs(100);
//         count--;
//     }
//     if (count == 0)
//     {
//         Debug_printf("发送信息失败");
//     }

//     // 4. 关闭

//     status = COMMON_ERROR;
//     count = lian_jie_ji_shu;

//     while (count > 0 && status == COMMON_ERROR)
//     {
//         status = QS100_STOP(socket);
//         ComDelayMs(100);
//         count--;
//     }

//     if (count == 0)
//     {
//         Debug_printf("关闭失败");
//     }
// }
