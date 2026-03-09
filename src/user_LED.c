#include "user_LED.h"
uint8_t LED_Show_Time;


// #define LED1_PIN1   0x0400
// #define LED1_PIN2   0x0800
// #define LED1_PIN3   0x1000

// #define LED2_PIN1   0x0008
// #define LED2_PIN2   0x0100
// #define LED2_PIN3   0x0200

// #define LED3_PIN1   0x0001
// #define LED3_PIN2   0x0002
// #define LED3_PIN3   0x0004

#define LED_NO              0
#define LED_MAX             25
#define LED_ORANGE_GREEN    2

#define Breath_step                 50
#define Breath_fadein_time          1200
#define Breath_fadeout_time         1500
#define Breath_fadein_delay_time    150
// #define Breath_fadeout_delay_time   200
#define Breath_fadeout_delay_time   150

#define Breath_MAX_LIGHT            Breath_fadein_time/Breath_step//120/150/120-15/150-15 的公积数:7、9、8、10的公倍数

const uint8_t colors_table[][3] = {
    {LED_NO,LED_NO,LED_NO},
    {LED_MAX,LED_NO,LED_NO},//LED_RED
    {LED_NO,LED_MAX,LED_NO},//LED_GREEN
    {LED_NO,LED_NO,LED_MAX},//LED_BLUE
    {LED_MAX,LED_ORANGE_GREEN,LED_NO},//LED_ORANGE
    {LED_MAX/3,LED_MAX/3,LED_MAX/3},//LED_WHITE
};

uint8_t LED_Color = 0;
uint8_t LED_Color_Prev = 0;
uint8_t LED_Reg20_Red;
uint8_t LED_Reg21_Green;
uint8_t LED_Reg22_Blue;
uint8_t LED_Reg23_Red;
uint8_t LED_Reg24_Green;
uint8_t LED_Reg25_Blue;
uint8_t LED_Reg26_Red;
uint8_t LED_Reg27_Green;
uint8_t LED_Reg28_Blue;
uint8_t event_state;
uint8_t Deteciton_BT_State;
uint8_t Breath_time;
uint8_t Middle_lightValue;
uint8_t Other_lightValue;
void Set_LEDs(uint8_t Color)
{
    LED_Color = Color;
    LED_Reg20_Red = LED_Reg23_Red = LED_Reg26_Red = colors_table[LED_Color][RED];
    LED_Reg21_Green = LED_Reg24_Green = LED_Reg27_Green = colors_table[LED_Color][GREEN];
    LED_Reg22_Blue = LED_Reg25_Blue = LED_Reg28_Blue = colors_table[LED_Color][BLUE];
}
void Battery_Level_to_Display(uint8_t Battery_Percent)
{
    if(Battery_Percent >= 60){
        Set_LEDs(LED_GREEN);
    }else{
        Set_LEDs(LED_ORANGE);
    }
}
void Task_Display_Det(void)
{
    if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
        if(Earphone_putin_f[EP_L] < Earphone_putin_f[EP_R]){
            Battery_Level_to_Display(Earphone_batcap[EP_L]);
        }else{
            Battery_Level_to_Display(Earphone_batcap[EP_R]);
        }
    }else if(Earphone_putin_f[EP_L]){
        Battery_Level_to_Display(Earphone_batcap[EP_L]);
    }else if(Earphone_putin_f[EP_R]){
        Battery_Level_to_Display(Earphone_batcap[EP_R]);
    }else
    {//仓电量
        Battery_Level_to_Display(BatteryPrecent);
    }
}

void Task_Reflash_LED(void)
{
    if(LED_Color_Prev!=LED_Color){
        LED_Color_Prev = LED_Color;
        ICP_Write(LED_DRIVER_ADDR,0x20,LED_Reg20_Red);
        ICP_Write(LED_DRIVER_ADDR,0x21,LED_Reg21_Green);
        ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

        ICP_Write(LED_DRIVER_ADDR,0x23,LED_Reg23_Red);
        ICP_Write(LED_DRIVER_ADDR,0x24,LED_Reg24_Green);
        ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

        ICP_Write(LED_DRIVER_ADDR,0x26,LED_Reg26_Red);
        ICP_Write(LED_DRIVER_ADDR,0x27,LED_Reg27_Green);
        ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue);
    }
}

void Set_Blue_LED(uint8_t LED_id,uint8_t light_value)
{
    //LED_id 0:1:2
    if(light_value < 0)
        light_value = 0;
    else if(light_value > Breath_MAX_LIGHT)
        light_value = Breath_MAX_LIGHT;
    ICP_Write(LED_DRIVER_ADDR,0x22+LED_id*3,light_value);
}

void Task_Breath_LED(void)//50ms
{
    static uint8_t flash_time;
    if(DisplayStatus == STATUS_PAIRING || DisplayStatus == STATUS_BT_PAIRING){
        flash_time++;
        if(flash_time == 6){
            flash_time = 0;
            if(LED_Color == LED_BLACK){
                Set_LEDs(LED_WHITE);
            }else{
                Set_LEDs(LED_BLACK);
            }
        }
        
        Task_Reflash_LED();
        return;
    }
    //翻译中，蓝色呼吸
    else if(DisplayStatus != STATUS_BT_TRANSLATING){
        flash_time = 0;
        Breath_time = 0;
        Middle_lightValue = 0;
        Other_lightValue = 0;
        return;
    }
    flash_time = 0;
    //0~150：中间先亮
    //150~1200：中间和两边渐亮，最后中间先亮至最高
    //1200~1350：两边渐亮最高
    //1350~1200+300：中间和两边保持最大亮度
    //1500~1500+150：两边先渐灭
    //1650~2700：两边灭完
    //2700~2850：中间灭完
    //2850~3000：都保持灭状态
    if(Breath_time<=(Breath_fadein_delay_time/Breath_step)){//0~150：中间先亮
        // Set_Blue_LED(1,time);
        Set_Blue_LED(1,Middle_lightValue++);
    }else if(Breath_time<=(Breath_fadein_time/Breath_step)){//150~1200：中间和两边渐亮，最后中间先亮至最高
        // Set_Blue_LED(1,Breath_time);
        // Set_Blue_LED(0,Breath_time-(Breath_fadein_delay_time/Breath_step));
        // Set_Blue_LED(2,Breath_time-(Breath_fadein_delay_time/Breath_step));
        Set_Blue_LED(1,Middle_lightValue++);
        Set_Blue_LED(0,Other_lightValue++);
        Set_Blue_LED(2,Other_lightValue++);
    }else if(Breath_time<=((Breath_fadein_time + Breath_fadein_delay_time)/Breath_step)){//1200~1350：两边渐亮最高
        // Set_Blue_LED(0,Breath_time-(Breath_fadein_delay_time/Breath_step));
        // Set_Blue_LED(2,Breath_time-(Breath_fadein_delay_time/Breath_step));
        Set_Blue_LED(0,Other_lightValue++);
        Set_Blue_LED(2,Other_lightValue++);
    }else if(Breath_time<=Breath_fadeout_time/Breath_step){//1350~1200+300：中间和两边保持最大亮度

    }else if(Breath_time<=((Breath_fadeout_time + Breath_fadeout_delay_time)/Breath_step)){//1500~1500+150：两边先渐灭
        // Set_Blue_LED(0,Breath_MAX_LIGHT - (Breath_time-(Breath_fadeout_time/Breath_step)));
        // Set_Blue_LED(2,Breath_MAX_LIGHT - (Breath_time-(Breath_fadeout_time/Breath_step)));
        Set_Blue_LED(0,Other_lightValue--);
        Set_Blue_LED(2,Other_lightValue--);
    }else if(Breath_time<=((Breath_fadeout_time +  Breath_fadein_time)/Breath_step)){//1650~2700：两边灭完
        Set_Blue_LED(1,Middle_lightValue--);
        Set_Blue_LED(0,Other_lightValue--);
        Set_Blue_LED(2,Other_lightValue--);
    }else if(Breath_time<=((Breath_fadeout_time +  Breath_fadein_time + Breath_fadeout_delay_time)/Breath_step)){//2700~2850：中间灭完
        Set_Blue_LED(1,Middle_lightValue--);
    }else if(Breath_time<=(Breath_fadeout_time*2)/Breath_step){
        Set_Blue_LED(1,0);
        Set_Blue_LED(0,0);
        Set_Blue_LED(2,0);
    }else{
        Breath_time = 0;
    }

    Breath_time++;
}
void Task_Display_Led(void)	
{
    static uint8_t prev_led_st;
    static uint8_t LED_time = 0;
   
    // if(DisplayStatus == STATUS_PAIRING || DisplayStatus == STATUS_BT_PAIRING){
    //     if(LED_Color == LED_BLACK){
    //         Set_LEDs(LED_WHITE);
    //     }else{
    //         Set_LEDs(LED_BLACK);
    //     }           
    // }else
    {
        if(prev_led_st != DisplayStatus){
        prev_led_st = DisplayStatus;
        switch(DisplayStatus){

            case STATUS_OPEN_CASE:
            case STATUS_CLOSE_CASE:
            case STATUS_EP_L_IN:
            case STATUS_EP_L_OUT:
            case STATUS_EP_R_IN:
            case STATUS_EP_R_OUT:
            case STATUS_USB_PLUGIN:
            case STATUS_EARPHONE_PAIR_OK:
                Task_Display_Det();
                break;
            case STATUS_KEY_TEST:
            case STATUS_FACTORY_RESET:
                Set_LEDs(LED_WHITE);
                break;
           
            
            case STATUS_BT_ON:
                Set_LEDs(LED_RED);
                break;
            case STATUS_2s_KEY:
                Set_LEDs(LED_GREEN);
                break;
            case STATUS_EP_RST:
                Set_LEDs(LED_BLUE);
                break;

            case STATUS_BT_RECODING://录音中，红色常亮
                Set_LEDs(LED_RED);
                break;            

            case STATUS_IDLE:
                DisplayTimer = 0;
                event_state = EVENT_IDLE;
                Set_LEDs(LED_BLACK);
                break;                
            default:
                LED_Color = LED_Color_Prev = LED_BLACK;
                if(DisplayStatus == STATUS_BT_TRANSLATING){
                    ICP_Write(LED_DRIVER_ADDR,0x20,0);
                    ICP_Write(LED_DRIVER_ADDR,0x21,0);
                    // ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

                    ICP_Write(LED_DRIVER_ADDR,0x23,0);
                    ICP_Write(LED_DRIVER_ADDR,0x24,0);
                    // ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

                    ICP_Write(LED_DRIVER_ADDR,0x26,0);
                    ICP_Write(LED_DRIVER_ADDR,0x27,0);
                    // ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue); 
                    
                    return;
                }else   
                    return;
                    
                break;
        }
    }
        if(DisplayTimer && (DisplayTimer != 0xff)){
            DisplayTimer--;
            if(DisplayTimer == 0){
                DisplayStatus = STATUS_IDLE;
                Set_LEDs(LED_BLACK);
            }
        }
    }     
    Task_Reflash_LED();
    // if(LED_Color_Prev!=LED_Color){
    //     LED_Color_Prev = LED_Color;
    //     ICP_Write(LED_DRIVER_ADDR,0x20,LED_Reg20_Red);
    //     ICP_Write(LED_DRIVER_ADDR,0x21,LED_Reg21_Green);
    //     ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

    //     ICP_Write(LED_DRIVER_ADDR,0x23,LED_Reg23_Red);
    //     ICP_Write(LED_DRIVER_ADDR,0x24,LED_Reg24_Green);
    //     ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

    //     ICP_Write(LED_DRIVER_ADDR,0x26,LED_Reg26_Red);
    //     ICP_Write(LED_DRIVER_ADDR,0x27,LED_Reg27_Green);
    //     ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue);
    // }
           
}


// void Set_LED1(uint8_t Color)
// {
//     uint16_t temp = LED_Color;
//     if(Color & 0x01){
//         temp |= LED1_PIN1;
//     }else{
//         temp &=~ LED1_PIN1;
//     }

//     if(Color & 0x02){
//         temp |= LED1_PIN2;
//     }else{
//         temp &=~ LED1_PIN2;
//     }

//     if(Color & 0x04){
//         temp |= LED1_PIN3;
//     }else{
//         temp &=~ LED1_PIN3;
//     }

//     LED_Color = temp;
// }

// void Set_LED2(uint8_t Color)
// {
//     uint16_t temp = LED_Color;
//     if(Color & 0x01){
//         temp |= LED2_PIN1;
//     }else{
//         temp &=~ LED2_PIN1;
//     }

//     if(Color & 0x02){
//         temp |= LED2_PIN2;
//     }else{
//         temp &=~ LED2_PIN2;
//     }

//     if(Color & 0x04){
//         temp |= LED2_PIN3;
//     }else{
//         temp &=~ LED2_PIN3;
//     }

//     LED_Color = temp;
// }

// void Set_LED3(uint8_t Color)
// {
//     uint16_t temp = LED_Color;
//     if(Color & 0x01){
//         temp |= LED3_PIN1;
//     }else{
//         temp &=~ LED3_PIN1;
//     }

//     if(Color & 0x02){
//         temp |= LED3_PIN2;
//     }else{
//         temp &=~ LED3_PIN2;
//     }

//     if(Color & 0x04){
//         temp |= LED3_PIN3;
//     }else{
//         temp &=~ LED3_PIN3;
//     }

//     LED_Color = temp;
// }