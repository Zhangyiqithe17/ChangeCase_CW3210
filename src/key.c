
#include "key.h"

unsigned int KeyCounter = 0;
uint8_t KeyValue = 0;
uint8_t eKey_Click_Count = 0;
uint8_t eKey_Release_Count = 0;
uint8_t eKey_Last_Value = 0;

uint8_t key_id = 0;


void Key_Scan(void)
{
    if (KEY_S1_PRESS() /*|| KEY_S2_PRESS()*/)		 //key pressed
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

        // key_id = 1;
        // if(KEY_S2_PRESS())
        //     key_id = 2;
    }
    else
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
* Description    : É¨ÃèÈÎÎñ
* EntryParameter : None
* ReturnValue    : None
**************************************************************************************/
void Task_Key_Process(void)
{
    // uint8_t UART1_send_Data = 0x51;
    uint8_t UART1_send_Data[] = {0x48,0x65,0x6C,0x6C,0x6F,0x51};
#if 1
    Key_Scan();
    if((KeyValue!=NO_KEY)&&(KeyValue!=MUTIL_KEY_VALUE))
    {
        printf("key=%d ",key_id);      

        if(KeyValue==SHORT_KEY)
        {
            printf("Single click\n");
#if 0
            ICP_Write(SY8805_ADDR,0x01,0x57);
            // IIC_Comm_cnt = 1;
#else
            // ICP_Write(SY8805_ADDR,0x01,0x57);
            
#endif
            
        }
        else if(KeyValue==DOUBLECLICK_KEY)
        {                   
			printf("Double click\n");
#if 0
            IIC_Send_p = &u8Senddata[0];	
            IIC_Send_length = 16;
            IIC_Comm_cnt = 1;       
#else
            // ICP_Read(SY8805_ADDR,0x13);
            // IIC_Comm_cnt = 1; 
#endif
        }
		else if(KeyValue==THREECLICK_KEY)
        {       
            COMM_TX1_UART_AFTX;//
            SysTickDelay(1000);
            // UART_SendData_8bit(CW_UART2,UART1_send_Data);//
            // UART_SendString(CW_UART2, "Hello");
            UART_SendString(CW_UART2, &UART1_send_Data[0]);
		    while(UART_GetFlagStatus(CW_UART2, UART_FLAG_TXE) == RESET);
            // PA03_AFx_GPIO();
            COMM_TX1_DISABLE;
            SysTickDelay(1000);
			printf(" Trible click\n");		
        }
        else if(KeyValue==FOURCLICK_KEY)
        {        
            ICP_UART_Command(CMD_SEND_L_OPEN);
            // Send_SY5501_Private_Command(OnlyCh1, 0x24);
			printf("Quadra click\n");		
        }
		else if(KeyValue==FIVECLICK_KEY)
        {
            printf("Penta click\n");
		}
        if(KeyValue==LONG_KEY)
        {               
            printf("long key\n");
        }
        // else if(KeyValue==ULTRA_LONG_KEY)
        // {              
            
        // }
		else if(KeyValue==ULTRA_LONG_LONG_KEY)//30s ¸´Î»
        {              
            

        }
		
        KeyValue = NO_KEY;
        key_id = 0;
    }
#endif

}


