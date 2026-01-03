
#include "user_sy8805.h"


extern uint8_t IIC_Comm_cnt;
extern uint8_t IIC_Send_length;
extern uint8_t u8TransferMode;
extern uint8_t u8State;
extern uint8_t *IIC_Send_p;


uint8_t IIC_Writedata[2]= {0x00};
uint8_t IIC_Readdata;


extern I2C_ErrorDef I2C_MasterSendDataToSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
extern I2C_ErrorDef I2C_MasterRecDataFromSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
uint8_t ICP_Read(uint8_t reg)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    uint8_t read_Ret = 0;
    IIC_Readdata = reg; //寄存器地址
    IIC_Send_p = &IIC_Readdata;
    IIC_Send_length = 1;
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Re:%d-%d\n",send_ret,IIC_Readdata);
    return 0;
}

void ICP_Write(uint8_t reg, uint8_t wbuf)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    IIC_Send_length = 2;     // 发送的数据长度
    IIC_Writedata[0] = reg;//寄存器地址
    IIC_Writedata[1] = wbuf;//写入数值
    IIC_Send_p = &IIC_Writedata[0];
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Wr:%d\n",send_ret);
}







