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


const uint8_t colors_table[][3] = {
    {LED_NO,LED_NO,LED_NO},
    {LED_MAX,LED_NO,LED_NO},//LED_RED
    {LED_NO,LED_MAX,LED_NO},//LED_GREEN
    {LED_NO,LED_NO,LED_MAX},//LED_BLUE
    {LED_MAX,LED_ORANGE_GREEN,LED_NO},//LED_ORANGE
    {LED_MAX/3,LED_MAX/3,LED_MAX/3},//LED_WHITE
};
const uint8_t Display_Priority_Index[][2] = {
    {STATUS_EP_RST,0},
    {STATUS_BT_RECODING,1},//仓录音
    {STATUS_BT_TRANSLATING,1},//仓翻译
    {STATUS_EARPHONE_PAIR_OK,2},//耳机配对成功
    {STATUS_PAIRING,3},//仓或耳机配对
    {STATUS_EP_L_IN,4},//出入仓
    {STATUS_EP_R_IN,4},
    {STATUS_EP_L_OUT,4},
    {STATUS_EP_R_OUT,4},
    {STATUS_OPEN_CASE,5},//开关盖
    {STATUS_CLOSE_CASE,5},
    {STATUS_USB_PLUGIN,6},//充电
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

uint8_t Get_Priority(uint8_t Display_status)
{
    uint8_t i;
    uint8_t rows;
    uint8_t Priority = 7;
    rows = sizeof(Display_Priority_Index)/sizeof(Display_Priority_Index[0]);

    for(i=0;i<rows;i++){
        if(Display_Priority_Index[i][0] == Display_status){
            Priority = Display_Priority_Index[i][1];
            break;
        }
        
    }
    return Priority;
}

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
        // printf("reflash LED color ");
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
uint8_t flash_time;
void Task_Breath_LED(void)//50ms
{
    if(DisplayStatus == STATUS_PAIRING){
#if 1
        if(flash_time%FLASH_600ms == 0){
            Set_LEDs(LED_BLACK);
            Task_Reflash_LED();      
        }else if(flash_time%FLASH_300ms == 0){
            Set_LEDs(LED_WHITE);
            Task_Reflash_LED();
        }
        switch(flash_time){
            case 0:
            case (FLASH_1200ms):
            case (FLASH_2400ms):
                if(Hall_Status==OPEN_STATUS && Deteciton_BT_State){
                    ///每秒发一次
                    if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R]){
                        // ICP_UART_Command(COM_SEND_LR_BT_STATE);
                        ICP_UART_LoopCommand(COM_SEND_LR_BT_STATE,1);
                    }else if(Earphone_putin_f[EP_L]){
                        // ICP_UART_Command(COM_SEND_L_BT_STATE);
                        ICP_UART_LoopCommand(COM_SEND_L_BT_STATE,1);
                    }else if(Earphone_putin_f[EP_R]){
                        // ICP_UART_Command(COM_SEND_R_BT_STATE);
                        ICP_UART_LoopCommand(COM_SEND_R_BT_STATE,1);
                    }
                }
                break;
            default:
                break;
        }
#else
        if(Pair_flag){
            Set_LEDs(LED_BLACK);
        }else{
            Set_LEDs(LED_WHITE);
        }
        Task_Reflash_LED();    
#endif        
        
        return;
    }
    
    else if(DisplayStatus != STATUS_BT_TRANSLATING){//STATUS_BT_RECODING
        flash_time = 0;
        Breath_time = 0;
        Middle_lightValue = 0;
        Other_lightValue = 0;
        Task_Reflash_LED();
        return;
    }
    //翻译中，蓝色呼吸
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
    static uint8_t prev_led_time;
    static uint8_t LED_time = 0;
   
    
    if(prev_led_st != DisplayStatus){
        if(Get_Priority(prev_led_st) < Get_Priority(DisplayStatus)){//上一个灯效的优先级高
            if(DisplayStatus != STATUS_IDLE){//维持原先灯效
                DisplayStatus = prev_led_st;
                DisplayTimer = prev_led_time;
                // printf("keep old LED\n");
            }else{//如果是IDLE灯效进来
                prev_led_st = DisplayStatus;
                prev_led_time = DisplayTimer = 0;
                if(Pair_flag)
                    Pair_flag = 0;
                Set_LEDs(LED_BLACK);
            }
            
        }else{//新灯效优先级高
            prev_led_st = DisplayStatus;
            prev_led_time = DisplayTimer;  
            // printf("new LED\n");          
            if(DisplayStatus == STATUS_BT_TRANSLATING){
                LED_Color = LED_Color_Prev = LED_BREATH;
                ICP_Write(LED_DRIVER_ADDR,0x20,0);
                ICP_Write(LED_DRIVER_ADDR,0x21,0);
                // ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

                ICP_Write(LED_DRIVER_ADDR,0x23,0);
                ICP_Write(LED_DRIVER_ADDR,0x24,0);
                // ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

                ICP_Write(LED_DRIVER_ADDR,0x26,0);
                ICP_Write(LED_DRIVER_ADDR,0x27,0);
                // ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue); 
            } 
            switch(prev_led_st){//常亮灯效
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
                    Set_LEDs(LED_WHITE);
                    break;
            
                
                case STATUS_BT_ON:
                    Set_LEDs(LED_RED);
                    break;

                case STATUS_EP_RST://耳机复位
                    Set_LEDs(LED_WHITE);
                    // printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>\n");
                    break;

                case STATUS_BT_RECODING://录音中，红色常亮
                    Set_LEDs(LED_RED);
                    break;            
                case STATUS_PAIRING:
                    if(!Pair_flag)
                        Pair_flag = 1;
                    break;
                case STATUS_IDLE:               
                    if(BT_Pair_St == 0x01){//2710未配对，仍旧应亮配对灯效
                        DisplayStatus = STATUS_PAIRING;
                        DisplayTimer = 0xff;
                        flash_time = 0;
                        if(!Pair_flag)
                            Pair_flag = 1;
                    }
                    // else{
                    //     DisplayTimer = 0;
                    //     prev_led_time = 0;
                    //     event_state = EVENT_IDLE;
                    //     Set_LEDs(LED_BLACK);
                    // }
                    
                    break;                
                default:
                    // LED_Color = LED_Color_Prev = LED_BLACK;
                    // if(DisplayStatus == STATUS_BT_TRANSLATING){
                    //     ICP_Write(LED_DRIVER_ADDR,0x20,0);
                    //     ICP_Write(LED_DRIVER_ADDR,0x21,0);
                    //     // ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

                    //     ICP_Write(LED_DRIVER_ADDR,0x23,0);
                    //     ICP_Write(LED_DRIVER_ADDR,0x24,0);
                    //     // ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

                    //     ICP_Write(LED_DRIVER_ADDR,0x26,0);
                    //     ICP_Write(LED_DRIVER_ADDR,0x27,0);
                    //     // ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue); 
                    // }   
                        return;
                        
                    break;
            }
        } 
    }
    

    if(prev_led_time != 0xff){
        if(prev_led_time){
            prev_led_time--;
            DisplayTimer = prev_led_time;
            if(DisplayTimer == 0){
                DisplayStatus = STATUS_IDLE;
                Set_LEDs(LED_BLACK);
                event_state = EVENT_IDLE;
                printf("LED over\n");
            }
        }
        Task_Reflash_LED();
    }else{
        Task_Breath_LED();
    }
        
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