#ifndef IIC_H__
#define IIC_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"

#define I2C_SLAVEADDRESS        0x0C

#define  I2C1_SCL_GPIO_PORT       CW_GPIOA
#define  I2C1_SCL_GPIO_PIN        GPIO_PIN_6    //如果改动口线则GPIO初始化代码需要做同步修改
#define  I2C1_SDA_GPIO_PORT       CW_GPIOA
#define  I2C1_SDA_GPIO_PIN        GPIO_PIN_5   //如果改动口线则GPIO初始化代码需要做同步修改

#define I2C_SCL_FREQ        100000//100000 I2C通讯速率

#define IIC_BUFF_MAXLEN         16//最大字节数

extern void I2C_Configuration(void);
// extern void I2C1_IRQHandlerCallback(void);
extern void I2C1_IRQHandlerCallback(uint8_t* pBuffPtr,uint32_t XferCount);
void IIC_Master_Send(void);
uint8_t Get_Transf_mode(void);
uint8_t Get_u8_state(void);
void Task_Display_Led(void);
#endif

