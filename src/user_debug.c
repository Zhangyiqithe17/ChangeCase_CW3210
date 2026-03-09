#include "user_debug.h"

void Debug_print(void)
{
    printf("V%d.%d.%d %d ",YEAR_VERSION_CHAR,WEEK_VERSION_CHAR,OUTPUT_VERSION_CHAR,BatteryPrecent);
    printf("u:%d Sl:%d LED:%d ",USBstatus,SleepTimer,DisplayStatus);
    printf("H:%d BVf:%.1f",Hall_Status,BatteryValue);
    printf("M:%d O:%d T:%d",Middle_lightValue,Other_lightValue,Breath_time);
    printf("\n");
    printf("L:%d %d R:%d %d ",Earphone_putin_f[EP_L],Earphone_L_Stopf,Earphone_putin_f[EP_R],Earphone_R_Stopf);
    printf("Lf:%.1f Rf:%.1f ",Earphone_Current[EP_L],Earphone_Current[EP_R]);
    printf("LB:%d RB:%d BT:%d ",Earphone_batcap[EP_L],Earphone_batcap[EP_R],Earphone_BT_State);
    printf("LP:%d RP:%d",Earphone_pwroff_flag[EP_L],Earphone_pwroff_flag[EP_R]);
    // printf("CS1:%d CS2:%d ",chargetype,chargeset);
    // printf("CC:%d ",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ICC));//RegAddr_SY8805_ChipSTA
    // printf("STA:%x ",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChipSTA));//RegAddr_SY8805_ChgEn
    // printf("Chg:%x",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChgEn));
    // printf("pairk:%d recok:%d",PAIR_KEY_PRESS(),RECOR_KEY_PRESS());//Middle_lightValue
    
    printf("\n");
}

