#include "user_LED.h"
uint8_t LED_Show_Time;
#define LED_R   0
#define LED_B   3
#define LED_G   5
#define LED_W   1
#define LED_N   7

#define LED1_PIN1   0x0400
#define LED1_PIN2   0x0800
#define LED1_PIN3   0x1000

#define LED2_PIN1   0x0008
#define LED2_PIN2   0x0100
#define LED2_PIN3   0x0200

#define LED3_PIN1   0x0001
#define LED3_PIN2   0x0002
#define LED3_PIN3   0x0004
static uint16_t LED_Regs0203 = 0xffff;
uint16_t LED_Regs0203_Prev = 0xffff;
void Set_LED1(uint8_t Color)
{
    uint16_t temp = LED_Regs0203;
    if(Color & 0x01){
        temp |= LED1_PIN1;
    }else{
        temp &=~ LED1_PIN1;
    }

    if(Color & 0x02){
        temp |= LED1_PIN2;
    }else{
        temp &=~ LED1_PIN2;
    }

    if(Color & 0x04){
        temp |= LED1_PIN3;
    }else{
        temp &=~ LED1_PIN3;
    }

    LED_Regs0203 = temp;
}

void Set_LED2(uint8_t Color)
{
    uint16_t temp = LED_Regs0203;
    if(Color & 0x01){
        temp |= LED2_PIN1;
    }else{
        temp &=~ LED2_PIN1;
    }

    if(Color & 0x02){
        temp |= LED2_PIN2;
    }else{
        temp &=~ LED2_PIN2;
    }

    if(Color & 0x04){
        temp |= LED2_PIN3;
    }else{
        temp &=~ LED2_PIN3;
    }

    LED_Regs0203 = temp;
}

void Set_LED3(uint8_t Color)
{
    uint16_t temp = LED_Regs0203;
    if(Color & 0x01){
        temp |= LED3_PIN1;
    }else{
        temp &=~ LED3_PIN1;
    }

    if(Color & 0x02){
        temp |= LED3_PIN2;
    }else{
        temp &=~ LED3_PIN2;
    }

    if(Color & 0x04){
        temp |= LED3_PIN3;
    }else{
        temp &=~ LED3_PIN3;
    }

    LED_Regs0203 = temp;
}

void Set_LEDs(uint8_t LED1,uint8_t LED2,uint8_t LED3)
{
    Set_LED1(LED1);
    Set_LED2(LED2);
    Set_LED3(LED3);
}
#if 0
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
#else
void Task_Display_Led(void)	
{
    static uint8_t prev_led_st;
    static uint8_t LED_time = 0;
    if(LED_f){//tws
        LED_time++;
        DisplayTimer = 0;
        if(LED_time == 1){//red
            Set_LEDs(LED_R,LED_R,LED_R);
        }else if(LED_time == 2){//blue
            Set_LEDs(LED_B,LED_B,LED_B);
        }else if(LED_time == 3){//green
            Set_LEDs(LED_G,LED_G,LED_G);
        }else if(LED_time == 4){//white
            Set_LEDs(LED_W,LED_W,LED_W);
        }else if(LED_time == 5){//no
            LED_time = 0;
            LED_f = false;
            LED_Regs0203 = 0xffff;
        }
    }else{
        if(prev_led_st != DisplayStatus){
        prev_led_st = DisplayStatus;
        switch(DisplayStatus){
            case STATUS_OPEN_CASE:
            case STATUS_CLOSE_CASE:
                Set_LEDs(LED_N,LED_N,LED_W);
                break;
            case STATUS_EP_L_IN:
                Set_LEDs(LED_N,LED_G,LED_N);
                break;
            case STATUS_EP_L_OUT:
                Set_LEDs(LED_N,LED_R,LED_N);
                break;
            case STATUS_EP_R_IN:
                Set_LEDs(LED_G,LED_N,LED_N);
                break;
            case STATUS_EP_R_OUT:
                Set_LEDs(LED_R,LED_N,LED_N);
                break;
            
            case STATUS_USB_PLUGIN:
            case STATUS_BT_ON:
                Set_LEDs(LED_N,LED_B,LED_N);
                break;
            case STATUS_2s_KEY:
                Set_LEDs(LED_W,LED_W,LED_W);
                break;
            case STATUS_EP_RST:
                Set_LEDs(LED_N,LED_B,LED_B);
                break;
            case STATUS_IDLE:
                LED_Regs0203 = 0xffff;
                break;                
            default:
                break;
        }
    }
        if(DisplayTimer){
            DisplayTimer--;
            if(DisplayTimer == 0){
                DisplayStatus = STATUS_IDLE;
            }
        }
    }     
    if(LED_Regs0203_Prev!=LED_Regs0203){
        LED_Regs0203_Prev = LED_Regs0203;
        ICP_Write(LED_DRIVER_ADDR,0x03,LED_Regs0203);//no
        ICP_Write(LED_DRIVER_ADDR,0x02,(LED_Regs0203>>8));  
    }
           
}
#endif

