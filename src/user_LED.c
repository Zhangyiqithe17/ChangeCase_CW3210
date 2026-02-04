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
void Task_Display_Led(void)	
{
    static uint8_t prev_led_st;
    static uint8_t LED_time = 0;
    // if(LED_f){//tws
    //     LED_time++;
    //     DisplayTimer = 0;
    //     if(LED_time == 1){//red
    //         Set_LEDs(LED_RED);
    //     }else if(LED_time == 2){//blue
    //         Set_LEDs(LED_GREEN);
    //     }else if(LED_time == 3){//green
    //         Set_LEDs(LED_BLUE);
    //     }else if(LED_time == 4){//white
    //         Set_LEDs(LED_WHITE);
    //     }else if(LED_time == 5){//no
    //         LED_time = 0;
    //         LED_f = false;
    //         // LED_Color = LED_BLACK;
    //         Set_LEDs(LED_BLACK);
    //     }
    // }else 
    if(DisplayStatus == STATUS_PAIRING){
        if(LED_Color == LED_BLACK){
            Set_LEDs(LED_WHITE);
        }else{
            Set_LEDs(LED_BLACK);
        }
    }else{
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

            case STATUS_IDLE:
                DisplayTimer = 0;
                event_state = EVENT_IDLE;
                Set_LEDs(LED_BLACK);
                break;                
            default:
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