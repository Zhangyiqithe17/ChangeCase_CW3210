
#include "user_I2C.h"


uint8_t u8Senddata[16] = {0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff};
// uint8_t u8Senddata[16] = {0x00};
uint8_t u8Recdata[16]= {0x00};
uint32_t u8SendLen=16;
uint32_t u8RecvLen=16;
uint8_t u8TransferMode = 0;
uint8_t u8State;
void I2C_Configuration(void)
{
	
	I2C_InitTypeDef I2C_InitStruct = {0};
	
	//I2C初始化
	I2C_InitStruct.PCLK_Freq    = 8000000;
    I2C_InitStruct.I2C_SCL_Freq = 500000;
    I2C_InitStruct.I2C_SCL_Source = I2C_SCL_SRC_GPIO;
    I2C_InitStruct.I2C_SDA_Source = I2C_SDA_SRC_GPIO;
	
	I2C1_DeInit();//复位IIC模块
    I2C_Master_Init(CW_I2C1,&I2C_InitStruct);//初始化模块
	I2C_AcknowledgeConfig(CW_I2C1,ENABLE);//ACK打开
    I2C_Cmd(CW_I2C1, ENABLE);//模块使能    I2C_CR.EN为1
}

void I2C1_IRQHandlerCallback(void)
{
    static uint8_t* pBuffPtr;
    static uint32_t XferCount;
    if(Get_Single_key_flag() == false)
        return;
    // PB03_SETHIGH();
    u8State = CW_I2C1->STAT;
    if (u8TransferMode == 0)/////////////////////////发送数据
    {
        switch (u8State)
        {
            case 0x08:    //发送完START信号
            case 0x10:    // 已发送重复起始信号
                pBuffPtr = u8Senddata;
                XferCount = u8SendLen;
                CW_I2C1->CR_f.STA = 0;
                CW_I2C1->DR = I2C_SLAVEADDRESS & 0xFE;    // 从机地址，按8位格式,最后一位为读写控制 
                               
                break;
            case 0x18:   //发送完SLA+W信号,并收到ACK
            case 0x28:   //发送完1字节数据,并收到ACK
                if (XferCount > 0)
                {    // 数据尚未发送完成
                    CW_I2C1->DR = *pBuffPtr;
                    pBuffPtr++;
                    XferCount--;
                }
                else    // 数据已发送完成
                {
                    CW_I2C1->CR_f.STO = 1;
                    CW_I2C1->CR_f.SI = 0;                    
                    u8TransferMode = 3;    // 完成                   
                    return;
                }
                break;
#if 1//返回NACK也继续往下发
            case 0x20:    //发送完SLA+W后从机返回NACK
            case 0x30:    //已发送数据字节，接收 NACK
                if (XferCount > 0)
                {    // 数据尚未发送完成
                    CW_I2C1->DR = *pBuffPtr;
                    pBuffPtr++;
                    XferCount--;
                }
                else    // 数据已发送完成
                {
                    CW_I2C1->CR_f.STO = 1;
                    CW_I2C1->CR_f.SI = 0;                    
                    u8TransferMode = 3;    // 完成                   
                    return;
                }
                break;
#else
            case 0x20:    //发送完SLA+W后从机返回NACK
            case 0x30:    //已发送数据字节，接收 NACK
                CW_I2C1->CR_f.STO = 1;
                CW_I2C1->CR_f.SI = 0;                
                u8TransferMode = 3;    // 完成              
                return;
#endif
            default:            
                break;
        }
        CW_I2C1->CR_f.SI = 0;    // 清中断标志
    }
    else if (u8TransferMode == 1)/////////////////////////接收数据
    {
        switch(u8State)
        {
            case 0x08:   //发送完START信号
            case 0x10:   // 已发送重复起始信号
                pBuffPtr = u8Recdata;
                XferCount = u8RecvLen;
                CW_I2C1->CR_f.STA = 0;
                CW_I2C1->DR = I2C_SLAVEADDRESS | 0x01;    // 从机地址，按8位格式,最后一位为读写控制
                break;
            case 0x40:   //发送完SLA+R信号，开始接收数据               
                CW_I2C1->CR_f.AA = 1;
                break;
            case 0x50:   //接收完一字节数据，在接收最后1字节数据之前设置AA=0;
                *pBuffPtr = CW_I2C1->DR;
                pBuffPtr++;
                XferCount--;
                if (XferCount == 1)
                {
                    CW_I2C1->CR_f.AA = 0;
                }
                break;
            case 0x58:   //接收到一个数据字节，且NACK已回应
                *pBuffPtr = CW_I2C1->DR;
                XferCount--;
                CW_I2C1->CR_f.STO = 1;
                CW_I2C1->CR_f.SI = 0;                
                u8TransferMode = 3;    // 完成                
                return;                    
            case 0x38:   //主机在发送 SLA+W 阶段或者发送数据阶段丢失仲载  或者  主机在发送 SLA+R 阶段或者回应 NACK 阶段丢失仲裁                              
            case 0x48:   //发送完SLA+R后从机返回NACK
                CW_I2C1->CR_f.STO = 1;
                CW_I2C1->CR_f.SI = 0;
                u8TransferMode = 3;    // 完成
                return ;                
            default:                
                break;
        }        
        CW_I2C1->CR_f.SI = 0;// 清中断标志
    }
    else
    {
        CW_I2C1->CR_f.SI = 0;// 清中断标志
    }
}

void IIC_Master_Send(void)
{  
    uint8_t send_ret = 0;
#if 1
    uint32_t Send_Time = 0;
    if(Get_Single_key_flag() == false)
        return;

    // 准备发送的数据
    // for (int i = 0; i < 16; i++)
    // {
    //     u8Senddata[i] = ~i;
    // }
    // 启动发送
    u8TransferMode = 0;    // 0:发送， 1:接收 传入中断
    u8SendLen = 16;     // 发送的数据长度
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动  I2C_CR.STA = 1
    
    // 等待中断传输完成 
     while (u8TransferMode != 3 && Send_Time < 10000){
        Send_Time++;
        // I2C1_IRQHandlerCallback();
        if(Send_Time%100 == 0)
            printf("S%x-%d ",u8State,u8TransferMode);
        // if(I2C_GetIrq(CW_I2C1))
        //     PB03_SETHIGH();
     } 
     Set_Single_key_flag(false); 
     if(u8TransferMode == 3)
     {
        printf("send success\n");
     }else{   
        printf("Send fail\n");
     }    
#if 0 //接收
    u8TransferMode = 1;
    u8RecvLen = 16;
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动
    
    // 等待中断传输完成 
    while (u8TransferMode != 3); 
#endif
#else
    if(Get_Single_key_flag() == false)
        return;
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS, u8Senddata, 16);
    printf("send ret:%d\n",send_ret);
    Set_Single_key_flag(false); 
#endif

}

uint8_t Get_Transf_mode(void)
{
    return u8TransferMode;
}

uint8_t Get_u8_state(void)
{
    return u8State;
}