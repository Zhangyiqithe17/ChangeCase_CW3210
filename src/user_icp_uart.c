#include "user_icp_uart.h"


uint8_t UART0_tx_buff[10];
uint8_t sy5501_cmdchx;
uint8_t sy5501_cmdbit;
uint8_t sy5501_cmdlen=CMDLEN_MAX;
uint8_t UART0_rx_cmd;
uint8_t UART0_tx_flag;
uint8_t UART0_rx_buff[RX_MAX_LEN];
uint8_t Earphone_L_Addr[6];
uint8_t Earphone_R_Addr[6];
uint8_t UART0_rx_timout;
uint16_t UART0_rx_crc;
uint16_t UART1_rx_crc;
uint8_t icp_cmdcnt;
uint8_t icp_cmdtimer;
uint8_t BT_COMM_St;//通讯状态：//空闲//MCU发送//MCU接收
uint8_t BT_Pair_St;
uint8_t BT_PWRON_St;
uint8_t Pair_flag;
uint8_t Cmd_2710;
uint8_t Sta_2710;
 // 传给耳机的电量百分比
uint8_t BatteryEarPrecent;  


void UART_Write_Byte(uint8_t *wdata,uint8_t length)
{
    COMM_TX1_ENABLE;//
    COMM_TX1_SETLOW;
    // SysTickDelay(30);
    SysTickDelay(5);
    UART_SendBuff(COMM_TX1_UARTx, wdata,length);
    while(UART_GetFlagStatus(COMM_TX1_UARTx, UART_FLAG_TXE) == RESET);
    COMM_TX1_SETLOW;
    COMM_TX1_DISABLE;
    SysTickDelay(2);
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
    BES2710_Write_Byte(&BES2710_SendBuff[0],9);
    memset(BES2710_SendBuff, 0, sizeof((char *)BES2710_SendBuff)); // 将数组的每个字节设置为 '0'
}
void Set_BES2710_Wakeup(void)//唤醒帧
{
    uint8_t j,i = 0;
    uint16_t crc;
    BES2710_SendBuff[i++] = 0x37;
    BES2710_SendBuff[i++] = 0xea;
    BES2710_SendBuff[i++] = 0x01;
    BES2710_SendBuff[i++] = 0xff;
    crc = cmd_checksum(BES2710_SendBuff,i);////
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    BES2710_Write_Byte(BES2710_SendBuff,i);
    printf("MCUwaup->");
    for(j=0;j<i;j++){
        printf("%x,",BES2710_SendBuff[j]);
    }
    for(j=0;j<i;j++)
        BES2710_SendBuff[j] = 0;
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
void BES2710_Send_Command(uint8_t cmd,uint8_t state)
{
    uint8_t j,i=0;
    uint16_t crc;
    Set_BES2710_Wakeup();
    BES2710_SendBuff[i++] = 0x37;
    BES2710_SendBuff[i++] = cmd;
    BES2710_SendBuff[i++] = 0x01;
    BES2710_SendBuff[i++] = state;
    crc = cmd_checksum(BES2710_SendBuff,i);////
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    BES2710_Write_Byte(&BES2710_SendBuff[0],i);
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
    crc = cmd_checksum(BES2710_SendBuff,i);
    BES2710_SendBuff[i++] = crc;
    BES2710_SendBuff[i++] = crc>>8;
    BES2710_Write_Byte(&BES2710_SendBuff[0],i);
    printf("<-Ack2710:");
    for(j=0;j<i;j++)  
        printf("%x,",BES2710_SendBuff[j]);
}
void BES2710_Receive_Command(void)
{
    uint8_t i;
    if(BT_COMM_St){
        // switch(BT_COMM_St)
        if(BT_COMM_St)
        {
            // case 1:
            // printf("COMM:%d\n",BT_COMM_St);
            if(Find_cmd(0x47) == 0xff && Find_cmd(0x73) == 0xff){
                BT_rxbuff_num = 0;
                BT_COMM_St = 0;
                return;
            }
                
            if(Find_cmd(0x73) != 0xff){
                printf("<-AckMCU:");//MCU->2710 2710的回复
#if 0
                for(i=0;i<(bt_return_buff[2]+5);i++)
                    printf("%x,",(int)bt_return_buff[i]);  
#else
                for(i=Find_cmd(0x73);i<(Find_cmd(0x73)+bt_return_buff[Find_cmd(0x73)+2]+5);i++)
                    printf("%x,",(int)bt_return_buff[i]);
#endif
                printf("\n");
            }
            if(Find_cmd(0x47) != 0xff){
                // printf("2710Send->:%d-%d ",Find_cmd(0x47),bt_return_buff[Find_cmd(0x47)+2]+5);//2710->MCU 2710主动发送  
                printf("2710Send->");//2710->MCU 2710主动发送  
                // for(i=0;i<20;i++)
                for(i=Find_cmd(0x47);i<(Find_cmd(0x47)+bt_return_buff[Find_cmd(0x47)+2]+5);i++)
                    printf("%x,",(int)bt_return_buff[i]);
                printf("\n");
                // BT_COMM_St = 5;//MCU将回复
#if 0                
                    Cmd_2710 = bt_return_buff[1];
                    Sta_2710 = bt_return_buff[3];
#else
                Cmd_2710 = bt_return_buff[Find_cmd(0x47)+1];
                Sta_2710 = bt_return_buff[Find_cmd(0x47)+3];
#endif
                
                switch(Cmd_2710){
                    case BT_CMD_WAKEUP://唤醒帧

                        break;
                    case BT_CMD_PAIR_STATE://配对状态
                        BT_Pair_St = bt_return_buff[3];
                        if(BT_Pair_St == 0x01){
                            DisplayStatus = STATUS_PAIRING;
                            DisplayTimer = 0xff;
                        }else{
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
                
                BT_rxbuff_num = 0;
                BT_COMM_St = 0;
                for(i=0;i<RX_LEN;i++){
                    bt_return_buff[i] = 0;
                }
              
            // case 5://向2710返回
            //     BT_COMM_St = 0;
            //     for(i=0;i<RX_LEN;i++)
            //         bt_return_buff[i]=0;
            //     break;
            // default://清除
                // for(i=0;i<RX_LEN;i++)
                //     bt_return_buff[i]=0;
                // memset(bt_return_buff, 0, sizeof((char *)bt_return_buff));
                // break;
        }
    }
}

//================================================
//
//
//
//================================================
// CRC16/CCITT-FLASE  
uint16_t cmd_checksum(const uint8_t * buffer, uint16_t size)
{
    uint16_t crc = 0xFFFF;
	if(size > RX_MAX_LEN)
		return crc;
    if (NULL != buffer && size > 0){
        while (size--) {
            crc = (crc >> 8) | (crc << 8);
            crc ^= *buffer++;
            crc ^= ((unsigned char) crc) >> 4;
            crc ^= crc << 12;
            crc ^= (crc & 0xFF) << 5;
        }
    }
    return crc;
} 

//-------------------------------------------------
// 给SY5501发送私有指令
// 从每个字节的最高位开始发，总共发61位，每位1ms，总时长61ms
//-------------------------------------------------
uint8_t Send_SY5501_Private_Command(en_chx_sel_t chx_sel, uint8_t sy5501_cmd)
{
	uint8_t j=0;
    uint8_t i=0;
//	uint8_t cmdbit;

	UART0_tx_buff[j++]=0x05;//00000101 S码
	UART0_tx_buff[j++]=0x00;//00000000 SYNC码
	UART0_tx_buff[j++]=0x00;//00000000 SYNC码
	UART0_tx_buff[j++]=0x88;//10001000 特征码
	UART0_tx_buff[j++]=0xe8;//11101000 特征码
	if(sy5501_cmd==0x21)//BAT 到 VSYS 路径切断 200ms 后再打开
	{
		UART0_tx_buff[j++]=0x88;//10001000 指令
		UART0_tx_buff[j++]=0x8e;//10001110 指令
	}
	else if(sy5501_cmd==0x22)//切断 BAT 到 VSYS 路径，然后 SY5501 自身也进入 ship mode。
	{
		UART0_tx_buff[j++]=0x88;
		UART0_tx_buff[j++]=0xe8;
	}
	else if(sy5501_cmd==0x23)//退出 ship mode
	{
		UART0_tx_buff[j++]=0x88;
		UART0_tx_buff[j++]=0xee;
	}
	else if(sy5501_cmd==0x24)//断开 VIN 到 VCC 路径，打开通讯通道，进入 TRX mode
	{
		UART0_tx_buff[j++]=0x8e;
		UART0_tx_buff[j++]=0x88;
//#ifdef ENABLE_PRINT_PAIR_COMMAND
//    	printf("enterTRX\n");  
//#endif		
	}
	else if(sy5501_cmd==0x25)//使能 VIN 到 VCC 路径，关闭通讯通道，退出 TRX mode
	{
		UART0_tx_buff[j++]=0x8e;
		UART0_tx_buff[j++]=0x8e;
//#ifdef ENABLE_PRINT_PAIR_COMMAND
//		printf("exitTRX\n");  
//#endif
	}
	UART0_tx_buff[j++]=0xff;//11111111 STOP
	
	// 发送61位数据
	sy5501_cmdchx = chx_sel;
	sy5501_cmdbit = 0x80;
	sy5501_cmdlen = 0;

	while(sy5501_cmdlen<CMDLEN_MAX);	// 中断内发数据

	return 1;
}

// 送命令前，备份状态
//static uint8_t temp_pwr_con1;
//static uint8_t temp_chn1_con1;
//static uint8_t temp_chn2_con1;
static uint8_t temp_data;
void ICP_Backup_Status(en_chx_sel_t chx_sel, uint8_t backup, uint8_t bcmden)
{
#if 1
    if(backup)
    {     
		temp_data = sy8805_bst_comm_en;
        if(bcmden)
        {     
            SY8805_BOOST_VOLR_EN();
            SysTickDelay(50);
            // SY8805_VOL_DI();
            // SY8805_VOR_DI();//不能关闭，否则通讯有问题
        	//使能通讯模式
        	if(chx_sel == OnlyCh1)
        	{
        		SY8805_VOXL_COMM_En(SetBit);
        		sy8805_bst_comm_en |= SY8805_EnCOMVOL;
				ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOL, sy8805_bst_comm_en);        
        	}
			else //if(chx_sel == OnlyCh2)
			{
				SY8805_VOXR_COMM_En(SetBit);
				sy8805_bst_comm_en |= SY8805_EnCOMVOR;
				ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOR, sy8805_bst_comm_en);
				// SY8805_COMR_TX_OUT_MODE;
				// SY8805_COMR_OUT_L;
				// Send_SY5501_Private_Command(OnlyCh2, 0x24); // 使耳机进入TRX模式
			}
            COMM_TX1_DISABLE;//作为普通io口发私有协议
            // COMM_TX2_DISABLE;
            // COMM_RX2_DISABLE;
            SysTickDelay(5);
            Send_SY5501_Private_Command(OnlyCh1, 0x24); // 使耳机进入TRX模式
            SysTickDelay(10);
            COMM_TX1_ENABLE;
            SY8805_COML_OUT_L;	
            
        }    
		else 
		{
            COMM_TX1_DISABLE;
			SY8805_COML_OUT_L;
			// 升压模式
			sy8805_bst_comm_en |= (SY8805_EN_BT|SY8805_EN_VOL|SY8805_EN_VOR);
			ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOR, sy8805_bst_comm_en);
	        // delay1ms(20);
            SysTickDelay(5);
		}
    }
    else
    {
        
        Earphone_stop_cnt[EP_L] = 0;
        Earphone_stop_cnt[EP_R] = 0;
        COMM_TX1_ENABLE;
		sy8805_bst_comm_en = temp_data;
		{
			ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOL, sy8805_bst_comm_en);
			// ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOR, sy8805_bst_comm_en);
		}
    	SleepTimer = DELAY_TO_SLEEP;
    }
#endif
}

//================================================
//
//
//
//================================================
#define COMMAND_LEN     5
#define COMMAND_TIMEOUT 10
uint8_t ICP_SendUART_Command(en_chx_sel_t chx_sel, uint8_t cmd)
{   
#if 1
    uint8_t i,j=0; 
    uint16_t crc = 0;
    uint8_t ret=0;
	
#if 0//def ENABLE_PRINT_CMD_COMMAND
    if(chx_sel == OnlyCh1)
        printf("L",0);
    else
        printf("R",0);
    printf("->Cmd: %x\n", cmd);
#endif 	

    // ICP_Backup_Status(chx_sel, 1, 1);
    
    UART0_rx_cmd = cmd;
    UART0_tx_flag = 1;
#if defined(ENABLE_FAC_TRANSLAT)
    if(cmd == ONEWIRE_CMD_FAC_CMD)
    {
    	for(j=0;j<Trans_rxbuff_num-2;j++)
    		UART0_rx_buff[j]=Fac_translate_buff[j];
		crc = cmd_checksum(UART0_rx_buff,j);
    	UART0_rx_buff[j++]=crc;
    	UART0_rx_buff[j++]=crc>>8;
		UART0_rx_cmd = UART0_rx_buff[1];
        for(j=0;j<Trans_rxbuff_num;j++)
            Fac_translate_buff[j] = 0;
    }else
#endif
    {
        if(chx_sel == OnlyCh1)
            UART0_rx_buff[j++]=0x34;    // 左耳帧头
        else
            UART0_rx_buff[j++]=0x35;    // 右耳帧头
        UART0_rx_buff[j++]=cmd;
        //UART0_rx_buff[j++]=cmd;
        //UART0_rx_buff[j++]=cmd;
        if(cmd==ONEWIRE_CMD_ENTER_TWS_L_PAIR)
        {
            UART0_rx_buff[j++]=0x06;
            for(i=0;i<6;i++)
            {
                if(chx_sel==OnlyCh1)
                {
                    UART0_rx_buff[j++] = Earphone_R_Addr[i];
                }
                else
                {
                    UART0_rx_buff[j++] = Earphone_L_Addr[i];
                }
            }
        }
        else if(cmd==ONEWIRE_CMD_CLOSE || cmd==ONEWIRE_CMD_OPEN 
                || cmd==ONEWIRE_CMD_CASE_INFO || cmd==ONEWIRE_CMD_POWEROFF)
        {	
            UART0_rx_buff[j++]=0x05;
            UART0_rx_buff[j++]=BatteryEarPrecent;   // 充电盒电量：0%，10%，20%。。。
            UART0_rx_buff[j++]=USBstatus;    // 
            UART0_rx_buff[j++]=YEAR_VERSION_CHAR;
            UART0_rx_buff[j++]=WEEK_VERSION_CHAR;
            UART0_rx_buff[j++]=OUTPUT_VERSION_CHAR;
        }
        else
            UART0_rx_buff[j++]=0x00;
        crc = cmd_checksum(UART0_rx_buff,j);
        UART0_rx_buff[j++]=crc;
        UART0_rx_buff[j++]=crc>>8;
    }
    //-------------------------------------------------
    
    ICP_Backup_Status(chx_sel, 1, 1);
    //-------------------------------------------------
    // 透传发送数据   
#if 0//def ENABLE_PRINT_CMD_COMMAND
    if(chx_sel == OnlyCh1)
        printf("L");
    else
        printf("R");
    printf("->");
	#if 1
    for(i=0;i<j;i++)
        printf("%x,",(int)UART0_rx_buff[i]);  
	#else
	printf("%x",(int)UART0_rx_buff[1]); 
	#endif
    printf("\n");
#endif 
    UART_Write_Byte(&UART0_rx_buff[0],j);
	//delay(200);		//等待发送完成
	UART0_tx_flag = 0;
    //-------------------------------------------------
    // 透传接收数据
    //memset(UART0_rx_buff,0,RX_MAX_LEN);
    //for(i=0;i<RX_MAX_LEN;i++)
	//	UART0_rx_buff[i]=0;
    UART0_rx_timout = 10;    // set rec timout
    UART0_rx_succ = 0;
	// if(chx_sel == OnlyCh1)
	{
		SY8805_COML_RX_IN_MODE;
	}
	// else //if(chx_sel == OnlyCh2)
	// {
	// 	SY8805_COMR_RX_IN_MODE;
	// }
	
    while(1)
    {   
    	if(ATIM_20ms_f)
		{
			ATIM_20ms_f = 0;
			// Key_Scan();
        }
		// if(flag_100ms)
        // {
        //     flag_100ms = 0; 
        //     Task_Display_Led(); 
		// }
#if 1
        if(UART0_rx_timout == 0)
        {
            // COMM_TX1_DISABLE;
            // DEBUG_TX_ENABLE;
            // SysTickDelay(10);
#if 1//def ENABLE_PRINT_CMD_COMMAND    
            //printf("<-T:", 0);
            if(uart_testmode)
                my_printf("<-Tout%d\n",Trans_rxbuff_num);
            else
                printf("<-Tout%d\n",Trans_rxbuff_num);
            // for(i=0;i<(UART0_rx_buff[2]+5);i++)
            //    printf("%x,",UART0_rx_buff[i]);  
            // printf("\n", 0);
            
#endif          
            break;
        }
#endif
        if(UART0_rx_succ)
        {
            COMM_TX1_DISABLE;
            DEBUG_TX_ENABLE;
            // DEBUG_RX_ENABLE;
            SysTickDelay(10);
			crc = cmd_checksum(UART0_rx_buff,UART0_rx_buff[2]+3);              
            // if(crc == UART0_rx_crc)
            {
#if 1//def ENABLE_PRINT_CMD_COMMAND    
                if(uart_testmode){
                    my_printf("<-Ack:");
                    for(i=0;i<(ep_return_buff[2]+5);i++)
                        my_printf("%x,",(int)ep_return_buff[i]);  
                    my_printf("\n");
                }
#if 1
                else if(ep_return_buff[1] != ONEWIRE_CMD_BT_STATE){
                // else {
                    printf("<-Ack:");
                    for(i=0;i<(ep_return_buff[2]+5);i++)
                        printf("%x,",(int)ep_return_buff[i]);  
                    printf("\n");
                }
#endif
				
#endif    

// #if 1//产测透传
#if defined(ENABLE_FAC_TRANSLAT)
                if(FACTORY_RX_END){
                    for(j=0;j<Trans_rxbuff_num;j++)
                        Fac_translate_buff[j] = ep_return_buff[j];
                }else
#endif

                {
                    switch(ep_return_buff[1]){
                        case ONEWIRE_CMD_BT_STATE://0xe6
                            if(chx_sel==OnlyCh1){
                                Earphone_batcap[EP_L] = ep_return_buff[4];
                            }else if(chx_sel==OnlyCh2){
                                Earphone_batcap[EP_R] = ep_return_buff[4];
                            }
                            if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
                                if(ep_return_buff[3] & 0x80){//主耳
                                    Earphone_BT_State = (ep_return_buff[3]&0x7f);
                                    // if(event_state != EVENT_EP_R_IN && event_state != EVENT_EP_L_IN)
                                    {//非入仓灯效
                                        if(Earphone_BT_State == 0x01 /*&& DisplayStatus == STATUS_IDLE*/){
                                            DisplayStatus = STATUS_PAIRING;
                                            DisplayTimer = 0xff;
                                            // printf("enter pairing\n");
                                        }else if(Earphone_BT_State == 0x02){
                                            DisplayStatus = STATUS_EARPHONE_PAIR_OK;
                                            DisplayTimer = DISPLAY_3_SEC;
                                        }
                                    }
                                    // else{//是入仓灯效
                                    //     if(chx_sel==OnlyCh1){
                                    //         Earphone_batcap[EP_L] = ep_return_buff[4];
                                    //         if(event_state == EVENT_EP_L_IN)
                                    //             DisplayStatus = STATUS_EP_L_IN;
                                    //     }
                                            
                                    //     else if(chx_sel==OnlyCh2){
                                    //         Earphone_batcap[EP_R] = ep_return_buff[4];
                                    //         if(event_state == EVENT_EP_R_IN)
                                    //             DisplayStatus = STATUS_EP_R_IN;
                                    //     }
                                            
                                    //     // if(event_state == EVENT_EP_R_IN || event_state == EVENT_EP_L_IN)
                                    //     {
                                    //         DisplayTimer = DISPLAY_5_SEC;//5s
                                    //         event_state = EVENT_IDLE;
                                    //     }
                                    // }
                                    
                                }
                            }
                            break;
                        case ONEWIRE_CMD_GET_TWS_L_ADDR://0x71
                            if(chx_sel==OnlyCh1){
                                for(i=0,j=3;i<6;i++,j++)
                                    Earphone_L_Addr[i] = ep_return_buff[j];
                                Earphone_L_Addr_OK = 1;
                            }else if(chx_sel==OnlyCh2){
                                for(i=0,j=3;i<6;i++,j++)
                                    Earphone_R_Addr[i] = ep_return_buff[j];                
                                Earphone_R_Addr_OK = 1;
                            }
                            break;
                        case ONEWIRE_CMD_ENTER_TWS_L_PAIR://0xf1
                            Earphone_LRTWS_time=0;
                            LED_f = true;
                            DisplayTimer = DISPLAY_3_SEC;
                            DisplayStatus = STATUS_EP_RST;
                            // printf("<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<\n");
                            if(ep_return_buff[9] == 0x01)
                            //if(UART0_rx_buff[9] == 0xFF)	// FOR TEST
                            {
                                Earphone_LRTWS_time=EAR_TWS_WAIT_TIME;	// 耳机在盒内组队，下一个命令需要等待3秒后才能送              
                            }
                            break;
                        case ONEWIRE_CMD_OPEN://0xfc
                            if(chx_sel==OnlyCh1){
                                Earphone_batcap[EP_L] = ep_return_buff[4];
                                if(event_state == EVENT_EP_L_IN)
                                    DisplayStatus = STATUS_EP_L_IN;
                            }
                                
                            else if(chx_sel==OnlyCh2){
                                Earphone_batcap[EP_R] = ep_return_buff[4];
                                if(event_state == EVENT_EP_R_IN)
                                    DisplayStatus = STATUS_EP_R_IN;
                            }
                                
                            if(event_state == EVENT_EP_R_IN || event_state == EVENT_EP_L_IN){
                                DisplayTimer = 10;//5s
                                // event_state = EVENT_IDLE;
                                Deteciton_BT_State = true;
                            }
                                
                            break;
                        case ONEWIRE_CMD_POWEROFF:
                            if(chx_sel==OnlyCh1){
                                Earphone_pwroff_flag[EP_L] = 1;
                            }else if(chx_sel==OnlyCh2){
                                Earphone_pwroff_flag[EP_R] = 1;
                            }
                            break;
                    }
                }
                

                ret=1;              
            }
//             else
//             {
// #if 0//def ENABLE_PRINT_CMD_COMMAND  
//                 //printf("<-Cer:");
//                 //for(i=0;i<(UART0_rx_buff[2]+5);i++)
//                 //    printf("%x,",(int)UART0_rx_buff[i]);  
//                 //printf("\n");              
//                 printf("<-Cer\n", 0);
// #endif
//                 UART0_rx_succ = 0;           
//             }           
            break;
        }     
    }
    ICP_Backup_Status(chx_sel, 0, 1);
    return ret;
#else
	return 0;
#endif
}
//================================================
//
//
//
//================================================
void ICP_UART_Command_Pro(uint8_t cmd_type)
{
    uint8_t LCmdOK=1,RCmdOK=1;
    //-------------------------------------------------
    //-------------------------------------------------  
    if(cmd_type==COM_SEND_L_BT_STATE)
    {       
        ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_BT_STATE);       
    }  
    else if(cmd_type==COM_SEND_R_BT_STATE)
    {             
        ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_BT_STATE);       
    }  
    else if(cmd_type==COM_SEND_LR_BT_STATE)
    {      
        LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_BT_STATE);            
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_BT_STATE);       
    } else
    
    if(cmd_type==CMD_SEND_L_OPEN)
    {       
        ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_OPEN);       
    }  
    else if(cmd_type==CMD_SEND_R_OPEN)
    {             
        ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_OPEN);       
    }  
    else if(cmd_type==CMD_SEND_LR_OPEN)
    {      
        LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_OPEN);            
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_OPEN);       
    }  
    else if(cmd_type==CMD_SEND_L_CLOSE)
    {       
        ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_CLOSE);       
    }  
    else if(cmd_type==CMD_SEND_R_CLOSE)
    {        
        ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_CLOSE);         
    }  
    else if(cmd_type==CMD_SEND_LR_CLOSE)
    {  
        LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_CLOSE);     
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_CLOSE);     
    } 

    else if(cmd_type==CMD_GET_LR_ADDR)
    {
        //-------------------------------------------------     
        LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_GET_TWS_L_ADDR);
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_GET_TWS_R_ADDR);      
        //-------------------------------------------------
    }
    else if(cmd_type==CMD_SEND_LR_ADDR)
    {    
        ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_ENTER_TWS_L_PAIR); 
        ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_ENTER_TWS_R_PAIR);   
    }
#if defined(ENABLE_FAC_TRANSLAT)
    else if(cmd_type==CMD_SEND_L_FAC_CMD)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_FAC_CMD);	    
	}
	else if(cmd_type==CMD_SEND_R_FAC_CMD)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_FAC_CMD);
	}
#endif
#ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
	else if(cmd_type==CMD_SEND_L_GET_NTC_FLAG)
	{		
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_GET_NTC_FLAG);        	
	}
	else if(cmd_type==CMD_SEND_R_GET_NTC_FLAG)
	{		
        ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_GET_NTC_FLAG);	
	}
	//else if(cmd_type==19)
	//{		
	//	LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_GET_NTC_FLAG); 
    //  RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_GET_NTC_FLAG);	
	//}
#endif
	else if(cmd_type==CMD_SEND_L_PWROFF)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_POWEROFF);	    
	}
	else if(cmd_type==CMD_SEND_R_PWROFF)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_POWEROFF);
	}
	//else if(cmd_type==CMD_SEND_LR_PWROFF)
    //{   
	//	LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_POWEROFF);  
    //    RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_POWEROFF);  
	//}
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
    else if(cmd_type==CMD_SEND_L_CASEINFO)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_CASE_INFO);	    
	}
	else if(cmd_type==CMD_SEND_R_CASEINFO)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_CASE_INFO);
	}
	else if(cmd_type==CMD_SEND_LR_CASEINFO)
    {   
		LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_CASE_INFO);  
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_CASE_INFO);  
	} 
#endif
#if 0
	else if(cmd_type==CMD_SEND_L_SINGLEWIREUPDATE)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_SINGLEWIREUPDATE);	    
	}
	else if(cmd_type==CMD_SEND_R_SINGLEWIREUPDATE)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_SINGLEWIREUPDATE);
	}
	else if(cmd_type==CMD_SEND_LR_SINGLEWIREUPDATE)
    {   
		LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_SINGLEWIREUPDATE);  
        RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_SINGLEWIREUPDATE);  
	} 
#endif
	else if(cmd_type==CMD_SEND_L_SET_BT_PAIRING)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_SET_BT_PAIRING);	    
	}
	else if(cmd_type==CMD_SEND_R_SET_BT_PAIRING)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_SET_BT_PAIRING);
	}
	else if(cmd_type==CMD_SEND_LR_SET_BT_PAIRING)
    {   
		LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_SET_BT_PAIRING);  
       RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_SET_BT_PAIRING);  
	} 
	else if(cmd_type==CMD_SEND_L_FAC_RESET)
	{			
		ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_FAC_RESET);	    
	}
	else if(cmd_type==CMD_SEND_R_FAC_RESET)
	{
		ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_FAC_RESET);
	}
	//else if(cmd_type==CMD_SEND_LR_FAC_RESET)
    //{   
	//	LCmdOK = ICP_SendUART_Command(OnlyCh1, ONEWIRE_CMD_FAC_RESET);  
    //    RCmdOK = ICP_SendUART_Command(OnlyCh2, ONEWIRE_CMD_FAC_RESET);  
	//} 
	 
//pair_end:	
    //Earphone_L_Addr_OK = 0;
    //Earphone_R_Addr_OK = 0;
    //------------------------------------------------- 
    //--------------------------
    // 发左右耳命令时，判断哪一个耳机指令发送失败，就对哪一个耳机重发指令
    if(LCmdOK==0 && RCmdOK)   
    {
        UART0_rx_succ=0;
        // 左耳失败，更改：只发左耳指令
        cmd_type = (cmd_type/2);
    }
    else if(LCmdOK && RCmdOK==0)
    {
        UART0_rx_succ=0;
        // 右耳失败，更改：只发右耳指令
        cmd_type = (cmd_type/2)+1;
    }
    if(UART0_rx_succ==0)
    {
        icp_cmdtype=cmd_type;
    }
	//--------------------------  
    //负载检测状态需要延时50ms之后再去读取
    //--------------------------
    // delay1ms(60);
    SysTickDelay(60);
}

//================================================
//
//正常流程中发命令
//
//================================================
void ICP_UART_Command(uint8_t cmd_type)
{
    if(sy8805_st_bVOL_OCP || sy8805_st_bVOR_OCP)
    {
        // pogopin短路，不再发送命令            
        return;
    }
    ICP_UART_Command_Pro(cmd_type);
    if(UART0_rx_succ==0)
    {      
        if(cmd_type==CMD_GET_LR_ADDR||cmd_type==CMD_SEND_LR_ADDR || cmd_type==CMD_SEND_L_RECORDING)
        {
            // 送组队命令失败，不再重发
            ICP_UART_ReCommand_Rst();
        }
        else
        {
            // 命令发送失败，在主程序内每隔1秒重复一次，总共7次
            //icp_cmdtype=cmd_type;
            icp_cmdcnt=7;       // 重发7次
            icp_cmdtimer=2;    	// 重发间隔时间1秒
            // Timer_500ms_count=0;
        }
    }   
	else
	{
		Earphone_cmd_Fail = 0;
        if(cmd_type==CMD_SEND_L_PWROFF){
            Earphone_Stop_Charge(EP_L,1);
        }else if(cmd_type==CMD_SEND_R_PWROFF){
            Earphone_Stop_Charge(EP_R,1);
        }
	}
}



//================================================
//
//重发命令复位
//
//================================================
void ICP_UART_ReCommand_Rst(void)
{
    icp_cmdtype=0xff;        
    icp_cmdcnt=0;
    icp_cmdtimer=0;
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
    ////Earphone_Lcaseinfo_wait = 0;
    ////Earphone_Rcaseinfo_wait = 0;
#endif
}


//================================================
//
// 正常流程发命令失败，该函数执行重复命令
//
//================================================
void ICP_UART_ReCommand(void)
{   
	if(Earphone_cmd_Fail)
    {
        // 定时给耳机送关盖命令，检测耳机是否开始正常工作           
        Earphone_cmd_Fail_time++;
        if(Earphone_cmd_Fail_time>=CASE_CMDFAIL_TIMESUM)   // 设置间隔1分钟
        {
            Earphone_cmd_Fail_time = 0;
			ICP_UART_ReCommand_Rst();  
            ICP_UART_Command(Earphone_cmd_Fail);
        }   
		return;
    }
    if(icp_cmdcnt && icp_cmdtimer && icp_cmdtype!=0xff)
    {
        icp_cmdtimer--;
        if(sy8805_st_bVOL_OCP || sy8805_st_bVOR_OCP)
        {
            // pogopin短路，不再发送命令
            ICP_UART_ReCommand_Rst();              
            return;
        }
        //---------------------------
        // 等待重复送命令过程中，其中有耳机出盒，需要更改发送的命令或不发命令
#if 1
        if(icp_cmdtype==CMD_SEND_LR_OPEN
            || icp_cmdtype==CMD_SEND_LR_CLOSE
            //|| icp_cmdtype==CMD_SEND_LR_PWROFF
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
            || icp_cmdtype==CMD_SEND_LR_CASEINFO
#endif
            )
        {           
            if(Earphone_putin_f[EP_L]==0 && Earphone_putin_f[EP_R])
            {
                // 左耳出盒，更改：只发右耳指令
                icp_cmdtype = (icp_cmdtype/2)+1;
            }
            else if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]==0)
            {
                // 右耳出盒，更改：只发左耳指令
                icp_cmdtype = icp_cmdtype/2;
            }   
            else if(Earphone_putin_f[EP_L]==0 && Earphone_putin_f[EP_R]==0)
            {
                // 双耳出盒，更改：不发指令
                ICP_UART_ReCommand_Rst();              
                return;
            }
        }
        else 
#endif
        if(icp_cmdtype==CMD_SEND_L_OPEN
                || icp_cmdtype==CMD_SEND_L_CLOSE
                || icp_cmdtype==CMD_SEND_L_PWROFF
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
                || icp_cmdtype==CMD_SEND_L_CASEINFO
#endif
                )
        {
            if(Earphone_putin_f[EP_L]==0)
            {
                // 左耳出盒，更改：不发指令
                ICP_UART_ReCommand_Rst();               
                return;
            }
        }
        else if(icp_cmdtype==CMD_SEND_R_OPEN
                || icp_cmdtype==CMD_SEND_R_CLOSE
                || icp_cmdtype==CMD_SEND_R_PWROFF
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
                || icp_cmdtype==CMD_SEND_R_CASEINFO
#endif
                )
        {
            if(Earphone_putin_f[EP_R]==0)
            {
                // 右耳出盒，更改：不发指令               
                ICP_UART_ReCommand_Rst();                
                return;
            }
        }    	
        //---------------------------
        if(icp_cmdtimer==0)
        {                 
            ICP_UART_Command_Pro(icp_cmdtype);
            icp_cmdcnt--;  
            if(UART0_rx_succ)
            {
                // 发送成功     
#if 0//def CONFIG_ENABLE_CASEINFO_CMD                
                // 检测是否发送充电盒信息命令     
                ////if(Earphone_Lcaseinfo_wait)
                ////    Earphone_caseinfo_delay[EP_L] = DELAY_CASEINFO_COMMAND2;
                ////if(Earphone_Rcaseinfo_wait)
                ////    Earphone_caseinfo_delay[EP_R] = DELAY_CASEINFO_COMMAND2;
#endif
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
				if((icp_cmdtype==CMD_SEND_L_CLOSE || icp_cmdtype==CMD_SEND_R_CLOSE || icp_cmdtype==CMD_SEND_LR_CLOSE)
					&& Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R] && Earphone_reset_delay[EP_R])
#else
                	if((icp_cmdtype==CMD_SEND_L_CLOSE || icp_cmdtype==CMD_SEND_R_CLOSE || icp_cmdtype==CMD_SEND_LR_CLOSE)
                    && Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R])
#endif
                {
                	// 发复位命令之前发组队
                	// 复位之后送关盖命令成功后，也不发组队命令
                    // 如果双耳在盒，重发信息命令成功后，接着送组队命令
                    // 关盖命令失败重发，成功后需要补齐发硬件复位命令的等待时间
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
                    Earphone_reset_delay[EP_L] += (7-icp_cmdcnt)*20;
					Earphone_reset_delay[EP_R] += (7-icp_cmdcnt)*20;
					Earphone_reset_delay[EP_B] += (7-icp_cmdcnt)*20;
#endif
                    Earphone_charge_delay[EP_L]=DELAY_PAIR_COMMAND2;
                    Earphone_charge_delay[EP_R]=DELAY_PAIR_COMMAND2;
                }
				// else if(icp_cmdtype==CMD_SEND_L_PWROFF)
				// {
				// 	Earphone_pwroff_flag[EP_L] = 1;

				// }
				// else if(icp_cmdtype==CMD_SEND_R_PWROFF)
				// {
				// 	Earphone_pwroff_flag[EP_R] = 1;
				// }
				
                ICP_UART_ReCommand_Rst();  
                Earphone_cmd_Fail = 0;              
            }
            else if(icp_cmdcnt==0)
            {               
                // 发送全失败，则不再发送  
                // 记录发送失败的关盖命令，等待后面定时发送，检测耳机是否可以正常工作
                if((icp_cmdtype==CMD_SEND_L_CLOSE || icp_cmdtype==CMD_SEND_R_CLOSE || icp_cmdtype==CMD_SEND_LR_CLOSE))
                {
                	Earphone_cmd_Fail = icp_cmdtype;
                }
                Earphone_cmd_Fail_time=0;      
                ICP_UART_ReCommand_Rst();             
            }
            else
            {
                icp_cmdtimer = 2;
            }
        }
    }
}

//================================================
//
// 循环发命令loopcnt次
//
//================================================
void ICP_UART_LoopCommand(uint8_t cmd_type,uint8_t loopcnt)
{  
    while(loopcnt--)
    {
        ICP_UART_Command(cmd_type);
		ICP_UART_ReCommand_Rst();
        if(UART0_rx_succ)
        {
        	//printf("lp:%d\n", (int)cmd_type);
            break;
        }
    }
}


//================================================
//
//
//
//================================================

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

void Send_BES_ResetCommand(uint8_t swLR)
{
#if 1
	uint32_t BES_CommandBuffer;
	uint8_t BES_CommandLen;	  

    ICP_Backup_Status(swLR, 1, 0);
    //------------------------------------------------- 
    //BES_CommandBuffer = 0x55355;	// 最低位不是命令位，只是为了拉高输出5V
    BES_CommandBuffer = 0xd5357;
    // BES_CommandBuffer = 0x155354;//AA9AA
    // BES_CommandLen = 21;    // 送20位数据               
    BES_CommandLen = 20;    // 送20位数据      
    while(BES_CommandLen)  // 等待送命令完成
    {
        if(ATIM_5ms_f)
        {
            ATIM_5ms_f=0;
            if(BES_CommandBuffer&0x80000)
            // if(BES_CommandBuffer&0x100000)
    		{
    			// 关闭透传模式，变成升压模式
    		    sy8805_bst_comm_en &= ~(SY8805_EnCOMVOL|SY8805_EnCOMVOR);
				ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOR, sy8805_bst_comm_en);
    		}
    		else
    		{  		
    			// 透传发送模式
                sy8805_bst_comm_en |= (SY8805_EnCOMVOL|SY8805_EnCOMVOR);
				ICP_Write(SY8805_ADDR,RegAddr_SY8805_EnCOMVOR, sy8805_bst_comm_en);          
    		}		            
    		BES_CommandBuffer <<= 1;
            BES_CommandLen --;
        }
    }
#endif
    //-------------------------------------------------
    ICP_Backup_Status(swLR, 0, 0);  
    //delay1ms(50);   
    //SleepTimer = DELAY_TO_SLEEP;
}
