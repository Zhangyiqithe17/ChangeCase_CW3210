
#include "key.h"

unsigned int KeyCounter = 0;
uint8_t KeyValue = 0;
uint8_t eKey_Click_Count = 0;
uint8_t eKey_Release_Count = 0;
uint8_t eKey_Last_Value = 0;

uint8_t key_id = 0;
// uint8_t SC8815_Key_sta;

void Key_Scan(void)
{
    if (PAIR_KEY_PRESS() || RECOR_KEY_PRESS())		 //key pressed
    {
        eKey_Release_Count=KEY_CLICK_INTERVAL;
        if(KeyCounter<=KEY_ULTRA_LONG_LONG_PRESS)
            KeyCounter++;
        if(KeyCounter==KEY_DEBOUNCE)
        {
            eKey_Click_Count++;
            KeyValue = MUTIL_KEY_VALUE;
        }
        else if(KeyCounter==KEY_CLICK_INTERVAL)
            eKey_Click_Count=0;
        else if(KeyCounter==KEY_LONG_PRESS)
            KeyValue = LONG_KEY;
        else if(KeyCounter==KEY_ULTRA_LONG_PRESS)
            KeyValue = ULTRA_LONG_KEY;
		else if(KeyCounter==KEY_ULTRA_LONG_LONG_PRESS)
            KeyValue = ULTRA_LONG_LONG_KEY;
        eKey_Last_Value=KeyValue;

        key_id = 2;
        if(RECOR_KEY_PRESS())
            key_id = 1;
    }
    else if(PAIR_KEY_RELEASE() && RECOR_KEY_RELEASE())
    {
        KeyCounter = 0;
        if(eKey_Release_Count)
        {
            eKey_Release_Count--;
            if(eKey_Release_Count==0)
            {
                switch(eKey_Last_Value)
                {
	                case MUTIL_KEY_VALUE:
	                    if(eKey_Click_Count==1)
	                        KeyValue=SHORT_KEY;
	                    else
	                        KeyValue=DOUBLECLICK_KEY+eKey_Click_Count-2;
	                    break;
	                case LONG_KEY:
	                    KeyValue=LONG_RELEASEKEY;
	                    break;
	                case ULTRA_LONG_KEY:
	                    KeyValue=ULTRALONG_RELEASEKEY;
	                    break;
					case ULTRA_LONG_LONG_KEY:
						KeyValue=ULTRALONGLONG_RELEASEKEY;
						break;
	                default:
	                    break;
                }
                eKey_Click_Count=0;
                eKey_Last_Value=NO_KEY;
            }
        }
    }
}

/**************************************************************************************
* FunctionName   : Task_Key_Process()
* Description    : 扫描任务
* EntryParameter : None
* ReturnValue    : None
**************************************************************************************/
uint8_t BES2710_COMM_f;
uint8_t BES2710_COMM_KeyState;
// uint8_t BES2710_SendBuff[6];
char BES2710_SendBuff[10];
void Task_Key_Process(void)
{
    uint16_t crc;
#if 1
    Key_Scan();
    if((KeyValue!=NO_KEY)&&(KeyValue!=MUTIL_KEY_VALUE))
    {
        printf("key=%d ",key_id);      

        if(KeyValue==SHORT_KEY)
        {
            printf("Single click\n");
            if(key_id == 2){//暂时用作查询蓝牙状态及电量
                if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
                    ICP_UART_Command(COM_SEND_LR_BT_STATE);
                }else if(Earphone_putin_f[EP_L]){
                    ICP_UART_Command(COM_SEND_L_BT_STATE);
                }else if(Earphone_putin_f[EP_R]){
                    ICP_UART_Command(COM_SEND_R_BT_STATE);
                }
                // DisplayStatus = STATUS_BT_TRANSLATING;
                // DisplayTimer = 0xff;
            }
                   
        }
        else if(KeyValue==DOUBLECLICK_KEY)
        {                   
			printf("Double click\n");
            if(key_id == 2){
                if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
                    ICP_UART_Command(CMD_SEND_LR_SET_BT_PAIRING);
                }else if(Earphone_putin_f[EP_L]){
                    ICP_UART_Command(CMD_SEND_L_SET_BT_PAIRING);
                }else if(Earphone_putin_f[EP_R]){
                    ICP_UART_Command(CMD_SEND_R_SET_BT_PAIRING);
                }
            }
                
            else{
                // DisplayStatus = STATUS_KEY_TEST;
                // DisplayStatus = STATUS_BT_TRANSLATING;
                // DisplayTimer = 0xff;
            }
            
        }
		else if(KeyValue==THREECLICK_KEY)
        {       
			printf(" Trible click\n");	
            DisplayStatus = STATUS_IDLE;	
#if 1
            if(key_id == 2){//pair按键三击，让2710关机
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
            }
#endif
        }
        else if(KeyValue==FOURCLICK_KEY)
        {        
			printf("Quadra click\n");	
            DisplayStatus = STATUS_PAIRING;	
            DisplayTimer = 0xff;
        }
		else if(KeyValue==FIVECLICK_KEY)//耳机硬件复位
        {
            printf("Penta click\n");
            if(key_id == 2){
                DisplayTimer = 4;
                DisplayStatus = STATUS_EP_RST;         
                if(sy8805_st_bVOL_Loadon)
                {
                    Send_BES_ResetCommand(OnlyCh1); 
                }
                if(sy8805_st_bVOR_Loadon)
                {
                    Send_BES_ResetCommand(OnlyCh2); 
                }
            }
            
		}
        if(KeyValue==LONG_KEY){
            printf("2s key\n");
            DisplayTimer = 2;
            DisplayStatus = STATUS_2s_KEY;
            if(key_id == 2)//耳机进配对
                ICP_UART_Command(CMD_SEND_LR_SET_BT_PAIRING);
        }
        if(KeyValue==ULTRA_LONG_KEY)
        {               
            printf("5s key\n");
            if(BES2710_Reset_f == false){//唤醒2710
                BES2710_Reset_f = true;
                BES2710_LOW_Time = 10;
                // PA01_SETLOW();
                BT_OFF_SET_LOW;
                // BT_RST_PIN_SET_SIGH;
                DisplayTimer = 4;
                DisplayStatus = STATUS_BT_ON;
                uart_fa_f = 0;
            }
            
        }
		else if(KeyValue==ULTRA_LONG_LONG_KEY)//10s tws组队
        {     
            // 给左右耳送配对命令
            if(key_id == 2){
                Earphone_L_Addr_OK=0;
                Earphone_R_Addr_OK=0;
                DisplayStatus = STATUS_FACTORY_RESET;
                DisplayTimer = 4;
                Deteciton_BT_State = false;
                ICP_UART_Command(CMD_GET_LR_ADDR);  
                if(Earphone_L_Addr_OK && Earphone_R_Addr_OK)
                { 
                    Earphone_L_Addr_OK = 0;
                    Earphone_R_Addr_OK = 0;
                    SysTickDelay(60);
                    ICP_UART_Command(CMD_SEND_LR_ADDR); 
                }
                Deteciton_BT_State = true;
            }
            

        }
        // if(BES2710_COMM_f == false)
        // if(key_id == 1)
        {
            BES2710_COMM_f = true;
            BES2710_COMM_KeyState = KeyValue;
            BES2710_SendBuff[0] = 0x37;
            if(key_id == 1)
                BES2710_SendBuff[1] = ONEWIRE_CMD_RECORD_KEYEVENT;
            else if(key_id == 2)
                BES2710_SendBuff[1] = ONEWIRE_CMD_RAIR_KEYEVENT;
            BES2710_SendBuff[2] = 0x01;
            BES2710_SendBuff[3] = BES2710_COMM_KeyState;
            crc = cmd_checksum(BES2710_SendBuff,4);
            BES2710_SendBuff[4] = crc;
            BES2710_SendBuff[5] = crc>>8;
            BES2710_Write_Byte(&BES2710_SendBuff[0],6);
        }
		
        KeyValue = NO_KEY;
        key_id = 0;
    }
#endif

}


