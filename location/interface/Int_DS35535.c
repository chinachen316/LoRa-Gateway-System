#include "Int_DS35535.h"


// 片选信号
#define CS_H (HAL_GPIO_WritePin(DS35535_CS_GPIO_Port, DS35535_CS_Pin, GPIO_PIN_SET))
#define CS_L (HAL_GPIO_WritePin(DS35535_CS_GPIO_Port, DS35535_CS_Pin, GPIO_PIN_RESET))

// 设备地址
#define ADDR 0x27
#define ADDR_R 0x4F
#define ADDR_W 0x4E

// 寄存器地址
#define CHIP_ID 0x01
#define USER_SET 0xC3
#define STEP_CNT_L 0xC4
#define STEP_CNT_M 0xC5
#define STEP_CNT_H 0xC6


// 一个读寄存器方法 寄存器地址和接收地址
void Int_DS35535_Read_Reg(uint8_t reg_addr, uint8_t *reg_data)
{
    CS_L;

    ComDelayMs(5);
    
    HAL_I2C_Mem_Read(&hi2c1, ADDR_R, reg_addr, I2C_MEMADD_SIZE_8BIT, reg_data, 1, 1000);

    CS_H;
    ComDelayMs(12);
}

// 写入寄存器方法

void DS35535_Write_Reg(uint8_t reg_addr, uint8_t reg_data)
{

    CS_L;

    ComDelayMs(5);
    // HAL_I2C_Master_Transmit(&hi2c1, );
    // HAL_I2C_Mem_Read(&hi2c1, ADDR_R, reg_addr, I2C_MEMADD_SIZE_8BIT, reg_data, 1, 1000);
    HAL_I2C_Mem_Write(&hi2c1, ADDR_W, reg_addr, I2C_MEMADD_SIZE_8BIT, &reg_data, 1, 1000);

    CS_H;
    ComDelayMs(12);
}


void Int_DS35535_Init(void)
{
    // 1. 初始化驱动
    MX_I2C1_Init();
    // 2. 初始化寄存器
    uint8_t reg_data = 0xff;
    Int_DS35535_Read_Reg(CHIP_ID, &reg_data);
    
    uint8_t wreg_data = 0x18;
    wreg_data &= ~(0x01 << 4);
    wreg_data |= (0x01 << 1);
    wreg_data |= (0x01 << 2);
    DS35535_Write_Reg(USER_SET, wreg_data);
    Debug_printf("======================ds3553初始化完成===================================\n");
    
}

void Int_DS35535_Get_Step(uint32_t *step)
{
    // 读取寄存器中的步数
    uint8_t step_l = 0;
    uint8_t step_m = 0;
    uint8_t step_h = 0;
    Int_DS35535_Read_Reg(STEP_CNT_L, &step_l);
    Int_DS35535_Read_Reg(STEP_CNT_M, &step_m);
    Int_DS35535_Read_Reg(STEP_CNT_H, &step_h);

    *step = (step_h << 16) | (step_m << 8) | step_l;

}

