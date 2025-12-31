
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
#if 0
    // 启动发送
    u8TransferMode = 0;    // 0:发送， 1:接收 传入中断
    IIC_Send_length = 1;     // 发送的数据长度
    IIC_Readdata = reg; //寄存器地址
    IIC_Send_p = &IIC_Readdata;
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动  I2C_CR.STA = 1
    
    // 等待中断传输完成 
    while (u8TransferMode != 3 && Send_Time < 10000){
        Send_Time++;
        if(Send_Time%100 == 0)
            printf("S%x-%d ",u8State,u8TransferMode);
    } 
    Send_Time = 0;
        
#if 1 //接收
    u8TransferMode = 1;
    IIC_Send_length = 1;
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动
    
    // 等待中断传输完成 
    // while (u8TransferMode != 3); 
    while (u8TransferMode != 3 && Send_Time < 10000){
        Send_Time++;
        if(Send_Time%100 == 0)
            printf("R%x-%d ",u8State,u8TransferMode);
    } 
    read_Ret = *IIC_Send_p; 
    Send_Time = 0;
    if(u8TransferMode == 3)
    {
        printf("receive success:%d\n",read_Ret);
        // IIC_Comm_cnt--;
        return read_Ret;
    }else{   
        printf("receive fail\n");
        // IIC_Comm_cnt--;
        return 0;
    }
#endif
#else
    return 0;
#endif
}

void ICP_Write(uint8_t reg, uint8_t wbuf)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
#if 0
    // if(!IIC_Comm_cnt)
    //     return;
    // 启动发送
    u8TransferMode = 0;    // 0:发送， 1:接收 传入中断
    IIC_Send_length = 2;     // 发送的数据长度
    IIC_Writedata[0] = reg;//寄存器地址
    IIC_Writedata[1] = wbuf;//写入数值
    IIC_Send_p = &IIC_Writedata[0];
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动  I2C_CR.STA = 1
    
    // 等待中断传输完成 
    while (u8TransferMode != 3 && Send_Time < 10000){
        Send_Time++;
        if(Send_Time%100 == 0)
            printf("S%x-%d ",u8State,u8TransferMode);
    } 
    Send_Time = 0;
    // IIC_Comm_cnt--;
    if(u8TransferMode == 3)
    {
        printf("send success\n");
    }else{   
        printf("Send fail\n");
    } 
#else
    IIC_Send_length = 2;     // 发送的数据长度
    IIC_Writedata[0] = reg;//寄存器地址
    IIC_Writedata[1] = wbuf;//写入数值
    IIC_Send_p = &IIC_Writedata[0];
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Se:%d\n",send_ret);
#endif
}





