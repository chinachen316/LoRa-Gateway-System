#include "ComTool.h"

void ComDelayUs(uint16_t us)
{
    uint32_t tmp = (us * 72) / 9;

    while (tmp--)
    {
        __NOP();
    }
    
}

void ComDelayMs(uint16_t ms)
{
    HAL_Delay(ms);
}

void ComDelayS(uint16_t s)
{
    while (s--)
    {
        HAL_Delay(1000);
    }
    
}
