#include "App_task.h"

/* 启动任务 */
#define Task_Start_Depth 128
#define Task_Start_Priority 1
TaskHandle_t Task_Start_Handle;
void Task_Start(void *pvParameters);
/* GPS任务 */
#define Task_GPS_Depth 512
#define Task_GPS_Priority 3
TaskHandle_t Task_GPS_Handle;
void Task_GPS(void *pvParameters);
/* 计步任务 */
#define Task_JiBu_Depth 128
#define Task_JiBu_Priority 2
TaskHandle_t Task_JiBu_Handle;
void Task_JiBu(void *pvParameters);
/* 数据打包任务 */
#define Task_PACK_Depth 1024
#define Task_PACK_Priority 4
TaskHandle_t Task_PACK_Handle;
void Task_PACK(void *pvParameters);
/* 网络任务 */
#define Task_LoRa_NET_Depth 1024
#define Task_LoRa_NET_Priority 5
TaskHandle_t Task_LoRa_NET_Handle;
void Task_LoRa_NET(void *pvParameters);
// /* 网络状态维护任务 */
// #define Task_NET_STATE_Depth 128
// #define Task_NET_STATE_Priority 5
// TaskHandle_t Task_NET_STATE_Handle;
// void Task_NET_STATE(void *pvParameters);
// /* 看门狗 */
// #define Task_WDG_Depth 128
// #define Task_WDG_Priority 6
// TaskHandle_t Task_WDG_Handle;
// void Task_WDG(void *pvParameters);

volatile uint8_t gps_rx_finish_flag;
volatile uint16_t gps_rx_len = 0;

volatile uint8_t nb_rx_finish_flag = 0;
volatile uint16_t nb_rx_len = 0;

QueueHandle_t GPS_Queue_Handle;

QueueHandle_t NET_Queue_Handle;

RingBuffer_t gps_rb;

void App_Task_Init()
{
    BaseType_t err = pdPASS;

    GPS_Queue_Handle = xQueueCreate(5, sizeof(Up_GPS_Data_Struct));

    NET_Queue_Handle = xQueueCreate(5, sizeof(UpData_Struct));

    if (err == xTaskCreate((TaskFunction_t)Task_Start,
                (char *)"Task_Start", 
                (configSTACK_DEPTH_TYPE)Task_Start_Depth,
                NULL,
                (UBaseType_t)Task_Start_Priority,
                (TaskHandle_t *)&Task_Start_Handle))
    {
        Debug_printf("启动任务创建成功");
    }
    vTaskStartScheduler();     
}

void Task_Start(void *pvParameters)
{
    BaseType_t err = pdPASS;
    taskENTER_CRITICAL();

    /* 创建获取GPS任务 */
    if(err == xTaskCreate((TaskFunction_t)Task_GPS,
                (char *)"Task_GPS", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
                (configSTACK_DEPTH_TYPE)Task_GPS_Depth,
                NULL,
                (UBaseType_t)Task_GPS_Priority,
                (TaskHandle_t *)&Task_GPS_Handle))
    {
        Debug_printf("Task_GPS:创建成功");
    }
    /* 创建获取计步任务 */
    if(err == xTaskCreate((TaskFunction_t)Task_JiBu,
                (char *)"Task_JiBu", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
                (configSTACK_DEPTH_TYPE)Task_JiBu_Depth,
                NULL,
                (UBaseType_t)Task_JiBu_Priority,
                (TaskHandle_t *)&Task_JiBu_Handle))
    {
        Debug_printf("Task_JiBu:创建成功");
    }
    /* 数据打包任务 */
    if (err == xTaskCreate((TaskFunction_t)Task_PACK,
        (char *)"Task_PACK", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
        (configSTACK_DEPTH_TYPE)Task_PACK_Depth,
        NULL,
        (UBaseType_t)Task_PACK_Priority,
        (TaskHandle_t *)&Task_PACK_Handle))
    {
        Debug_printf("Task_PACK:创建成功");
    }
        
    /* 网络任务 */
    if (err == xTaskCreate((TaskFunction_t)Task_LoRa_NET,
                (char *)"Task_LoRa_NET", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
                (configSTACK_DEPTH_TYPE)Task_LoRa_NET_Depth,
                NULL,
                (UBaseType_t)Task_LoRa_NET_Priority,
                (TaskHandle_t *)&Task_LoRa_NET_Handle))
    {
        Debug_printf("Task_LoRa_NET:创建成功");
    }
    // /* 网络状态维护任务 */
    // xTaskCreate((TaskFunction_t)Task_NET_STATE,
    //             (char *)"Task_NET_STATE", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
    //             (configSTACK_DEPTH_TYPE)Task_NET_STATE_Depth,
    //             NULL,
    //             (UBaseType_t)Task_NET_STATE_Priority,
    //             (TaskHandle_t *)&Task_NET_STATE_Handle);
    /* 看门狗任务 */
    // xTaskCreate((TaskFunction_t)Task_WDG,
    //             (char *)"Task_WDG", /*lint !e971 Unqualified char types are allowed for strings and single characters only. */
    //             (configSTACK_DEPTH_TYPE)Task_WDG_Depth,
    //             NULL,
    //             (UBaseType_t)Task_WDG_Priority,
    //             (TaskHandle_t *)&Task_WDG_Handle);
    vTaskDelete(NULL);
    taskEXIT_CRITICAL();
}

/**
 * @brief GPS任务，获取有用信息，对信息进行处理，然后存到结构体当中
 * @param 无
 * @return 无
 */
void Task_GPS(void *pvParameters)
{
    Up_GPS_Data_Struct Up_GPS_Data;

    /* gps初始化 */
    Int_gps_AT6558R_Init();
    Int_gps_AT6558R_Read();
    while (1)
    {    
        /* 利用查找字符来获得有用信息 */
        char *GNRMC = NULL;
        uint8_t tmp = 0;
        uint16_t index = 0;
        uint8_t ch = 0;

        /* 从RingBuffer读取一行NMEA */
        while (gps_rb.head != gps_rb.tail)
        {
            ch = RingBuffer_Read(&gps_rb);
            /* 防止数组越界 */
            if (index >= sizeof(gps_buff) - 1)
            {
                index = 0;
                memset(gps_buff, 0, sizeof(gps_buff));
                Debug_printf("gps_buff overflow");
                break;
            }
            gps_buff[index++] = ch;

            /* 一条NMEA结束 */
            if (ch == '\n')
            {
                break;
            }
        }
        /* 添加字符串结束符 */
        gps_buff[index] = '\0';
        Debug_printf("gps_buff:\r\n%s", gps_buff);

        if ((strstr((char *)gps_buff, "GNRMC") != NULL))
        {
            // GNRMC = strstr((char *)gps_full_buff, "$GNRMC");
            GNRMC = "$GNRMC,013050.000,A,3106.67898,N,12113.52954,E,5.19,77.74,160125,,,A,V*31";
            sscanf(GNRMC, "%*[^AV]%c", &tmp);
            if (tmp == 'A')
            {
                /* 对有用信息进行处理，得到 维度，维度方向，经度，经度方向，时间，然后将其存放到 updata结构体当中 */
                uint8_t time[6];
                uint8_t date[6];
                double WeiDu;
                double JingDu;
                uint8_t WeiDuFangXiang;
                uint8_t JingDuFangXiang;
                //  "$GNRMC,013050.000,A,3106.67898,N , 12113.52954,E ,5.19,77.74,160125,,,A,V*31"
                sscanf(GNRMC, "$GNRMC,%6c%*6c,%lf,%c,%lf,%c,%*f,%*f,%6c", time, &WeiDu, &WeiDuFangXiang, &JingDu,
                        &JingDuFangXiang, date);
                sprintf((char *)Up_GPS_Data.Time, "20%c%c-%c%c-%c%c %c%c:%c%c:%c%c",
                                date[4], date[5], date[2], date[3], date[0], date[1],
                                time[0], time[1], time[2], time[3], time[4], time[5]);
                Up_GPS_Data.WeiDu = WeiDu;
                Up_GPS_Data.JingDu = JingDu;
                Up_GPS_Data.WeiDuFangXiang[0] = WeiDuFangXiang;
                Up_GPS_Data.WeiDuFangXiang[1] = '\0';
                Up_GPS_Data.JingDuFangXiang[0] = JingDuFangXiang;
                Up_GPS_Data.JingDuFangXiang[1] = '\0';
                Debug_printf("Task_GPS:时间:%s, 维度：%lf, 维度方向：%s, 经度：%lf, 经度方向：%s\n", Up_GPS_Data.Time, Up_GPS_Data.WeiDu,
                            Up_GPS_Data.WeiDuFangXiang, Up_GPS_Data.JingDu, Up_GPS_Data.JingDuFangXiang);
                BaseType_t err = 0;
                err = xQueueSend(GPS_Queue_Handle, &Up_GPS_Data, portMAX_DELAY);
                if (err == pdPASS)
                {
                    Debug_printf("Task_GPS:GPS发送成功\n");
                }
                else
                {
                    Debug_printf("Task_GPS:GPS发送失败\n");
                }
            }
            else
            {
                Debug_printf("Task_GPS:数据无效\n");
            }
            Debug_printf("GPS：\n%s", gps_buff); 
            memset(gps_buff, 0, sizeof(gps_buff));
            gps_buff_len = 0;
            }
        vTaskDelay(100);
    }
}

/**
 * @brief 计步任务，获取步数
 * @param 无
 * @return 无
 */
void Task_JiBu(void *pvParameters)
{
    Up_JIBU_Data_Struct Up_JIBU_Data;
    // 1. 初始化
    Int_DS35535_Init();
    while (1)
    {
        // 2. 获得步数
        uint32_t Step = 0;
        Int_DS35535_Get_Step(&Step);
        Up_JIBU_Data.step = Step;
        Debug_printf("Task_JiBu:当前步数：%d", Up_JIBU_Data.step);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

/**
 * @brief 数据打包
 * @param 无
 * @return 无
 */
void Task_PACK(void *pvParameters)
{
    Up_GPS_Data_Struct gps_buffer;
    Up_JIBU_Data_Struct jibu_buffer;
    UpData_Struct Up_Data;
    BaseType_t err = 0;
	memset(&jibu_buffer,0,sizeof(jibu_buffer));
	Debug_printf("Task_PACK:阻塞等待\n");
    while (1)
    {
        err = xQueueReceive(GPS_Queue_Handle, &gps_buffer, portMAX_DELAY);
        if (err == pdPASS)
        {
            Debug_printf("Task_PACK:GPS接收成功\n");
            int len = snprintf((char *)Up_Data.data,
                                sizeof(Up_Data.data),
                                "{\"时间\":\"%s\",\"维度\":%.6f,\"维度方向\":\"%s\",\"经度\":%.6f,\"经度方向\":\"%s\",\"步数\":%d}",
                                (char *)gps_buffer.Time,
                                gps_buffer.WeiDu,
                                gps_buffer.WeiDuFangXiang,
                                gps_buffer.JingDu,
                                gps_buffer.JingDuFangXiang,
                                jibu_buffer.step);
            Debug_printf("jibu_buffer.step:%d", jibu_buffer.step);
                                    
            Up_Data.datalen = strlen((char *)Up_Data.data);
            Debug_printf("Task_PACK:最终信息：%s, 信息长度：%d", Up_Data.data, Up_Data.datalen);
            
            err = xQueueSend(NET_Queue_Handle, &Up_Data, portMAX_DELAY);
            if (err == pdPASS)
            {
                Debug_printf("Task_PACK:数据发送成功\n");
            }
            else
            {
                Debug_printf("Task_PACK:数据发送失败\n");
            }
        }
        else
        {
            Debug_printf("Task_PACK:GPS接收失败\n");
        }
        Debug_printf("PACK remain:%d",
                    uxTaskGetStackHighWaterMark(NULL)); 
                    
                     
    }
}

/**
 * @brief 发送
 * @param 无
 * @return 无
 */
void Task_LoRa_NET(void *pvParameters)
{
    
    BaseType_t err = 0;
    UpData_Struct data_buff;
    uint8_t t;
    // 1. 初始化
    Int_LoRa_Init();
    Debug_printf("Task_PACK:阻塞等待\n");
    while (1)
    {
        err = xQueueReceive(NET_Queue_Handle, &data_buff, portMAX_DELAY);
        if (err == pdPASS)
        {
            Debug_printf("Task_LoRa_NET:接收成功\n");
            
            t = Int_LoRa_Send_Data(data_buff.data, data_buff.datalen);
            // vTaskDelay(pdMS_TO_TICKS(100));
            
            Debug_printf("数据：%s, 长度：%d", data_buff.data, data_buff.datalen);
            if( t == 0)
            {
                Debug_printf("发送到网关成功\n");
            }
        }
    }
    Debug_printf("NET remain:%d",uxTaskGetStackHighWaterMark(NULL));


}


// void Task_NET_STATE(void *pvParameters)
// {
//     Commonstatus status = COMMON_ERROR;
//     int8_t count = lian_jie_ji_shu;

    //             // 0. 在这之前，还需要特殊的附着命令,判断是否能够连接外网
    //             Commonstatus status = COMMON_ERROR;
    //             int8_t count = lian_jie_ji_shu;
    //             while (status == COMMON_ERROR && count > 0)
    //             {
    //                 status = QS100_FuZhe();
    //                 if (status == COMMON_OK)
    //                 {
    //                     break;
    //                 }
    //                 count--;
    //                 ComDelayMs(1000);
    //             }
    //             if (count == 0)
    //             {
    //                 Debug_printf("连接超时");
    //             }

    //             // 1. 初始化，创建客户端
    //             status = COMMON_ERROR;
    //             count = lian_jie_ji_shu;
    //             uint8_t socket = 0xff;
    //             while (status == COMMON_ERROR && count > 0)
    //             {
    //                 status = QS100_CreateClient(&socket);
    //                 if (status == COMMON_OK)
    //                 {
    //                     break;
    //                 }
    //                 count--;
    //                 ComDelayMs(1000);
    //             }
    //             if (count == 0)
    //             {
    //                 Debug_printf("客户端创建超时");
    //             }

    //             // 2. 连接服务端
    //             status = COMMON_ERROR;
    //             count = lian_jie_ji_shu;
    //             while (count > 0 && status == COMMON_ERROR)
    //             {
    //                 status = QS100_ConnectSersve();
    //                 if (status == COMMON_OK)
    //                 {
    //                     break;
    //                 }
    //                 count--;
    //                 ComDelayMs(1000);
    //             }
    //             if (count == 0)
    //             {
    //                 Debug_printf("连接服务端超时");
    //             }

    //             // 3. 进入ES状态，可以互相发送信息
    //             status = COMMON_ERROR;
    //             count = lian_jie_ji_shu;
    //             while (count > 0 && status == COMMON_ERROR)
    //             {
    //                 status = QS100_senddatatosever(Up_Data.data, socket, Up_Data.datalen);
    //                 if (status == COMMON_OK)
    //                 {
    //                     break;
    //                 }
    //                 count--;
    //                 ComDelayMs(100);
    //             }
    //             if (count == 0)
    //             {
    //                 Debug_printf("发送信息失败");
    //             }

    //             // 4. 关闭
    //             status = COMMON_ERROR;
    //             count = lian_jie_ji_shu;
    //             while (count > 0 && status == COMMON_ERROR)
    //             {
    //                 status = QS100_STOP(socket);
    //                 if (status == COMMON_OK)
    //                 {
    //                     break;
    //                 }
                
    //                 count--;
    //                 ComDelayMs(100);
    //             }
    //             if (count == 0)
    //             {
    //                 Debug_printf("关闭失败");
    //             }   
    //         }
    //         else
    //         {
    //             Debug_printf("Task_NET:PACK数据接收失败");
    //         } 
        
    //     vTaskDelay(500);
    

    // while (1)
    // {
    //     if (g_net_connected == 0)
    //     {
    //         Debug_printf("Task_NET_STATE:开始TCP连接");
    //         status = COMMON_ERROR;
    //         count = lian_jie_ji_shu;
    //         while (count > 0 && status == COMMON_ERROR)
    //         {
    //             status = QS100_ConnectSersve();
    //             vTaskDelay(100);
    //             count--;
    //         }
    //         if (count == 0)
    //         {
    //             Debug_printf("Task_NET_STATE:连接服务端超时");
    //         }

    //         if (status == COMMON_OK)
    //         {
    //             g_net_connected = 1;

    //             Debug_printf("Task_NET_STATE:TCP连接成功");
    //         }
    //         else if (status == COMMON_ERROR)
    //         {
    //             g_net_connected = 0;
    //             Debug_printf("Task_NET_STATE:TCP连接失败");
    //         }
    //     }

    //     vTaskDelay(pdMS_TO_TICKS(5000));
    // }
// }

// void Task_WDG(void *pvParameters)
// {

// }

void vApplicationStackOverflowHook(
    TaskHandle_t xTask,
    char *pcTaskName)
{
    Debug_printf("stack overflow: %s\r\n", pcTaskName);

    while(1);
}
