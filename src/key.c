
#include "key.h"

unsigned int KeyCounter = 0;
uint8_t KeyValue = 0;
uint8_t eKey_Click_Count = 0;
uint8_t eKey_Release_Count = 0;
uint8_t eKey_Last_Value = 0;

void Key_Scan(void)
{
    if (KEY_S1_PRESS())		 //key pressed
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
#if 1
    Key_Scan();
    if((KeyValue!=NO_KEY)&&(KeyValue!=MUTIL_KEY_VALUE))
    {
        // printf("key=%d\n",(int)KeyValue);      

        if(KeyValue==SHORT_KEY)
        {
            printf("Single click\n");
        }
        else if(KeyValue==DOUBLECLICK_KEY)
        {          
			printf("Double click\n");	
        }
		else if(KeyValue==THREECLICK_KEY)
        {        
			printf("Trible click\n");		
        }
        else if(KeyValue==FOURCLICK_KEY)
        {        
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
    }
#endif
}
