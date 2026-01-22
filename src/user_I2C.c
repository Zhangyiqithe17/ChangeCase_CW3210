
#include "user_I2C.h"


uint8_t u8Senddata[16] = {0x10,0x11,0x22,0x33,0x44,0x55,0x66,0x77,0x88,0x99,0xaa,0xbb,0xcc,0xdd,0xee,0xff};
uint8_t u8Senddata2[16] = {0x72,0x12,0x22,0x32,0x42,0x52,0x62,0x72,0x82,0x92,0xa2,0xb2,0xc2,0xd2,0xe2,0xf2};
// uint8_t u8Senddata[16] = {0x00};

uint8_t u8Recdata[16]= {0x00};
uint32_t u8SendLen=16;
uint32_t u8RecvLen=16;
uint8_t u8TransferMode = 0;//IIC读写模式 0:发送数据 1:接收数据
uint8_t u8State;

uint8_t IIC_Comm_cnt = 0;//IIC指令

uint8_t *IIC_Send_p = NULL;//数组指针
uint8_t IIC_Rec_ret = 0;
uint8_t IIC_Send_length;//指令长度(除了设备信号之外)
void I2C_Configuration(void)
{
	
	I2C_InitTypeDef I2C_InitStruct = {0};
	
	//I2C初始化
	I2C_InitStruct.PCLK_Freq    = 8000000;//8000000
    I2C_InitStruct.I2C_SCL_Freq = I2C_SCL_FREQ;//100kHZ
    I2C_InitStruct.I2C_SCL_Source = I2C_SCL_SRC_GPIO;
    I2C_InitStruct.I2C_SDA_Source = I2C_SDA_SRC_GPIO;
	
	I2C1_DeInit();//复位IIC模块
    I2C_Master_Init(CW_I2C1,&I2C_InitStruct);//初始化模块
	I2C_AcknowledgeConfig(CW_I2C1,ENABLE);//ACK打开
    I2C_Cmd(CW_I2C1, ENABLE);//模块使能    I2C_CR.EN为1
}

void I2C1_IRQHandlerCallback(uint8_t *pBuffPtr,uint32_t XferCount)
{
    static uint32_t XferCnt;
    static uint8_t  *pbuf_addr;
    if(!IIC_Comm_cnt)//触发IIC通讯条件
        return;
    u8State = CW_I2C1->STAT;
    if (u8TransferMode == 0)/////////////////////////发送数据
    {
        switch (u8State)
        {
            case 0x08:    //发送完START信号
            case 0x10:    // 已发送重复起始信号
                // pBuffPtr = u8Senddata;//u8Senddata2
                // pBuffPtr = u8Senddata2;
                // XferCnt = u8SendLen;
                XferCnt = XferCount;
                pbuf_addr = pBuffPtr;
                CW_I2C1->CR_f.STA = 0;
                CW_I2C1->DR = I2C_SLAVEADDRESS & 0xFE;    // 从机地址，按8位格式,最后一位为读写控制 
                               
                break;
            case 0x18:   //发送完SLA+W信号,并收到ACK
            case 0x28:   //发送完1字节数据,并收到ACK
                if (XferCnt > 0)
                {    // 数据尚未发送完成
                    CW_I2C1->DR = *pbuf_addr;
                    pbuf_addr++;
                    XferCnt--;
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
                if (XferCnt > 0)
                {    // 数据尚未发送完成
                    CW_I2C1->DR = *pbuf_addr;
                    pbuf_addr++;
                    XferCnt--;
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
                pbuf_addr = pBuffPtr;//
                XferCnt = XferCount;
                CW_I2C1->CR_f.STA = 0;
                CW_I2C1->DR = I2C_SLAVEADDRESS | 0x01;    // 从机地址，按8位格式,最后一位为读写控制
                break;
            case 0x40:   //发送完SLA+R信号，开始接收数据               
                CW_I2C1->CR_f.AA = 1;
                break;
            case 0x50:   //接收完一字节数据，在接收最后1字节数据之前设置AA=0;
                *pbuf_addr = CW_I2C1->DR;
                pbuf_addr++;
                // XferCnt--;
                if (XferCnt == 2)
                {
                    CW_I2C1->CR_f.AA = 0;
                }
                XferCnt--;
                break;
            case 0x58:   //接收到一个数据字节，且NACK已回应
                *pbuf_addr = CW_I2C1->DR;
                XferCnt--;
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
    if(!IIC_Comm_cnt)
        return;

    // 启动发送
    u8TransferMode = 0;    // 0:发送， 1:接收 传入中断
    u8SendLen = 16;     // 发送的数据长度
    I2C_GenerateSTART(CW_I2C1, ENABLE);   // 启动  I2C_CR.STA = 1
    
    // 等待中断传输完成 
    while (u8TransferMode != 3 && Send_Time < 10000){
        Send_Time++;
        // if(Send_Time%100 == 0)
        //     printf("S%x-%d ",u8State,u8TransferMode);
    } 
    IIC_Comm_cnt--;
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
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS, u8Senddata, 16);
    printf("send ret:%d\n",send_ret);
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

uint8_t LED_Show_Time;
void Task_Display_Led(void)	
{
    static uint8_t prev_led_st;
    static uint8_t LED_time = 0;
    if(LED_f){//tws
        LED_time++;
        DisplayTimer = 0;
        if(LED_time == 1){//red
            ICP_Write(LED_DRIVER_ADDR,0x02,0x01);
            ICP_Write(LED_DRIVER_ADDR,0x03,0x00);
        }else if(LED_time == 2){//blue
            // LED_time = 0;
            ICP_Write(LED_DRIVER_ADDR,0x02,0x0D);
            ICP_Write(LED_DRIVER_ADDR,0x03,0xFB);
        }
        else if(LED_time == 3){//green
            // LED_time = 0;
            ICP_Write(LED_DRIVER_ADDR,0x02,0x16);
            ICP_Write(LED_DRIVER_ADDR,0x03,0xFD);
            
        }else if(LED_time == 4){//white
            // LED_time = 0;
            ICP_Write(LED_DRIVER_ADDR,0x02,0x04);
            ICP_Write(LED_DRIVER_ADDR,0x03,0xF9);
        }else if(LED_time == 5){//no
            LED_time = 0;
            LED_f = false;
            ICP_Write(LED_DRIVER_ADDR,0x02,0xff);
            ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
        }
    }else{
        if(prev_led_st != DisplayStatus){
        prev_led_st = DisplayStatus;
        switch(DisplayStatus){
            case STATUS_OPEN_CASE:
            case STATUS_CLOSE_CASE:
                ICP_Write(LED_DRIVER_ADDR,0x02,0x07);//no
                ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
                break;
            // case STATUS_EARPHONE_INOUT:
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0x00);//no
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0x00);
            //     break;
            case STATUS_EP_L_IN:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xff);//green wu wu
                ICP_Write(LED_DRIVER_ADDR,0x03,0xfd);
                break;
            case STATUS_EP_L_OUT:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xff);//red wu wu
                ICP_Write(LED_DRIVER_ADDR,0x03,0xf8);
                break;

            case STATUS_EP_R_IN:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xfe);//wu green wu
                ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
                break;

            case STATUS_EP_R_OUT:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xfc);//wu red wu
                ICP_Write(LED_DRIVER_ADDR,0x03,0xf7);
                break;
            
            case STATUS_USB_PLUGIN:
            case STATUS_BT_ON:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xef);//wu blue wu
                ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
                break;
            case STATUS_2s_KEY:
                ICP_Write(LED_DRIVER_ADDR,0x02,0x16);
                ICP_Write(LED_DRIVER_ADDR,0x03,0xFD);
                break;
            case STATUS_EP_RST:
                ICP_Write(LED_DRIVER_ADDR,0x02,0x0D);
                ICP_Write(LED_DRIVER_ADDR,0x03,0xFB);
                break;

            case STATUS_IDLE:
                ICP_Write(LED_DRIVER_ADDR,0x02,0xff);//no
                ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
                break;
                
            default:
                break;
        }
    }
        if(DisplayTimer){
            DisplayTimer--;
            if(DisplayTimer == 0){
                DisplayStatus = STATUS_IDLE;
                // ICP_Write(LED_DRIVER_ADDR,0x02,0xff);//no
                // ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
            }
        }
    }
            
    
}