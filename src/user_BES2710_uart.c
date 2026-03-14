#include "user_BES2710_uart.h"

uint8_t BES2710_Reset_f;
uint8_t BES2710_LOW_Time;
void Task_BES2710_Reset(void)
{
    if(BES2710_Reset_f){
        BES2710_LOW_Time--;
        if(BES2710_LOW_Time == 0){
            BES2710_Reset_f = false;
            // PA01_SETHIGH();
            BT_ON_SET_HIGH;
        }
    }
}

void BES2710_Write_Byte(uint8_t *wdata,uint8_t length)
// void BES2710_Write_Byte(char *wdata,uint8_t length)
{
    // uint8_t i;
    // GPIO_InitTypeDef GPIO_InitStructure = {0};
    
    COMM_TX2_ENABLE;//
    COMM_TX2_SETLOW;
    SysTickDelay(2);
    // GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);//COMM_TX2_PIN
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);
    UART_mode_Set(COMM_TX2_UARTx,DIRECTION_TRX,UART_DOUBLE);
  
    UART_SendBuff(COMM_TX2_UARTx, wdata,length);
    while(UART_GetFlagStatus(COMM_TX2_UARTx , UART_FLAG_TXE) == RESET);
    COMM_TX2_SETLOW;
    // SysTickDelay(1);

    // GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    // GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);
    
    // UART_mode_Set(COMM_TX2_UARTx,DIRECTION_TRX,UART_DOUBLE);    
}

uint8_t Find_cmd(uint8_t cmd)
{
    uint8_t i=0;
    while(i<20){
        if(bt_return_buff[i] == cmd){  
            if(bt_return_buff[i+1] >= 0xe7 && bt_return_buff[i+1] <= BT_CMD_MAX)
                return i;
            else
                i++;      
        }else{
            i++;
        }     
    }
    return 0xff;
}
void Set_BES2710_Wakeup(void)//唤醒帧
{
    uint8_t j,i = 0;
    uint16_t crc;
    BES2710_SendBuff[i++] = 0x37;
    BES2710_SendBuff[i++] = 0xea;
    BES2710_SendBuff[i++] = 0x01;
    BES2710_SendBuff[i++] = 0xff;
    crc = cmd_checksum((uint8_t *)BES2710_SendBuff,i);////
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    BES2710_Write_Byte((uint8_t *)BES2710_SendBuff,i);
    printf("MCUwaup->");
    for(j=0;j<i;j++){
        printf("%x,",BES2710_SendBuff[j]);
    }
    for(j=0;j<i;j++)
        BES2710_SendBuff[j] = 0;
}

void Set_BES2710_Sleep(void)
{
    //\nAT+POFF\n 
    BES2710_SendBuff[0] = 0xA;//"\n";
    BES2710_SendBuff[1] = 0x41;//"A"
    BES2710_SendBuff[2] = 0x54;//"T";//
    BES2710_SendBuff[3] = 0x2B;//"+";//
    // crc = cmd_checksum(BES2710_SendBuff,4);
    BES2710_SendBuff[4] = 0x50;//"P";
    BES2710_SendBuff[5] = 0x4F;//"O";
    BES2710_SendBuff[6] = 0x46;//"F";
    BES2710_SendBuff[7] = 0x46;//"F";
    BES2710_SendBuff[8] = 0xA;//"\n";
    BES2710_Write_Byte((uint8_t *)BES2710_SendBuff,9);
    memset(BES2710_SendBuff, 0, sizeof((char *)BES2710_SendBuff)); // 将数组的每个字节设置为 '0'
}



void BES2710_Send_Command(uint8_t cmd,uint8_t state)
{
    uint8_t j,i=0;
    uint16_t crc;
    Clear_All_Data_in_Buff(20,bt_return_buff,&BT_rxbuff_num);
    Set_BES2710_Wakeup();
    BES2710_SendBuff[i++] = 0x37;
    BES2710_SendBuff[i++] = cmd;
    BES2710_SendBuff[i++] = 0x01;
    BES2710_SendBuff[i++] = state;
    crc = cmd_checksum((uint8_t *)BES2710_SendBuff,i);////
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    BES2710_Write_Byte((uint8_t *)BES2710_SendBuff,i);
    #if 0
    printf("MCUSend->%x:%x ",cmd,state);
    #else
    printf("\nMCUSend->");
    for(j=0;j<i;j++){
        printf("%x,",BES2710_SendBuff[j]);
    }
    
    #endif
    // memset(BES2710_SendBuff, 0, sizeof(BES2710_SendBuff));
    for(j=0;j<i;j++)
        BES2710_SendBuff[j] = 0;
}

void BES2710_return_Command(uint8_t cmd)
{
    uint8_t j,i=0;
    uint16_t crc;
    memset(BES2710_SendBuff, 0, sizeof((char *)BES2710_SendBuff)); 
    if(cmd == 0xea)//唤醒帧不应答
        return;
    BES2710_SendBuff[i++] = 0x74;
    BES2710_SendBuff[i++] = cmd;
    switch(cmd){
        case 0xeb:
            BES2710_SendBuff[i++] = 0x03;
            BES2710_SendBuff[i++] = YEAR_VERSION_CHAR;
            BES2710_SendBuff[i++] = WEEK_VERSION_CHAR;
            BES2710_SendBuff[i++] = OUTPUT_VERSION_CHAR;
            break;
        default:
            BES2710_SendBuff[i++] = 0x01;
            BES2710_SendBuff[i++] = Sta_2710;
            break;
    }
    crc = cmd_checksum((uint8_t *)BES2710_SendBuff,i);
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    // BES2710_Write_Byte(&BES2710_SendBuff[0],i);
    BES2710_Write_Byte((uint8_t *)BES2710_SendBuff,i);
    printf("<-Ack2710:");
    for(j=0;j<i;j++)  
        printf("%x,",BES2710_SendBuff[j]);
}
void Uart1_DataHandle_Comm(void);
void BES2710_Receive_Command(void)
{
    uint8_t i;
    Uart1_DataHandle_Comm();
    if(BT_COMM_St)
    {
        
        if(Find_cmd(0x47) == 0xff && Find_cmd(0x73) == 0xff){
            BT_rxbuff_num = 0;
            BT_COMM_St = 0;
            printf("comm err\n");
            return;
        }
            
        if(Find_cmd(0x73) != 0xff){
#if 1
            printf("<-AckMCU:");//MCU->2710 2710的回复
            for(i=Find_cmd(0x73);i<(Find_cmd(0x73)+bt_return_buff[Find_cmd(0x73)+2]+5);i++)
                printf("%x,",(int)bt_return_buff[i]);
            printf("\n");
#endif
        }
        if(Find_cmd(0x47) != 0xff){
#if 1
            printf("2710Send->");//2710->MCU 2710主动发送  
            // for(i=0;i<20;i++)
            for(i=Find_cmd(0x47);i<(Find_cmd(0x47)+bt_return_buff[Find_cmd(0x47)+2]+5);i++)
                printf("%x,",(int)bt_return_buff[i]);
            printf("\n");
#endif
            Cmd_2710 = bt_return_buff[Find_cmd(0x47)+1];
            Sta_2710 = bt_return_buff[Find_cmd(0x47)+3];
            
            switch(Cmd_2710){
                case BT_CMD_WAKEUP://唤醒帧

                    break;
                case BT_CMD_PAIR_STATE://配对状态
                    BT_Pair_St = Sta_2710;
                    if(BT_Pair_St == 0x01){
                        DisplayStatus = STATUS_PAIRING;
                        DisplayTimer = 0xff;
                        // printf("BT Enter pair\n");
                    }else if(EP_Pair_St == 0x02 && BT_Pair_St == 0x02){
                        DisplayStatus = STATUS_EARPHONE_PAIR_OK;
                        DisplayTimer = DISPLAY_3_SEC;                        
                    }else if(EP_Pair_St != 0x01){
                        DisplayStatus = STATUS_IDLE;
                    }
                    break;
                case BT_CMD_RECORD_STATE://录制
                    if(Sta_2710){
                        DisplayStatus = STATUS_BT_RECODING;
                        DisplayTimer = 0xff;
                    }else{
                        DisplayStatus = STATUS_IDLE;
                    }
                    break;
                case BT_CMD_TRANS_STATE://翻译
                    if(Sta_2710){
                        DisplayStatus = STATUS_BT_TRANSLATING;
                        DisplayTimer = 0xff;
                    }else{
                        DisplayStatus = STATUS_IDLE;
                    }
                    break;
                case BT_CMD_PWR_STATE://开机//关机
                    BT_PWRON_St = Sta_2710;
                    break;
                default:
                    BT_COMM_St = 0;
                    break;
            }
            //向2710返回指令
            BES2710_return_Command(Cmd_2710);
        }
            
        BT_COMM_St = 0;
        Clear_All_Data_in_Buff(20,bt_return_buff,&BT_rxbuff_num);
#if 0
        BT_rxbuff_num = 0;
        for(i=0;i<RX_LEN;i++){
            bt_return_buff[i] = 0;
        }
#endif            
        
    }
}


void Uart1_DataHandle_Fac(void)
{
    static int Fac_handle_addr = 0;
#if 0
    if(Fac_rxbuff_num == 0)
        {
            // if(Recv_buff == 'A')
            if(strncmp(&Recv_buff,"A",1)==0)
            {   
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff;               
                Fac_rxbuff_num++;
            }

        }   
        else if(Fac_rxbuff_num == 1)
        {
            // if(Recv_buff == "T")
            if(strncmp(&Recv_buff,"T",1)==0)
            {
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff; 
                Fac_rxbuff_num++;
            }
            else
            {
                Fac_rxbuff_num=0;
            }
        }
        else if(Fac_rxbuff_num == 2)
        {
            // if(Recv_buff == "+")
            if(strncmp(&Recv_buff,"+",1)==0)
            {
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff; 
                Fac_rxbuff_num++;
            }
            else
            {
                Fac_rxbuff_num=0;
            }
        }
        else //if(Fac_rxbuff_num < RX_MAX_LEN)
        {
            UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff;
            Fac_rxbuff_num++;	
            if(uart_testmode == 0){
                if(strncmp(&UART_Fac_rxbuff[0],"AT+MFacIn",9)==0){
                    uart_testmode = 1;
                    uart_testmode_timeout = 45000;//设置15分钟超时
                    for(i=0;i<RX_MAX_LEN;i++){
                        UART_Fac_rxbuff[i] = 0;
                    }
                    Fac_rxbuff_num = 0;
                }
                
            } 
                                
        }
#endif
}
void Uart1_DataHandle_Comm(void)
{
    static int Comm_handle_addr = 0;
    uint8_t Rec_cmd_index,Rec_cmd_length;
    Rec_cmd_index = Find_cmd(0x47);
#if 1
    //删除ea唤醒帧
    if(bt_return_buff[Rec_cmd_index+1] == 0xea){
        Rec_cmd_length = bt_return_buff[Rec_cmd_index+2] + 5;
        Clear_Head_Datas_in_Buff(20,bt_return_buff,Rec_cmd_length);
    }
    if((Find_cmd(0x73) != 0xff)){
        BT_COMM_St = 1;
    }else if((Find_cmd(0x47) != 0xff)){
        BT_COMM_St = 2;
    }else{
        BT_COMM_St = 0;
    }

#endif
}


void Add_Data_to_Buff(uint8_t data,uint8_t *Buff,uint8_t *Buff_addr)//fifo
{
    uint8_t max = RX_LEN;
    if(Buff == (uint8_t *)UART_Fac_rxbuff)
        max = RX_MAX_LEN;
    if(*Buff_addr > max)
        *Buff_addr = 0;
    *(Buff + *Buff_addr) =  data;
    (*Buff_addr) += 1;
}

void Clear_All_Data_in_Buff(uint8_t size,uint8_t *Buff,uint8_t *Buff_addr)
{
    uint8_t i;
    for(i=0;i<size;i++){
        *(Buff + i) = 0;
    }
    *Buff_addr = 0;
}

void Clear_Head_Data_in_Buff(uint8_t size,uint8_t *Buff)
{
    uint8_t i=0;
    *Buff = 0;
    for(i=1;i<size;i++){
         *(Buff+i-1) = *(Buff+i);
    }
}

void Clear_Head_Datas_in_Buff(uint8_t size,uint8_t *Buff,uint8_t cnt)
{
    uint8_t i=0;
    for(i=0;i<cnt;i++){
        *(Buff+i) = 0;
    }
    for(i=cnt;i<size;i++){
         *(Buff+i-cnt) = *(Buff+i);
    }
}