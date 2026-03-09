#include "user_detection.h"


uint8_t Earphone_putin_f[2];
uint8_t Earphone_batcap[2]; 
uint8_t Earphone_BT_State;
uint8_t Earphone_putin_count[2];
float Earphone_Current[2];
uint16_t Earphone_Current_ADC[2];
uint8_t Earphone_charge_delay[2];

#if 0//def CONFIG_ENABLE_CASEINFO_CMD
// uint8_t Earphone_Lcaseinfo_delay;
// uint8_t Earphone_Rcaseinfo_delay;
uint8_t Earphone_caseinfo_delay[2];
////uint8_t Earphone_Lcaseinfo_wait;
////uint8_t Earphone_Rcaseinfo_wait;
#endif
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
uint8_t Earphone_reset_delay[2];
#endif
uint8_t Earphone_hall_delay[2];

uint8_t Earphone_Lpwroff_flag;
uint8_t Earphone_Rpwroff_flag;
uint16_t Earphone_pwroff_delay[2];  

uint8_t Earphone_L_recharge;  
uint8_t Earphone_R_recharge;

uint8_t Ntc_Protectf;
uint8_t Ntc_Protect_Timer;
uint8_t DisplayStatus;
uint8_t DisplayTimer;

uint8_t Batteryfull;
// 充电盒电池充电时，满电状态检测计时器
uint8_t Batteryfullcnt; 
//低电关机计数
uint8_t Batterypoweroffcnt;
// 充电盒电池低电标志
uint8_t Batterylow;
//充电盒低电，耳机入盒先给耳机充电，直到送完命令停止充电
uint8_t BatterylowDelay;

//充电仓放电保护
uint8_t Earphone_Ntc_Protectf;

uint8_t SleepTimer;

// 充电盒送命令失败标志 
uint8_t Earphone_cmd_Fail;

uint8_t Earphone_L_Addr_OK;
uint8_t Earphone_R_Addr_OK;
uint8_t UART0_rx_succ;

uint16_t Earphone_cmd_Fail_time;
uint8_t Earphone_LRTWS_time;

uint8_t icp_cmdtype = 0xff;

// 插外电，关盖，计时3小时复充一次
uint16_t Earphone_rechg_timer[2];

uint8_t Hall_Status = OPEN_STATUS;
uint8_t Hall_Closecnt;
uint8_t Hall_Opencnt;

void LED_USBCharge_Display(void)
{
    if(USBstatus && Ntc_Protectf == 0)
    {
        // NTC正常，USB插入，显示USB呼吸灯效
	    DisplayStatus = STATUS_USB_PLUGIN;
        DisplayTimer=20;//10s
        Batteryfullcnt = 0;
		//Batteryidlecnt = 0;
    }      
}

void Task_USB_Scan(void)
{
	// 充电使能默认关闭，插USB, bChipStat == SY8805_ChipStat_faultmode
	// 认为充电异常，所以这里不能用SY8805_Vin_Charging()来判断插USB
	//if(SY8805_Vin_Charging()==0)
	//	return;
	
	if(USBstatus==0 && sy8805_st_bVbusUVL==0)
	{
		USBstatus = 1;
		LED_USBCharge_Display();
        //SY8805_ChargeEn();
		printf("USBIN\n");
	}
}

#define LID_OPEN_CLOSE_DISPLAY_TIMER     50
void Earphone_lid_open_close_Display(void)
{
    //if(DisplayStatus != STATUS_OPEN_CASE)
    {
        DisplayStatus = STATUS_OPEN_CASE;
        // DisplayTimer = LID_OPEN_CLOSE_DISPLAY_TIMER;	// 显示充电盒电量5秒
        DisplayTimer = 20;//10s
        SleepTimer = DELAY_TO_SLEEP;
    }        
}

// 霍尔开关变化，清寄存器
void Hall_change_config(void)
{
    uint8_t i;
    Earphone_cmd_Fail = 0;
    // ICP_UART_ReCommand_Rst();   

    // Earphone_lid_open_close_Display();  
	// Task_Display_Led();

#if 0//def ENABLE_EAR_CHARGE_LOOP
    Earphone_LoopStop_OnOff(0,0);   // 开/关盖取消强制充电
    Earphone_LoopStop_OnOff(1,0);
#endif
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
    Earphone_caseinfo_delay[EP_L]=0; // 开/关盖清
    Earphone_caseinfo_delay[EP_R]=0; // 开/关盖清
    ////Earphone_Lcaseinfo_wait=0;  // 开/关盖清
    ////Earphone_Rcaseinfo_wait=0;  // 开/关盖清
#endif
    //Earphone_L_pwroff_flag=0;
    //Earphone_R_pwroff_flag=0;

#ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
	Earphone_ntc_alarm = 0;
	//Earphone_ntc_alarm_boost = 0;
	Earphone_ntc_alarm_timeout = 0;
	Earphone_L_ntc_pwroff = 0;
	Earphone_R_ntc_pwroff = 0;
#endif

    for(i=0;i<2;i++){
        Earphone_rechg_timer[i] = 0;
    }
}

void Det_putin_reflash_delay(uint8_t EP_n)
{
    if(Earphone_putin_f[EP_n])
    {       
        Earphone_In_Deal(EP_n, 1);// 关盖  
        // printf("zyq1 ");                              
        Earphone_hall_delay[EP_n]=DELAY_CLOSE_COMMAND;
        #ifdef ENABLE_BES_COMMAND_TO_EARPHONE
        Earphone_reset_delay[EP_n]=DELAY_RESET_COMMAND;
        #endif
    }
}

void Clr_All_Delay(uint8_t EP_n)
{
    Earphone_charge_delay[EP_n]=0;   // 开盖，取消发送组队命令
    #ifdef ENABLE_BES_COMMAND_TO_EARPHONE
    Earphone_reset_delay[EP_n]=0;
    #endif
    Earphone_pwroff_delay[EP_n]=0;
    Earphone_hall_delay[EP_n]=0; 
}

void Task_Hall_Scan(void)
{       
    uint8_t EP_n;
    if(Hall_Status==CLOSE_STATUS)
    {
		if(Earphone_LRTWS_time)
        {   
			Earphone_LRTWS_time--;
            if(Earphone_LRTWS_time==0)  
            {
                Earphone_hall_delay[EP_L] = DELAY_CLOSE_COMMAND;
                Earphone_hall_delay[EP_R] = DELAY_CLOSE_COMMAND;
            }
        }
    }
	#if 0
    if(HALL_PIN)
	#else
	if(SY8805_Get_Hall_State())
    #endif
    {
        Hall_Closecnt=0;
        Hall_Opencnt++;
        if(Hall_Opencnt>=LID_DET_TIME)
        {
            Hall_Opencnt=0;
            if(Hall_Status==CLOSE_STATUS)
            {
                Hall_Status = OPEN_STATUS;    // CLOSE->OPEN   
                printf("OP H ");   
                DisplayStatus = STATUS_OPEN_CASE;
                DisplayTimer = 20;//10s
#ifdef ENABLE_TIMER_WAKE_SLEEP_FOR_CHARGE
				Earphone_Wake_Number = 0;
#endif    
                Hall_change_config();               
                #if 0
				if(Earphone_LRTWS_time)
				{
					// 耳机正在盒内组队中，不送开盖命令，因为耳机当前就是开盖状态
					return;
				}
                #else
                Earphone_LRTWS_time=0;
                #endif
                if(Earphone_putin_f[EP_L])
                {               
                    Clr_All_Delay(EP_L); 
					Earphone_Lpwroff_flag=0;
                    if(Earphone_L_Stopf)
                    {
                    	// 左耳在盒内满电关机了，先给5V激活耳机，然后延时送开盖命令
                        Earphone_In_Deal(EP_L, 1); // 开盖                                     
                        Earphone_hall_delay[EP_L] = DELAY_OPEN_COMMAND;                     
                    }
                    else
                    {
                        if(Earphone_putin_f[EP_R]==0)
                        {
                            // 右耳不存在，单送左耳开盖指令
                            ICP_UART_Command(CMD_SEND_L_OPEN);
                        }
                    }
                }
                if(Earphone_putin_f[EP_R])
                {              
                    Clr_All_Delay(EP_R);
					Earphone_Rpwroff_flag=0;
                    if(Earphone_R_Stopf)
                    {
                    	// 右耳在盒内满电关机了，先给5V激活耳机，然后延时送开盖命令
                        Earphone_In_Deal(EP_R, 1);	// 开盖        	                                     
                        Earphone_hall_delay[EP_R] = DELAY_OPEN_COMMAND;                     
                    }
                    else
                    {
                        if(Earphone_putin_f[EP_L]==0)
                        {
                            // 左耳不存在，单送右耳开盖指令
                            ICP_UART_Command(CMD_SEND_R_OPEN);
                        }
                        else
                        {
                            // 左右耳同时存在，送双耳开盖指令
                            ICP_UART_Command(CMD_SEND_LR_OPEN);
                        }
                    }
                } 
				
            }
        }
    }
    else
    {
        Hall_Opencnt=0;
        Hall_Closecnt++;
        if(Hall_Closecnt>=LID_DET_TIME)
        {
            Hall_Closecnt=0;
            if(Hall_Status==OPEN_STATUS)
            {
                Hall_Status = CLOSE_STATUS;    // OPEN->CLOSE 
                Hall_change_config();    
                printf("cl H "); 
                DisplayStatus = STATUS_CLOSE_CASE;
                DisplayTimer = 6;//3s          
                if(Earphone_putin_f[EP_L] || Earphone_putin_f[EP_R])
                {
                	/*
                	关盖低电关机时，如果盒子低电关机计数判断中，需要清低电关机计数，
                	否则耳机刚刚接收到关盖指令，马上发关机指令，耳机可能无法关机。
                	*/
                	if(Batterypoweroffcnt)
						Batterypoweroffcnt = 0;
                    
                    for(EP_n=0;EP_n<2;EP_n++){
                        Det_putin_reflash_delay(EP_n);
                    }                    
                }
            }
        }
    }
}

#define EAR_INOUT_DISPLAY_TIMER     30
void Earphone_inout_case_Display(void)
{
    //if(DisplayStatus != STATUS_EARPHONE_INOUT)
    {
        // DisplayStatus = STATUS_EARPHONE_INOUT;
        // // DisplayTimer = EAR_INOUT_DISPLAY_TIMER;	// 显示充电盒电量5秒
        // DisplayTimer = 4;//2s
        // SleepTimer = DELAY_TO_SLEEP;
    }        
}

// 耳机入仓处理
void Earphone_In_Deal(uint8_t LR_SW, uint8_t bchg_timer_rst)
{
    if(LR_SW == 0)
    {
        // 左耳入仓
        if(Earphone_Ntc_Protectf == 0)
        {                  
            Earphone_charge_delay[EP_L] = 0;                       

            if(Earphone_L_recharge==0)
                Earphone_inout_case_Display();                           
            Earphone_L_recharge = 0; 

            SY8805_BOOST_VOL_EN(bchg_timer_rst);  
			// 充电盒低电状态，设置给耳机充电250毫秒，唤醒入盒的低电关机的耳机
			if(Batterylow)
				BatterylowDelay = 5;	            
#if 0//def ENABLE_EAR_CHARGE_LOOP
            Earphone_LoopStop_OnOff(0,0);
#endif
			Earphone_pwroff_delay[EP_L] = 0;
        }
        else
        {
            Earphone_L_Stopf = 1;         
            Earphone_L_recharge = 1;    // 耳机NTC恢复要复充  
            if(Hall_Status == CLOSE_STATUS)
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
                Earphone_pwroff_delay[EP_L] = Earphone_reset_delay[EP_L]+DELAY_PWROFF_COMMAND; 
#else
				Earphone_pwroff_delay[EP_L] = DELAY_PWROFF_COMMAND;
#endif
		}                  
#ifdef ENABLE_PRINT_EAR_INOUT
      	printf("Lin\n");
#endif                   
    }
    else if(LR_SW == 1)
    {
        // 右耳入仓
        if(Earphone_Ntc_Protectf == 0)
        {                       
            Earphone_charge_delay[EP_R] = 0;         

            if(Earphone_R_recharge==0)
                Earphone_inout_case_Display();           
            Earphone_R_recharge = 0; 

            SY8805_BOOST_VOR_EN(bchg_timer_rst);  
			// 充电盒低电状态，设置给耳机充电250毫秒，唤醒入盒的耳机
			if(Batterylow)
				BatterylowDelay = 5;	
#if 0//def ENABLE_EAR_CHARGE_LOOP
            Earphone_LoopStop_OnOff(1,0);
#endif
			Earphone_pwroff_delay[EP_R] = 0;
        }
        else
        {
            Earphone_R_Stopf = 1;         
            Earphone_R_recharge = 1;    // 耳机NTC恢复要复充  
            if(Hall_Status == CLOSE_STATUS)
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
                Earphone_pwroff_delay[EP_R] = Earphone_reset_delay[EP_R]+DELAY_PWROFF_COMMAND;                                                         
#else
				Earphone_pwroff_delay[EP_R] = DELAY_PWROFF_COMMAND;
#endif
		}                  
#ifdef ENABLE_PRINT_EAR_INOUT
      	printf("Rin\n");
#endif                   
    }
	
    SleepTimer = DELAY_TO_SLEEP2; 
}

// 耳机出仓判断及处理
// void Earphone_Out_Deal(uint8_t EP_n, uint8_t bdisplay)
void Earphone_Out_Deal(uint8_t EP_n)
{
    // 出仓
    // 通道负载不存在
    Earphone_putin_count[EP_n] = 0; 
    Earphone_putout_count[EP_n]++;
    if(Earphone_putout_count[EP_n]>=EAR_OUT_DET_TIME)
    {
        Earphone_putout_count[EP_n] = 0;
        if(Earphone_putin_f[EP_n])
        {                                                   
            Earphone_putin_f[EP_n] = 0;   // 清右耳入仓标志
            printf("%d out\n",EP_n);
            Earphone_BT_State = 0;
            if(EP_n == EP_L){
                DisplayStatus = STATUS_EP_L_OUT;
                event_state = EVENT_EP_L_OUT;
                DisplayTimer = 10;//5s
                Earphone_batcap[EP_L] = 0;
            }else{
                DisplayStatus = STATUS_EP_R_OUT;
                event_state = EVENT_EP_R_OUT;
                DisplayTimer = 10;//5s
                Earphone_batcap[EP_R] = 0;
            }
            
            // DisplayTimer = 10;//5s

            if(EP_n == EP_L){
                Earphone_L_Stopf = 0;
                Earphone_L_recharge = 0;
            }
            else if(EP_n == EP_R){
                Earphone_R_Stopf = 0;
                Earphone_R_recharge = 0;
            }
            
#if 0//def CONFIG_ENABLE_CASEINFO_CMD         
            Earphone_caseinfo_delay[EP_n]=0; // 出盒清
            ////Earphone_Rcaseinfo_wait=0;  // 出盒清
            ///或 Earphone_Lcaseinfo_wait=0;  // 出盒清                                        
#endif
            Clr_All_Delay(EP_n);
            // Earphone_charge_delay[EP_n] = 0; 
            // //Earphone_reset_delay[EP_n] = 0;
            // Earphone_pwroff_delay[EP_n] = 0;
            // Earphone_hall_delay[EP_n] = 0;
            
            sy8801_boost_timer[EP_n] = 0xffff;// 设置右耳充电停止计时
            Earphone_stop_cnt[EP_n] = 0;  

#if 0//def ENABLE_EAR_CHARGE_LOOP
            Earphone_LoopStop_OnOff(EP_n,0);
#endif    
            //if(Earphone_Ntc_Protectf == 0 && bdisplay && Batterylow==0)
            //if(Earphone_Ntc_Protectf == 0 && bdisplay)
            //{
            //    Earphone_inout_case_Display();  
            //}
        }      
    }

}

void Earphone_Stop_Charge(uint8_t lrsw, uint8_t boost_timer_di)
{
    if(lrsw==0)
    {       
        if(Earphone_cmd_Fail==CMD_SEND_L_CLOSE)
            Earphone_cmd_Fail = 0;
        else if(Earphone_cmd_Fail==CMD_SEND_LR_CLOSE)
            Earphone_cmd_Fail = CMD_SEND_R_CLOSE;
        Earphone_cmd_Fail_time=0;
                
        Earphone_L_Stopf = 1;
        if(boost_timer_di)
            sy8801_boost_timer[EP_L] = 0xffff; // 设置左耳充电停止计时(停止充电可以不清)
		if(Earphone_putin_f[EP_R] && (sy8805_bst_comm_en&SY8805_EN_VOR))
        {
            // 右耳在充电，只关左耳5V
            SY8805_VOL_DI();
        }
        else
        {
            // 右耳没有充电，关boost升压和左耳5V
            SY8805_BOOST_VOL_DI();
        }
#ifdef ENABLE_PRINT_EAR_INOUT
        printf("LStop\n");
#endif   
    }
    else if(lrsw==1)
    {          
        if(Earphone_cmd_Fail==CMD_SEND_R_CLOSE)
            Earphone_cmd_Fail = 0;
        else if(Earphone_cmd_Fail==CMD_SEND_LR_CLOSE)
            Earphone_cmd_Fail = CMD_SEND_L_CLOSE;
        Earphone_cmd_Fail_time=0;
      
        Earphone_R_Stopf = 1;
        if(boost_timer_di)
            sy8801_boost_timer[EP_R] = 0xffff; // 设置右耳充电停止计时
        if(Earphone_putin_f[EP_L] && (sy8805_bst_comm_en&SY8805_EN_VOL))
        {
            // 左耳在充电，只关右耳5V                      
            SY8805_VOR_DI();
        }
        else
        {
            // 左耳没有充电，关boost升压和右耳5V                     
            SY8805_BOOST_VOR_DI();
        }
#ifdef ENABLE_PRINT_EAR_INOUT
        printf("RStop\n");
#endif   
    }
	
}
//判断各个通道充电状态 //是否停充
void Ep_Det_Charge_State(uint8_t EP_n)
{
    uint8_t light_load,boosterr;
    boosterr = sy8805_st_bBoosterr;//充电超时
    if(EP_n == EP_L){
        light_load = sy8805_st_bVOL_Ioff;//轻载 
    }else{
        light_load = sy8805_st_bVOR_Ioff;//轻载 
    }
    // 右耳充电时，判断轻载标志，可能右耳满电或右耳出仓
    // 右耳在盒充电超过120分钟，强制停止给耳机充电
    // 右耳低电，强制停止给耳机充电
    // if(sy8805_st_bVOR_Ioff //轻载
    if(light_load //轻载
        || (Batterylow && BatterylowDelay==0) //仓低电
        || (sy8801_boost_timer[EP_n]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_n]!=0xffff)
        //|| sy8805_st_bBoosterr)    //充电超时  
        || boosterr)    //充电超时 

    {
        // 通道2轻载标志
        Earphone_stop_cnt[EP_n]++;
        if((Earphone_stop_cnt[EP_n]>=EAR_FULL_TIME_LID_OPEN && Hall_Status==OPEN_STATUS)//开盖时检测20x25=500ms
            ||(Earphone_stop_cnt[EP_n]>=EAR_FULL_TIME_LID_CLOSE && Hall_Status==CLOSE_STATUS)//关盖时检测20x200=4s
            ||(Earphone_stop_cnt[EP_n]>=EAR_FULL_TIME_BAT_LOW && Batterylow)) //低电时检测20x25=500ms              
        {
            Earphone_stop_cnt[EP_n] = 0;      
            if(Batterylow) 
                printf("low close5V "); 
            else if(boosterr)
                printf("boosterr ");
            else if(light_load)
                printf("lightload ");
            else    
                printf("boostT:%ld ",sy8801_boost_timer[EP_n]);
            printf("stop C%d ",EP_n);               
            //if(Earphone_R_Stopf == 0)                    
            {                
            #if 0//def ENABLE_EAR_CHARGE_LOOP                                    
                if(/*Earphone_reset_delay[EP_n]==0 && Earphone_charge_delay[EP_n]==0*/                               
                    Batterylow==0 && sy8801_boost_timer[EP_n]<EAR_CHARGING_10MIN
                    && Hall_Status==OPEN_STATUS)
                {
                    Earphone_LoopStop_OnOff(EP_n,1);  
                    Earphone_Stop_Charge(EP_n,0);
                    //#ifdef ENABLE_PRINT_EAR_INOUT
                    //printf("EP_n Stop\n");
                    //#endif  
                }
                else
            #endif
                {       
                    Earphone_Stop_Charge(EP_n,1);	//停止充电
                    if(Hall_Status==CLOSE_STATUS)
                    {
                        // 1. 充电盒开盖和低电情况下，关盖后，等待硬件复位后再延时15秒送关机指令
                        // 2. 充电盒关盖情况下，充电盒低电，延时15秒送关机指令
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
                        Earphone_pwroff_delay[EP_n] = Earphone_reset_delay[EP_n]+DELAY_PWROFF_COMMAND;
#else
                        Earphone_pwroff_delay[EP_n] = DELAY_PWROFF_COMMAND;
#endif
                        //printf("Rpwroff\n");
                    }
                }
                SleepTimer = DELAY_TO_SLEEP2; 
            }                    
        }
    }
    else
    {
        if(EP_n == EP_L){
            Earphone_L_Stopf = 0;
        }else if(EP_n == EP_R){
            Earphone_R_Stopf = 0;
        }
        
        Earphone_stop_cnt[EP_n] = 0;
        //icp1106_st.bits.bCh2LsCur_flg=0;
    }
}

//判断各个通道负载状态
void Ep_Det_Load_State(uint8_t EP_n)
{
    uint8_t Load_states;
    if(EP_n == 0){
        Load_states = sy8805_st_bVOL_Loadon;
    }else{
        Load_states = sy8805_st_bVOR_Loadon;
    }

    if(Load_states)//负载存在
    {
            // 通道1负载存在
            Earphone_putout_count[EP_n] = 0;            
            Earphone_putin_count[EP_n]++;
            if(Earphone_putin_count[EP_n]>=EAR_IN_DET_TIME)
            {
                Earphone_putin_count[EP_n] = 0;
                if(Earphone_putin_f[EP_n] == 0)
                {                    
                    Earphone_putin_f[EP_n] = 1;   //此处判断入仓    
                    printf("%d in\n",EP_n); 
                      
                    if(EP_n == EP_L){
                        // DisplayStatus = STATUS_EP_L_IN;
                        event_state = EVENT_EP_L_IN;
                    }else{
                        // DisplayStatus = STATUS_EP_R_IN;
                        event_state = EVENT_EP_R_IN;
                    }
                    // DisplayTimer = 10;//5s
                    Earphone_stop_cnt[EP_n] = 0; 
//                    Earphone_L_Addr_OK = 0;					
                    Earphone_In_Deal(EP_n,1);	// 正常检测到负载
#if 0//def CONFIG_ENABLE_CASEINFO_CMD		             
                    Earphone_caseinfo_delay[EP_n] = DELAY_CASEINFO_COMMAND;
                    if(Earphone_putin_f[1-EP_n])
                        Earphone_caseinfo_delay[1-EP_n] = DELAY_CASEINFO_COMMAND;
                                
#else
					Earphone_hall_delay[EP_n] = DELAY_CASEINFO_COMMAND;
                    if(Earphone_putin_f[1-EP_n])
                        Earphone_hall_delay[1-EP_n] = DELAY_CASEINFO_COMMAND;         
#endif
                }
            }	
    }
    else//负载不存在
    {     
            // Earphone_Out_Deal(EP_n,1);//判断出仓消抖
            Earphone_Out_Deal(EP_n);//判断出仓消抖
    }  
}

void Send_Open_or_Close_Lid_cmd(uint8_t EP_n)
{
#if 0//def CONFIG_ENABLE_CASEINFO_CMD
    if(Earphone_caseinfo_delay[EP_n])
    {
        Earphone_caseinfo_delay[EP_n]--;
        if(Earphone_caseinfo_delay[EP_n]==0)
        {
            if(Earphone_putin_f[1-EP_n]==0)
            {                   
                if(Hall_Status==OPEN_STATUS)                       
                    ICP_UART_Command(CMD_SEND_L_OPEN + EP_n); 
                else
                    ICP_UART_Command(CMD_SEND_L_CLOSE + EP_n);
            }else if(EP_n == EP_R)
            {
                if(Hall_Status==OPEN_STATUS)
                    ICP_UART_Command(CMD_SEND_LR_OPEN);  	
                else
                    ICP_UART_Command(CMD_SEND_LR_CLOSE);
            }
        }
    }
            
#endif
            if(Earphone_hall_delay[EP_n])
            {
                // OPEN/CLOSE                                    
                Earphone_hall_delay[EP_n]--;              
                if(Earphone_hall_delay[EP_n]==0)
                {                                             
                    if(Earphone_putin_f[1-EP_n]==0)
                    {
                        // 右耳不存在，单送左耳开、关盖指令
                        if(Hall_Status==OPEN_STATUS)            		               
                            ICP_UART_Command(CMD_SEND_L_OPEN + EP_n);  	// 给左耳送open命令   
                        else
                            ICP_UART_Command(CMD_SEND_L_CLOSE + EP_n);  	// 给左耳送close命令   
                    }else if(EP_n == EP_R)
                    {
                        // 左耳存在，左右耳同时送开/关盖指令
                        if(Hall_Status==OPEN_STATUS)
                            ICP_UART_Command(CMD_SEND_LR_OPEN);	// 给左右耳送open命令 
                        else
                        {
                            ICP_UART_Command(CMD_SEND_LR_CLOSE);  	// 给左右耳送close命令   					    
                            if(UART0_rx_succ 
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE								
                                && Earphone_reset_delay[EP_R]
#endif
                            )
                            {
                                // 双耳发关盖命令成功后，接着送组队命令
                                Earphone_charge_delay[EP_L]=DELAY_PAIR_COMMAND2;
                                Earphone_charge_delay[EP_R]=DELAY_PAIR_COMMAND2;
                            }
                        }
                    }                                                         
                }         
            }
}
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
void Send_Reset_Command_after_CLoseLid(uint8_t EP_n)
{
    // 耳机入仓，关盖10秒给耳机送命令复位
    if(Earphone_reset_delay[EP_n])
    {
        Earphone_reset_delay[EP_n]--;
        if(Earphone_reset_delay[EP_n] == 0)
        {                             
            Send_BES_ResetCommand(EP_n + 1);   
            Earphone_hall_delay[EP_n]=DELAY_CLOSE_COMMAND2;  
        }
    }
}
#endif
void Earphone_In_And_Out_Detection(void)
{
#if 1    
#if 0//def CASE_EfficeCharge_TO_EAR_ENABLE
	if(Earphone_OCPf || ICP1108_EfficeChargeCheck()) 
#else
    if(Earphone_OCPf)
#endif
    {
        // 过流保护中，返回
        //sy8801_boost_timer[EP_L] = 0xffff;// 设置左耳充电停止计时
        //sy8801_boost_timer[EP_R] = 0xffff;// 设置右耳充电停止计时
        return;
    }
#ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
	if(Earphone_ntc_alarm)
	{
		// 设置升压输出
		if(Earphone_putin_f[EP_L] && Earphone_L_Stopf && Earphone_Lpwroff_flag==0)
			SY8805_BOOST_VOL_EN(1);
		if(Earphone_putin_f[EP_R] && Earphone_R_Stopf && Earphone_Rpwroff_flag==0)
			SY8805_BOOST_VOR_EN(1);
		// 耳机NTC保护了，保持5V输出，等待温度下降，耳机恢复充电
		if((!Earphone_ntc_alarm_timeout))
		{
			// 超过30分钟，温度没有恢复，退出跑正常满电流程
			Earphone_ntc_alarm=0;
			if((sy8805_bst_comm_en&SY8805_EN_VOL))
			{
				Earphone_L_ntc_pwroff = 1;
			}
			if((sy8805_bst_comm_en&SY8805_EN_VOR))
			{
				Earphone_R_ntc_pwroff = 1;
			}
		}
		if(Earphone_Current[EP_L]>80||Earphone_Current[EP_R]>80)
		{
			// 耳机恢复充电
			Earphone_ntc_alarm=0;
		}
		return;
	}
#endif
#if 0//def CASE_EfficeCharge_TO_EAR_ENABLE   
    if(ICP1108_EfficeChargeCheck())
	{
		uint8_t boff=0;
		// 效率充模式
	    if(USBstatus)
        {   
            boff = 1;   // 插入外电关闭效率充	
        }
	    if(Hall_Status==CLOSE_STATUS)
        {  
			if(Batterylow 
				|| (sy8801_boost_timer[EP_L]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_L]!=0xffff)
                || (sy8801_boost_timer[EP_R]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_R]!=0xffff))
			{
			    boff = 1;   // 低电或充电超时关闭效率充		   		
			}
		}
        else
        {
            boff = 1;   // 开盖关闭效率充
        }
		if(boff)
	    {   
	        // 退出效率充和升压到5V
	        ICP1108_EfficeChargeInit();  
	        Icp1108BstEnable();
	//#ifdef ENABLE_PRINT_EfficeCharge
	//        printf("Exit_EfChg\n");
	//#endif  
	    }
		return;
	}
 #endif
 //以下，首先判断是否要停止充电
////////////////////////////////////////////////////////L Earphone_putin_f[EP_L] ////////////////////////////////////////////////////////////////////// 
#if 1
    if(Earphone_putin_f[EP_L])
    {
#if 0//def ENABLE_EAR_CHARGE_LOOP
        if(Earphone_L_LoopStopf)
        {            
            //Earphone_L_LoopStoptime++;
            if(Earphone_L_LoopStopst==0)
            {
                if(icp1106_st.bits.bCh1LdEX == 0)
                {
                    // 负载不存在，判断出盒                 
                    // Earphone_Out_Deal(0,1);
                    Earphone_Out_Deal(0);
                }
                else
                {
                    // 负载存在，给耳机充240ms                 
                    Earphone_putout_count[EP_L] = 0;                
                    ICP1108_BOOST_VOL_EN(0);                   
                    Earphone_L_LoopStopcnt = 10;  
                    Earphone_L_LoopStopst = 1;
                }         
            }
            else if(Earphone_L_LoopStopst==1)
            {
                if((sy8801_boost_timer[EP_L]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_L]!=0xffff)
                    || Batterylow)
                {
                    // 充电总时间已经到了或充电盒低电，退出10分钟强制充电
                    Earphone_LoopStop_OnOff(0,0);  
                    Earphone_Stop_Charge(0,1);                  
                }
                else if(Earphone_L_LoopStoptime>=EAR_LOOPSTOP_TIMESUM)          
                {
                    // 10分钟超时，退出
                    Earphone_LoopStop_OnOff(0,0); 
                    Earphone_Current[EP_L] = ICP1108_GetSenseADC(Sen_IDmos1); 
                    if(icp1106_st.bits.bCh1LdCur || Earphone_Current[EP_L]<100)
                    {
                        // 左耳电流小于1mA/3mA，说明左耳已经满电
                        Earphone_Stop_Charge(0,1);   
                        if(Hall_Status==CLOSE_STATUS)
                        {
                            Earphone_pwroff_delay[EP_L] = DELAY_PWROFF_COMMAND2;
                            SleepTimer = DELAY_TO_SLEEP;
                        }
                    } 
                }
                else
                {
                    if(Earphone_L_LoopStopcnt)
                        Earphone_L_LoopStopcnt--;
                    if(Earphone_L_LoopStopcnt == 0)
                    {
                        // 给耳机充电200ms后，停止充电，判定耳机是否出盒
                        Earphone_Stop_Charge(0,0);                                     
                        Earphone_L_LoopStopst = 0;
                    }
                }
            }                                  
            SleepTimer = DELAY_TO_SLEEP;       
        }
        else
#endif
        {     
            if((sy8805_bst_comm_en&SY8805_EN_VOL))    // 通道1充电状态
            {                           
                // 左耳充电时，判断轻载标志，可能左耳满电或左耳出仓
                // 左耳在盒充电超过120分钟，强制停止充电
                // 左耳低电，强制停止给耳机充电
                Ep_Det_Charge_State(EP_L);
//                 if(sy8805_st_bVOL_Ioff //轻载
// 					|| (Batterylow && BatterylowDelay==0) //仓低电
//                     || (sy8801_boost_timer[EP_L]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_L]!=0xffff)
//                     || sy8805_st_bBoosterr)    //充电超时           
//                 {      
//                     // 通道2轻载标志
//                     Earphone_stop_cnt[EP_L]++;
//                     if((Earphone_stop_cnt[EP_L]>=EAR_FULL_TIME_LID_OPEN && Hall_Status==OPEN_STATUS)//开盖时检测20x25=500ms
//                         ||(Earphone_stop_cnt[EP_L]>=EAR_FULL_TIME_LID_CLOSE && Hall_Status==CLOSE_STATUS)//关盖时检测20x200=4s
//                         ||(Earphone_stop_cnt[EP_L]>=EAR_FULL_TIME_BAT_LOW && Batterylow))//低电时检测20x25=500ms
//                     {
//                         Earphone_stop_cnt[EP_L] = 0;                       
//                         //if(Earphone_L_Stopf == 0)                    
//                         {                  
//                         #if 0//def ENABLE_EAR_CHARGE_LOOP 
//                             if(/*Earphone_reset_delay[EP_L]==0 && Earphone_charge_delay[EP_L]==0*/                                                          
//                                 Batterylow==0 && sy8801_boost_timer[EP_L]<EAR_CHARGING_10MIN
//                                 && Hall_Status==OPEN_STATUS)                       
//                             {
//                                 Earphone_LoopStop_OnOff(EP_L,1);  
//                                 Earphone_Stop_Charge(EP_L,0);
//                                 //#ifdef ENABLE_PRINT_EAR_INOUT
//                                 //printf("LLpStop\n");
//                                 //#endif  
//                             }
//                             else
//                         #endif
//                             {              
//                                 Earphone_Stop_Charge(EP_L,1);//停止充电
//                                 if(Hall_Status==CLOSE_STATUS)
//                                 {
//                                     // 1. 充电盒开盖和低电情况下，关盖后，等待硬件复位后再延时15秒送关机指令
//                                     // 2. 充电盒关盖情况下，充电盒低电，延时15秒送关机指令      
// #ifdef ENABLE_BES_COMMAND_TO_EARPHONE
//                                     Earphone_pwroff_delay[EP_L] = Earphone_reset_delay[EP_L]+DELAY_PWROFF_COMMAND;
// #else
//                                     Earphone_pwroff_delay[EP_L] = DELAY_PWROFF_COMMAND;
// #endif
//                                     //printf("Lpwroff：%d\n", (int)Earphone_pwroff_delay[EP_L]);                           
//                                 }
//                             }
//                             SleepTimer = DELAY_TO_SLEEP2;
//                         }
//                     }               
//                 }
// 				else
//                 {                                                        
//                     Earphone_L_Stopf = 0;
//                     Earphone_stop_cnt[EP_L] = 0;             
//                 }
            } else{//不在充电状态
                // printf("L ");
                // if(Earphone_cmd_Fail)
                // if(icp_cmdtype != 0xff)
                // {
                //     if(icp_cmdtype==CMD_SEND_L_OPEN){//Earphone_cmd_Fail
                //         SY8805_BOOST_VOL_EN(1);
                //         // printf("5V wakeup L\n");
                //     }
                // }
            }       
        }               
    }
#endif
////////////////////////////////////////////////////////R Earphone_putin_f[EP_R] //////////////////////////////////////////////////////////////////
    if(Earphone_putin_f[EP_R])
    {
#if 0//def ENABLE_EAR_CHARGE_LOOP
        if(Earphone_R_LoopStopf)
        {            
            //Earphone_R_LoopStoptime++;
            if(Earphone_R_LoopStopst==0)
            {
                if(icp1106_st.bits.bCh2LdEX == 0)
                {
                    // 负载不存在，判断出盒                 
                    // Earphone_Out_Deal(1,1);
                    Earphone_Out_Deal(1);
                }
                else
                {
                    // 负载存在，给耳机充240ms                 
                    Earphone_putout_count[EP_R] = 0;                
                    ICP1108_BOOST_VOR_EN(0);                   
                    Earphone_R_LoopStopcnt = 10;  
                    Earphone_R_LoopStopst = 1;
                }
            }
            else if(Earphone_R_LoopStopst==1)
            {
                if((sy8801_boost_timer[EP_R]>=EAR_CHARGING_TIMESUM && sy8801_boost_timer[EP_R]!=0xffff)
                    || Batterylow)
                {
                    // 充电总时间已经到了或充电盒低电，退出10分钟强制充电
                    Earphone_LoopStop_OnOff(1,0);  
                    Earphone_Stop_Charge(1,1);                  
                }
                else if(Earphone_R_LoopStoptime>=EAR_LOOPSTOP_TIMESUM)            
                {
                    // 10分钟超时，退出
                    Earphone_LoopStop_OnOff(1,0);
                    Earphone_Current[EP_R] = ICP1108_GetSenseADC(Sen_IDmos2);
                    if(icp1106_st.bits.bCh2LdCur || Earphone_Current[EP_R]<100)
                    {
                        // 右耳电流小于1mA/3mA，说明右耳已经满电
                        Earphone_Stop_Charge(1,1);   
                        if(Hall_Status==CLOSE_STATUS)
                        {
                            Earphone_pwroff_delay[EP_R] = DELAY_PWROFF_COMMAND2;
                            SleepTimer = DELAY_TO_SLEEP;
                        }
                    }
                }
                else
                {
                    if(Earphone_R_LoopStopcnt)
                        Earphone_R_LoopStopcnt--;
                    if(Earphone_R_LoopStopcnt == 0)
                    {
                        // 开盖情况下，给耳机充电200ms后，停止充电，判定耳机是否出盒
                        Earphone_Stop_Charge(1,0);                   
                        Earphone_R_LoopStopst = 0;
                    }
                }
            }                          
            SleepTimer = DELAY_TO_SLEEP;       
        }
        else
#endif
        {
            if((sy8805_bst_comm_en&SY8805_EN_VOR))    // 通道2充电状态
            {                      
                Ep_Det_Charge_State(EP_R);
            }else{

                // if(icp_cmdtype != 0xff)
                // {
                //     if(icp_cmdtype==CMD_SEND_R_OPEN){//Earphone_cmd_Fail
                //         SY8805_BOOST_VOR_EN(1);
                //         //  printf("5V wakeup R\n");
                //     }else if(icp_cmdtype==CMD_SEND_LR_OPEN){
                //         SY8805_BOOST_VOL_EN(1);
                //         SY8805_BOOST_VOR_EN(1);
                //         // printf("5V wakeup LR\n");
                //     }
                // }
            }
        }
    }
	
/////////////////////////////////////////以上是在仓充电时，判断关闭充电的条件/////////////////////////////////////////////////////
    // 通道1是左耳
#if 0//def ENABLE_EAR_CHARGE_LOOP
    if((sy8805_bst_comm_en&SY8805_EN_VOL)==0 && Earphone_L_LoopStopf==0)    // 通道1负载检测状态
#else
	if((sy8805_bst_comm_en&SY8805_EN_VOL)==0)
#endif
    {
        Ep_Det_Load_State(EP_L);
    }
    
//check_R:
    // 通道2是右耳
#if 0//def ENABLE_EAR_CHARGE_LOOP
    if((sy8805_bst_comm_en&SY8805_EN_VOR)==0 && Earphone_R_LoopStopf==0)    // 通道2负载检测状态
#else
	if((sy8805_bst_comm_en&SY8805_EN_VOR)==0)
#endif
    {    
        Ep_Det_Load_State(EP_R);
//         if(sy8805_st_bVOR_Loadon)//负载是否存在
//         {
//             // 通道2负载存在
//             Earphone_putout_count[EP_R] = 0;   
//             Earphone_putin_count[EP_R]++;
//             if(Earphone_putin_count[EP_R]>=EAR_IN_DET_TIME)
//             {
//                 Earphone_putin_count[EP_R] = 0;
//                 if(Earphone_putin_f[EP_R] == 0)
//                 {                    
//                     Earphone_putin_f[EP_R] = 1;   // 此处判断入仓 
//                     Earphone_stop_cnt[EP_R] = 0; 
// //                  Earphone_R_Addr_OK = 0;    									
//                     Earphone_In_Deal(EP_R,1);	// 正常检测到负载
// #if 0//def CONFIG_ENABLE_CASEINFO_CMD					
//                     Earphone_caseinfo_delay[EP_R] = DELAY_CASEINFO_COMMAND;
//                     if(Earphone_putin_f[1-EP_R])
//                         Earphone_caseinfo_delay[1-EP_R] = DELAY_CASEINFO_COMMAND;
// #else
// 					Earphone_hall_delay[EP_R] = DELAY_CASEINFO_COMMAND;
//                     if(Earphone_putin_f[1-EP_R])
//                         Earphone_hall_delay[1-EP_R] = DELAY_CASEINFO_COMMAND;
// #endif
//                 }      
//             }
//         }
//         else
//         {              
//          // Earphone_Out_Deal(EP_R,1);//判断出仓消抖
//              Earphone_Out_Deal(EP_R);//判断出仓消抖
//         }
    }
	
/////////////////////////////////////////以上在负载检测状态，对耳机在仓状态进行检测和更新/////////////////////////////////////////////////////////////////////////
//check_end:
#if 1
    //if(USBstatus == 0)
	{
        if(Earphone_putin_f[EP_L] && Earphone_putin_f[EP_R])
        {
            if(Earphone_charge_delay[EP_L] || Earphone_charge_delay[EP_R])
            {
                // 左右耳都入盒后才处理TWS配对    
                if(Earphone_charge_delay[EP_L])
                    Earphone_charge_delay[EP_L]--;
                if(Earphone_charge_delay[EP_R])
                    Earphone_charge_delay[EP_R]--;
                if(Earphone_charge_delay[EP_L]==0 && Earphone_charge_delay[EP_R]==0)
                {   
#if 0              
                    // 给左右耳送配对命令
                    Earphone_L_Addr_OK=0;
                    Earphone_R_Addr_OK=0;
                    ICP_UART_Command(CMD_GET_LR_ADDR);  
                    if(Earphone_L_Addr_OK && Earphone_R_Addr_OK)
                    { 
                        Earphone_L_Addr_OK = 0;
                        Earphone_R_Addr_OK = 0;
                        // delay1ms(30);
                        SysTickDelay(60);
                        ICP_UART_Command(CMD_SEND_LR_ADDR); 
//                        Earphone_Send_CloseCmd();
                    }
#endif
//                    else
//                    {
//                        /*读地址失败，不再重新送读地址指令，直接送关盖指令*/
//                        Earphone_Send_CloseCmd();
//                    }
                }
            }
        }
        else
        {
            // 有一边耳机不在盒，清计时器
            Earphone_charge_delay[EP_L] = 0;
            Earphone_charge_delay[EP_R] = 0;
        }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(Earphone_putin_f[EP_L])
        {
            Send_Open_or_Close_Lid_cmd(EP_L);
// #if 0//def CONFIG_ENABLE_CASEINFO_CMD
//             if(Earphone_caseinfo_delay[EP_L])
//             {
//                 Earphone_caseinfo_delay[EP_L]--;
//                 if(Earphone_caseinfo_delay[EP_L]==0)
//                 {
//                     if(Earphone_putin_f[1-EP_L]==0)
//                     {                   
//                         if(Hall_Status==OPEN_STATUS)                       
//                             ICP_UART_Command(CMD_SEND_L_OPEN); 
// 						else
// 							ICP_UART_Command(CMD_SEND_L_CLOSE);
//                     }
//                 }
//             }
// #endif
//             if(Earphone_hall_delay[EP_L])
//             {
//                 // OPEN/CLOSE                                    
//                 Earphone_hall_delay[EP_L]--;              
//                 if(Earphone_hall_delay[EP_L]==0)
//                 {                         
//                     if(Earphone_putin_f[1-EP_L]==0)
//                     {
//                         // 右耳不存在，单送左耳开、关盖指令
//                     	if(Hall_Status==OPEN_STATUS)            		               
//                         	ICP_UART_Command(CMD_SEND_L_OPEN);  	// 给左耳送open命令   
//                         else
//         					ICP_UART_Command(CMD_SEND_L_CLOSE);  	// 给左耳送close命令   
//                     }
//                 }         
//             }

            if(Earphone_pwroff_delay[EP_L])
            {               
                Earphone_pwroff_delay[EP_L]--;              
                if(Earphone_pwroff_delay[EP_L]==0)
                {                
                #ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
                	if(Earphone_L_ntc_pwroff==0 && Batterylow==0)
                		ICP_UART_LoopCommand(CMD_SEND_L_GET_NTC_FLAG,5);
					Earphone_L_ntc_pwroff = 0;
                	if(!Earphone_ntc_alarm)
				#endif
                	{
	                    if(icp_cmdtype != 0xff)
							Earphone_pwroff_delay[EP_L] = DELAY_PWROFF_COMMAND4;
						else 
	                    {
	                        ICP_UART_Command(CMD_SEND_L_PWROFF);  	// 给左耳送关机命令  
							Earphone_Lpwroff_flag = UART0_rx_succ;	// 设置左耳关机标志
						#if 0//def CASE_POGOPIN_OUT0V_ENABLE
							Pogopin_output_TrCom0V(0);
						#endif
						}
                	}
                }         
            }
            #ifdef ENABLE_BES_COMMAND_TO_EARPHONE
            Send_Reset_Command_after_CLoseLid(EP_L);
            // // 耳机入仓，关盖10秒给耳机送命令复位
            // if(Earphone_reset_delay[EP_L])
            // {
            //     Earphone_reset_delay[EP_L]--;
            //     if(Earphone_reset_delay[EP_L] == 0)
            //     {                                
            //         Send_BES_ResetCommand(OnlyCh1);   
            //         Earphone_hall_delay[EP_L]=DELAY_CLOSE_COMMAND2;  
            //     }
            // }
            #endif
        }     
        if(Earphone_putin_f[EP_R])
        {
            Send_Open_or_Close_Lid_cmd(EP_R);
// #if 0//def CONFIG_ENABLE_CASEINFO_CMD
//             if(Earphone_caseinfo_delay[EP_R])
//             {
//                 Earphone_caseinfo_delay[EP_R]--;
//                 if(Earphone_caseinfo_delay[EP_R]==0)
//                 {
//                 	if(Earphone_putin_f[1-EP_R]==0) 
//                 	{
//                     	if(Hall_Status==OPEN_STATUS)                   	                           
//                             ICP_UART_Command(CMD_SEND_R_OPEN); 
//                         else        
// 							ICP_UART_Command(CMD_SEND_R_CLOSE);       
//                     }
// 					else
// 					{
// 						if(Hall_Status==OPEN_STATUS)
//                     	   	ICP_UART_Command(CMD_SEND_LR_OPEN);  	
//                         else
//     					    ICP_UART_Command(CMD_SEND_LR_CLOSE);
// 					}
//                 }
//             }
// #endif
//             if(Earphone_hall_delay[EP_R])
//             {
//                 // OPEN/CLOSE                                      
//                 Earphone_hall_delay[EP_R]--;              
//                 if(Earphone_hall_delay[EP_R]==0)
//                 {                 
//                     if(Earphone_putin_f[1-EP_R]==0)
//                     {
//                         // 左耳不存在，单送右耳开/关盖指令
//                         if(Hall_Status==OPEN_STATUS)
//                     	    ICP_UART_Command(CMD_SEND_L_OPEN + EP_R);	// 给右耳送open命令 
//                         else
//     					    ICP_UART_Command(CMD_SEND_L_CLOSE + EP_R);  	// 给右耳送close命令    
//                     }
//                     else
//                     {
//                         // 左耳存在，左右耳同时送开/关盖指令
//                         if(Hall_Status==OPEN_STATUS)
//                     	    ICP_UART_Command(CMD_SEND_LR_OPEN);	// 给左右耳送open命令 
//                         else
//                         {
//     					    ICP_UART_Command(CMD_SEND_LR_CLOSE);  	// 给左右耳送close命令   					    
//     					    if(UART0_rx_succ 
// #ifdef ENABLE_BES_COMMAND_TO_EARPHONE								
// 								&& Earphone_reset_delay[EP_R]
// #endif
// 							)
//                             {
//                                 // 双耳发关盖命令成功后，接着送组队命令
//                                 Earphone_charge_delay[EP_L]=DELAY_PAIR_COMMAND2;
//                                 Earphone_charge_delay[EP_R]=DELAY_PAIR_COMMAND2;
//                             }
//                         }
//                     }
                    
//                 }        
//             }
            if(Earphone_pwroff_delay[EP_R])
            {               
                Earphone_pwroff_delay[EP_R]--;              
                if(Earphone_pwroff_delay[EP_R]==0)
                {                 
                #ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
                	if(Earphone_R_ntc_pwroff==0 && Batterylow==0)
                		ICP_UART_LoopCommand(CMD_SEND_R_GET_NTC_FLAG,5);
					Earphone_R_ntc_pwroff = 0;
                	if(!Earphone_ntc_alarm)
				#endif
                	{
	                	if(icp_cmdtype != 0xff)
							Earphone_pwroff_delay[EP_R] = DELAY_PWROFF_COMMAND4;
						else 
	                    {
	                        ICP_UART_Command(CMD_SEND_R_PWROFF);  	// 给右耳送关机命令                        
							Earphone_Rpwroff_flag = UART0_rx_succ;
						#if 0//def CASE_POGOPIN_OUT0V_ENABLE
							Pogopin_output_TrCom0V(1);
						#endif
						}
                	}
                }         
            }
            #ifdef ENABLE_BES_COMMAND_TO_EARPHONE
            // // 耳机入仓，关盖10秒给耳机送命令复位
            // if(Earphone_reset_delay[EP_R])
            // {
            //     Earphone_reset_delay[EP_R]--;
            //     if(Earphone_reset_delay[EP_R] == 0)
            //     {                                                 	 						
            //         Send_BES_ResetCommand(OnlyCh2);   
            //         Earphone_hall_delay[EP_R]=DELAY_CLOSE_COMMAND2;                       
            //     }
            // }
            Send_Reset_Command_after_CLoseLid(EP_R);
            #endif            
        }   
		       
    }
#endif
#endif	  
}

// 给耳机送充电盒信息
void Send_Caseinfo_to_Earphone(void)
{
	// 给耳机上传的电量有变化
	// 给耳机上传充电盒充电状态
    if(Hall_Status==OPEN_STATUS)
    {
        // 开盖情况下，充电盒电量等级有变化，给耳机上报电量信息
        if(icp_cmdtype==0xff)
        {
        	// 没有在重复命令，可以直接发信息命令
#if 0//def CONFIG_ENABLE_CASEINFO_CMD       
            if(Earphone_putin_f[EP_L])
                Earphone_caseinfo_delay[EP_L]=DELAY_CASEINFO_COMMAND2;
            if(Earphone_putin_f[EP_R])
                Earphone_caseinfo_delay[EP_R]=DELAY_CASEINFO_COMMAND2;
#else
			if(Earphone_putin_f[EP_L])
                Earphone_hall_delay[EP_L]=DELAY_CASEINFO_COMMAND2;
            if(Earphone_putin_f[EP_R])
                Earphone_hall_delay[EP_R]=DELAY_CASEINFO_COMMAND2;	
#endif
            //printf("send_info\n");
        }
		
    }

}


#if 0//def ENABLE_EAR_CHARGE_LOOP
void Earphone_LoopStop_OnOff(uint8_t lrsw,uint8_t bonoff)
{
    if(lrsw == 0)
    {
        Earphone_L_LoopStopf = bonoff;
        Earphone_L_LoopStoptime = 0;
        Earphone_L_LoopStopst = 0;
        Earphone_L_LoopStopcnt = 0;     
    }
    else
    {
        Earphone_R_LoopStopf = bonoff;
        Earphone_R_LoopStoptime = 0;
        Earphone_R_LoopStopst = 0;
        Earphone_R_LoopStopcnt = 0; 
    }
}
#endif



/**************************** end of file *********************************************/
