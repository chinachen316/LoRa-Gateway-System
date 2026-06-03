#include "wifi.h"

#define Station_mode "AT+CWMODE=1\r\n"
#define Station_ap "AT+CWJAP=\"lzc2022\",\"chinachen\"\r\n"

#define SoftAP_mode "AT+CWMODE=2\r\n"
#define SoftAP_ap "AT+CWSAP=\"chinachen-esp\",\"12345678\",5,3\r\n"
#define SoftAP_ap_ip "AT+CIPAP=\"192.168.8.1\"\r\n"

#define duo_lian_mode "AT+CIPMUX=1\r\n"
#define sever "AT+CIPSERVER=1,8080\r\n"
#define xiao_xi "AT+CIPDINFO=1\r\n"

uint8_t wifiRxBuff[wifiRxBuff_MAX_LEN];
uint16_t wifiRxlen;

uint8_t wifiDmaBuff[wifiDmaBuff_MAX_LEN];
uint16_t wifiDmalen;

static uint8_t wifiServerConnected = 0;
static uint8_t wifiServerIp[32];
static uint16_t wifiServerPort = 0;

static void WIFI_SendAT(const char *cmd, uint32_t delayMs)
{
    if (cmd == NULL)
    {
        return;
    }

    ESP32_Send_CMD((uint8_t *)cmd, (uint16_t)strlen(cmd));
    HAL_Delay(delayMs);
}

static void WIFI_ClearServerState(void)
{
    wifiServerConnected = 0;
    memset(wifiServerIp, 0, sizeof(wifiServerIp));
    wifiServerPort = 0;
}

/**
 * @brief wifi初始化
 * @param 无
 * @return 无
 */
void WIFI_Init(void)
{
    ESP32_Init();
    WIFI_ClearServerState();

    WIFI_STA_MODE();
}

/**
 * @brief wifi设置为客户端模式
 * @param 无
 * @return 无
 */
void WIFI_STA_MODE(void)
{
    uint8_t tmp = 0;

    WIFI_SendAT(Station_mode, 300);
    tmp = WIFI_ReadTcpData();
    if (tmp == 1)
    {
        tmp = 0;
    }

    WIFI_SendAT(Station_ap, 5000);
    tmp = WIFI_ReadTcpData();
    if (tmp == 1)
    {
        tmp = 0;
    }
}

/**
 * @brief wifi设置为服务端模式
 * @param 无
 * @return 无
 */
void WIFI_AP_MODE(void)
{
    WIFI_SendAT(SoftAP_mode, 300);
    WIFI_SendAT(SoftAP_ap, 1000);
    WIFI_SendAT(SoftAP_ap_ip, 300);
}

/**
 * @brief 开启一个TCP服务器， 用来接收TCP客户端请求
 * @param 无
 * @return 无
 */
void WIFI_StartTcpServer(void)
{
    WIFI_SendAT(duo_lian_mode, 300);
    WIFI_SendAT(sever, 300);
    WIFI_SendAT(xiao_xi, 300);
}

/**
 * @brief 读取ESP32返回的TCP数据
 * @param 无
 * @return 1 读取到有效数据 0 未读取到有效数据
 */
uint8_t WIFI_ReadTcpData(void)
{
    return ESP32_ReadResponse();
}

/**
 * @brief 解析ESP32返回的+IPD数据
 * @param chaxun 查询关键字，一般传入"+IPD"
 * @param rxBuff 解析后保存实际数据内容的缓冲区
 * @param id 保存连接ID
 * @param ip 保存对端IP地址
 * @param port 保存对端端口号
 * @param realReceveSize 保存实际接收到的数据长度
 * @return 1 解析成功 0 解析失败
 */
uint8_t WIFI_Parser(uint8_t *chaxun, uint8_t rxBuff[], uint8_t *id, uint8_t *ip, uint16_t *port, uint16_t *realReceveSize)
{
    char *dataStart = NULL;
    char ipStr[32] = {0};
    unsigned int idTmp = 0;
    unsigned int sizeTmp = 0;
    unsigned int portTmp = 0;
    uint16_t copyLen = 0;

    if ((chaxun == NULL) || (rxBuff == NULL) || (id == NULL) || (ip == NULL) ||
        (port == NULL) || (realReceveSize == NULL))
    {
        return 0;
    }

    if (ESP32_Parser(chaxun) != 1U)
    {
        return 0;
    }

    if (sscanf((char *)responeBuff, "\r\n+IPD,%u,%u,\"%31[^\"]\",%u", &idTmp, &sizeTmp, ipStr, &portTmp) != 4)
    {
        return 0;
    }

    dataStart = strchr((char *)responeBuff, ':');
    if (dataStart == NULL)
    {
        return 0;
    }

    dataStart++;
    copyLen = (uint16_t)strlen(dataStart);
    if (copyLen > (uint16_t)sizeTmp)
    {
        copyLen = (uint16_t)sizeTmp;
    }

    memcpy(rxBuff, dataStart, copyLen);
    rxBuff[copyLen] = '\0';

    *id = (uint8_t)idTmp;
    *realReceveSize = copyLen;
    *port = (uint16_t)portTmp;
    strcpy((char *)ip, ipStr);

    memset(responeBuff, 0, responeBuff_MAX_LEN);
    responelen = 0;
    return 1;
}

/**
 * @brief 向已连接的TCP客户端发送数据
 * @param id TCP连接ID
 * @param msg 要发送的数据
 * @param size 数据长度
 * @return 无
 */
void WIFI_SendTcpData(uint8_t id, uint8_t *msg, uint16_t size)
{
    uint8_t sendCmd[32];

    if ((msg == NULL) || (size == 0U))
    {
        return;
    }

    sprintf((char *)sendCmd, "AT+CIPSEND=%d,%d\r\n", id, size);
    ESP32_Send_CMD(sendCmd, (uint16_t)strlen((char *)sendCmd));
    HAL_Delay(100);
    HAL_UART_Transmit(&huart2, msg, size, 1000);
}

/**
 * @brief 主动连接TCP服务端，并保持当前连接状态
 * @param serverIp 服务端IP
 * @param port 服务端端口
 * @return 1 成功 0 失败
 */
uint8_t WIFI_ConnectServer(uint8_t *serverIp, uint16_t port)
{
    uint8_t connectCmd[64];

    if (serverIp == NULL)
    {
        return 0;
    }

    if ((wifiServerConnected == 1U) &&
        (wifiServerPort == port) &&
        (strcmp((char *)wifiServerIp, (char *)serverIp) == 0))
    {
        return 1;
    }

    if (wifiServerConnected == 1U)
    {
        WIFI_DisconnectServer();
        HAL_Delay(200);
    }

    sprintf((char *)connectCmd, "AT+CIPSTART=\"TCP\",\"%s\",%d\r\n", serverIp, port);
    ESP32_Send_CMD(connectCmd, (uint16_t)strlen((char *)connectCmd));
    HAL_Delay(1000);

    if (WIFI_ReadTcpData() == 1U)
    {
        if ((ESP32_Parser((uint8_t *)"OK") == 1U) ||
            (ESP32_Parser((uint8_t *)"CONNECT") == 1U) ||
            (ESP32_Parser((uint8_t *)"ALREADY CONNECTED") == 1U))
        {
            strncpy((char *)wifiServerIp, (char *)serverIp, sizeof(wifiServerIp) - 1U);
            wifiServerIp[sizeof(wifiServerIp) - 1U] = '\0';
            wifiServerPort = port;
            wifiServerConnected = 1;
            return 1;
        }
    }

    WIFI_ClearServerState();
    return 0;
}

/**
 * @brief 断开当前TCP服务端连接
 * @param 无
 * @return 无
 */
void WIFI_DisconnectServer(void)
{
    ESP32_Send_CMD((uint8_t *)"AT+CIPCLOSE\r\n", (uint16_t)strlen("AT+CIPCLOSE\r\n"));
    HAL_Delay(300);
    WIFI_ClearServerState();
}

/**
 * @brief 查询当前是否已经连接到TCP服务端
 * @param 无
 * @return 1 已连接 0 未连接
 */
uint8_t WIFI_IsServerConnected(void)
{
    return wifiServerConnected;
}

/**
 * @brief 向已建立连接的TCP服务端发送数据
 * @param serverIp 服务端IP
 * @param port 服务端端口
 * @param msg 要发送的数据
 * @param size 数据长度
 * @return 1 成功 0 失败
 */
uint8_t WIFI_SendToServer(uint8_t *serverIp, uint16_t port, uint8_t *msg, uint16_t size)
{
    uint8_t sendCmd[32];

    if ((serverIp == NULL) || (msg == NULL) || (size == 0U))
    {
        return 0;
    }

    if (WIFI_ConnectServer(serverIp, port) != 1U)
    {
        return 0;
    }

    sprintf((char *)sendCmd, "AT+CIPSEND=%d\r\n", size);
    ESP32_Send_CMD(sendCmd, (uint16_t)strlen((char *)sendCmd));
    HAL_Delay(200);

    HAL_UART_Transmit(&huart2, msg, size, 1000);
    HAL_Delay(500);

    if (WIFI_ReadTcpData() == 1U)
    {
        if ((ESP32_Parser((uint8_t *)"ERROR") == 1U) ||
            (ESP32_Parser((uint8_t *)"CLOSED") == 1U) ||
            (ESP32_Parser((uint8_t *)"FAIL") == 1U))
        {
            WIFI_ClearServerState();
            return 0;
        }
    }

    return 1;
}
