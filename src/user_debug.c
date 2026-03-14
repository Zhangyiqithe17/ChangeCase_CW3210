#include "user_debug.h"

void Debug_print(void)
{
    uint8_t i;
    uint16_t temp;
    float v_value;
    // DEBUG_TX_ENABLE;
    printf("V%d.%d.%d %d ",YEAR_VERSION_CHAR,WEEK_VERSION_CHAR,OUTPUT_VERSION_CHAR,BatteryPrecent);
    printf("u:%d Sl:%d LED:%d %d ",USBstatus,SleepTimer,DisplayStatus,DisplayTimer);
    printf("H:%d BVf:%.1f",Hall_Status,BatteryValue);
    // printf("M:%d O:%d T:%d",Middle_lightValue,Other_lightValue,Breath_time);
    printf("\n");
    printf("L:%d %d R:%d %d ",Earphone_putin_f[EP_L],Earphone_L_Stopf,Earphone_putin_f[EP_R],Earphone_R_Stopf);
    printf("Lf:%.1f Rf:%.1f ",Earphone_Current[EP_L],Earphone_Current[EP_R]);
    printf("LB:%d RB:%d BT:%d ",Earphone_batcap[EP_L],Earphone_batcap[EP_R],EP_Pair_St);
    printf("LP:%d RP:%d ",Earphone_pwroff_flag[EP_L],Earphone_pwroff_flag[EP_R]);
    printf("ddd:%x %x %d %d ",Cmd_2710,Sta_2710,BT_COMM_St,BT_rxbuff_num);
    // temp = ADC_Get_NTC_ADC();
    // printf("NTC:%d %d ",temp,ADC_Get_Value(0));
    printf("NTCR:%.2f-%d ",NTC_Resistor,NTC_ADC_Value);
    printf("\n");
#if 0 //2710串口中断里获取到的数据
    printf("buff:");
    for(i=0;i<RX_LEN;i++)
        printf("%x ",bt_return_buff[i]);
#endif
#if 0 //8805（与耳机）串口中断里获取到的数据
    printf("epbuff:");
    for(i=0;i<RX_LEN;i++)
        printf("%x ",ep_return_buff[i]);
#endif//ep_return_buff
    // printf("LP:%d %d %d ",Get_Priority(STATUS_EP_RST),Get_Priority(STATUS_EARPHONE_PAIR_OK),Get_Priority(STATUS_EP_L_OUT));
    // printf("CS1:%d CS2:%d ",chargetype,chargeset);
    // printf("CC:%d ",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ICC));//RegAddr_SY8805_ChipSTA
    // printf("STA:%x ",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChipSTA));//RegAddr_SY8805_ChgEn
    // printf("Chg:%x",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChgEn));
    // printf("pairk:%d recok:%d",PAIR_KEY_PRESS(),RECOR_KEY_PRESS());//Middle_lightValue
    
    printf("\n");
    // DEBUG_TX_DISABLE;
}

