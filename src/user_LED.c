#include "user_LED.h"
uint8_t LED_Show_Time;


#define LED1_PIN1   0x0400
#define LED1_PIN2   0x0800
#define LED1_PIN3   0x1000

#define LED2_PIN1   0x0008
#define LED2_PIN2   0x0100
#define LED2_PIN3   0x0200

#define LED3_PIN1   0x0001
#define LED3_PIN2   0x0002
#define LED3_PIN3   0x0004
uint16_t LED_Regs0203 = 0xffff;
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
    if(LED1 == LED_O){
        ICP_Write(LED_DRIVER_ADDR,0x20,0x00);
        ICP_Write(LED_DRIVER_ADDR,0x21,0x7D);
        ICP_Write(LED_DRIVER_ADDR,0x22,0xff);
    }else
    {
        // ICP_Write(LED_DRIVER_ADDR,0x20,0x00);
        // ICP_Write(LED_DRIVER_ADDR,0x21,0x00);
        // ICP_Write(LED_DRIVER_ADDR,0x22,0x00);
        ICP_Write(LED_DRIVER_ADDR,0x20,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x21,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x22,0xEE);
    }
    if(LED2 == LED_O){
        // ICP_Write(LED_DRIVER_ADDR,0x23,0x00);
        // ICP_Write(LED_DRIVER_ADDR,0x24,0x7D);
        // ICP_Write(LED_DRIVER_ADDR,0x25,0xff);
        ICP_Write(LED_DRIVER_ADDR,0x23,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x24,0x00);
        ICP_Write(LED_DRIVER_ADDR,0x25,0xFE);
    }else
    {
        ICP_Write(LED_DRIVER_ADDR,0x23,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x24,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x25,0xEE);
    }
    if(LED3 == LED_O){
        ICP_Write(LED_DRIVER_ADDR,0x26,0x00);
        ICP_Write(LED_DRIVER_ADDR,0x27,0x7D);
        ICP_Write(LED_DRIVER_ADDR,0x28,0xFF);
    }else
    {
        // ICP_Write(LED_DRIVER_ADDR,0x26,0x00);
        // ICP_Write(LED_DRIVER_ADDR,0x27,0x00);
        // ICP_Write(LED_DRIVER_ADDR,0x28,0x00);
        ICP_Write(LED_DRIVER_ADDR,0x26,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x27,0xEE);
        ICP_Write(LED_DRIVER_ADDR,0x28,0xEE);
    }
    ICP_Write(LED_DRIVER_ADDR,0x29,0xEE);
    // ICP_Write(LED_DRIVER_ADDR,0x29,0x00);
}
void Battery_Level_to_Display(uint8_t Battery_Percent)
{
    if(Battery_Percent > 60){
        Set_LEDs(LED_G,LED_G,LED_G);
    }else{
        Set_LEDs(LED_O,LED_O,LED_O);
    }
}
void Task_Display_Det(void)
{
    // if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
    //     if(Earphone_putin_f[EP_L] < Earphone_putin_f[EP_R]){
    //         Battery_Level_to_Display(Earphone_batcap[EP_L]);
    //     }else{
    //         Battery_Level_to_Display(Earphone_batcap[EP_R]);
    //     }
    // }else if(Earphone_putin_f[EP_L]){
    //     Battery_Level_to_Display(Earphone_batcap[EP_L]);
    // }else if(Earphone_putin_f[EP_R]){
    //     Battery_Level_to_Display(Earphone_batcap[EP_R]);
    // }else
    {//²ÖµçÁ¿
        Battery_Level_to_Display(BatteryPrecent);
    }
}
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
#if 0
            case STATUS_OPEN_CASE:
            case STATUS_CLOSE_CASE:
                Set_LEDs(LED_W,LED_W,LED_W);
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
#else
            case STATUS_OPEN_CASE:
            case STATUS_CLOSE_CASE:
            case STATUS_EP_L_IN:
            case STATUS_EP_L_OUT:
            case STATUS_EP_R_IN:
            case STATUS_EP_R_OUT:
            case STATUS_USB_PLUGIN:
                Task_Display_Det();
                break;
            case STATUS_KEY_TEST:
                Set_LEDs(LED_W,LED_W,LED_W);
                break;

#endif            
            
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
                DisplayTimer = 0;
                LED_Regs0203 = 0xffff;
                break;                
            default:
                break;
        }
    }
        if(DisplayTimer && (DisplayTimer != 0xff)){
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


