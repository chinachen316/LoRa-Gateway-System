// #include "app_location.h"

// Up_GPS_Data_Struct UpData;

// void App_location_Get_GPS()
// {
//     // 1. 初始化GPS；
//     Int_gps_AT6558R_Init();

//     // 2. 死循环，一直到得到有用信息
//     char *GNRMC = NULL;
//     while (1)
//     {
//         // $GNRMC,,V,,,,,,,,,,N,V*37
//         // 维度 维度方向，经度，经度方向，时间
//         uint8_t tmp = 0;
//         Int_gps_AT6558R_Read();
//         if (gps_full_buff > 0)
//         {
//             // GNRMC = strstr((char *)gps_full_buff, "$GNRMC");
//             GNRMC = "$GNRMC,013050.000,A,3106.67898,N,12113.52954,E,5.19,77.74,160125,,,A,V*31";
//             sscanf(GNRMC, "%*[^AV]%c", &tmp);
//             if (tmp == 'A')
//             {
//                 Debug_printf("数据有效");
//                 break;
//             }
//             else
//             {
//                 Debug_printf("数据无效");
//             }
//         }
//     }
//     // 3. 对有用信息进行处理，得到 维度，维度方向，经度，经度方向，时间，然后将其存放到 updata结构体当中
//     //  "$GNRMC,013050.000,A,3106.67898,N , 12113.52954,E ,5.19,77.74,160125,,,A,V*31"
//     uint8_t time[6];
//     uint8_t date[6];

//     double WeiDu;
//     double JingDu;

//     uint8_t WeiDuFangXiang;
//     uint8_t JingDuFangXiang;
//     //  "$GNRMC,013050.000,A,3106.67898,N , 12113.52954,E ,5.19,77.74,160125,,,A,V*31"
//     sscanf(GNRMC, "$GNRMC,%6c%*6c,%lf,%c,%lf,%c,%*f,%*f,%6c", time, &WeiDu, &WeiDuFangXiang, &JingDu,
//            &JingDuFangXiang, date);

//     Debug_printf("time:%s, date:%s, weidu:%lf, weidufangxiang:%c, jingdu:%lf, jingdufangxiang:%c", time, date, WeiDu,
//                  WeiDuFangXiang, JingDu, JingDuFangXiang);

//     sprintf((char *)UpData.Time, "20%c%c-%c%c-%c%c %c%c:%c%c:%c%c",
//             date[4], date[5], date[2], date[3], date[0], date[1],
//             time[0], time[1], time[2], time[3], time[4], time[5]);

//     UpData.WeiDu = WeiDu;
//     UpData.JingDu = JingDu;

//     UpData.WeiDuFangXiang[0] = WeiDuFangXiang;
//     UpData.WeiDuFangXiang[1] = '\0';
//     UpData.JingDuFangXiang[0] = JingDuFangXiang;
//     UpData.JingDuFangXiang[1] = '\0';

//     Debug_printf("时间:%s, 维度：%lf, 维度方向：%s, 经度：%lf, 经度方向：%s", UpData.Time, UpData.WeiDu,
//                  UpData.WeiDuFangXiang, UpData.JingDu, UpData.JingDuFangXiang);
// }

// void App_location_Get_Step()
// {
//     // 1. 初始化
//     Int_DS35535_Init();

//     // 2. 获得步数
//     uint32_t Step = 0;

//     Int_DS35535_Get_Step(&Step);
//     ComDelayMs(1000);

//     UpData.step = Step;

//     Debug_printf("计步：%d", UpData.step);
// }

// void App_location_Data_to_Json()
// {
//     cJSON *json = cJSON_CreateObject();

//     cJSON_AddNumberToObject(json, "WEIDU", UpData.WeiDu);
//     cJSON_AddStringToObject(json, "WEIDUFANGXIANG", (char *)UpData.WeiDuFangXiang);

//     cJSON_AddNumberToObject(json, "JINGDU", UpData.JingDu);
//     cJSON_AddStringToObject(json, "JINGDUFANGXIANG", (char *)UpData.JingDuFangXiang);

//     cJSON_AddStringToObject(json, "TIME", (char *)UpData.Time);
//     cJSON_AddNumberToObject(json, "STEP", UpData.step);

//     char *json_str = cJSON_PrintUnformatted(json);

//     UpData.datalen = strlen(json_str);

//     Debug_printf("json_str信息:%s", json_str);

//     memcpy(UpData.data, (uint8_t *)json_str, UpData.datalen);

//     Debug_printf("最终信息：%s", UpData.data);

//     cJSON_Delete(json);

//     cJSON_free(json_str);
// }

// void App_location_Send_Data()
// {
//     // 1. 初始化
//     int_QS100_Init();

//     // //2. 对信息的总结处理
//     // sprintf((char *)UpData.data, "TIME:%s, LAT:%lf %c, LON:%lf %c, STEP:%d", UpData.Time, UpData.WeiDu, UpData.WeiDuFangXiang,
//     // UpData.JingDu, UpData.JingDuFangXiang, UpData.step);

//     // UpData.datalen = sizeof(UpData.data);
//     // Debug_printf("最终信息：%s", UpData.data);

//     // 3. 发送
//     int_QS100_Senddata(UpData.data, UpData.datalen);
// }
