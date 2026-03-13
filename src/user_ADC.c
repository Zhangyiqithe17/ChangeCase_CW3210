
#include "user_ADC.h"

uint16_t valueAdc;
volatile uint8_t gFlagIrq;
float MCU_VDD = 0.0f;
uint16_t BGR_1_2V_value;

/// @brief NTC
uint16_t NTC_ADC_Value;
uint16_t Ntc_Res_Value;
float NTC_Resistor;

float BatteryValue;    // 电池电压值
uint16_t BatteryVoltage;	// 电池电压ADC值
uint8_t BatteryPrecent;		// 电池剩余百分比
uint8_t sy8805_st_bVOL_Loadon;// VOL 负载存在状态
uint8_t sy8805_st_bVOR_Loadon;// VOR 负载存在状态
uint16_t BatteryPrecent2;
uint8_t BatteryOffsetVol;		// 插外电充电时，电池电压的虚高电压值
uint8_t Ntc_big_current_flag = 1; // 根据温度，充电盒设置全电流充电标志
const uint8_t battery_discharge_voltab[VOLTAB_MAX]={
114,//1%
78,//2%
56,//3%
40,//4%
24,//5%
14,//6%
9,//7%
8,//8%
5,//9%
4,//10%

5,//11%
6,//12%
9,//13%
8,//14%
7,//15%
7,//16%
6,//17%
7,//18%
5,//19%
5,//20%

4,//21%
4,//22%
4,//23%
4,//24%
2,//25%
3,//26%
4,//27%
2,//28%
3,//29%
2,//30%

3,//31%
3,//32%
3,//33%
3,//34%
3,//35%
3,//36%
5,//37%
3,//38%
4,//39%
4,//40%

4,//41%
5,//42%
3,//43%
5,//44%
5,//45%
5,//46%
5,//47%
5,//48%
6,//49%
5,//50%

5,//51%
6,//52%
6,//53%
6,//54%
6,//55%
8,//56%
8,//57%
8,//58%
8,//59%
8,//60%

8,//61%
8,//62%
8,//63%
8,//64%
7,//65%
9,//66%
9,//67%
10,//68%
11,//69%
14,//70%

15,//71%
12,//72%
10,//73%
9,//74%
9,//75%
9,//76%
10,//77%
10,//78%
11,//79%
10,//80%

10,//81%
10,//82%
10,//83%
11,//84%
12,//85%
10,//86%
12,//87%
10,//88%
10,//89%
11,//90%

11,//91%
11,//92%
11,//93%
14,//94%
12,//95%
12,//96%
13,//97%
15,//98%
34,//99%
};
uint16_t Get_ADC_Value(void)
{
    return valueAdc;
}

float Get_MCU_VDD(void)
{
    return MCU_VDD;
}

// void ADC_VDD_Configuartion(void)//VDD 单通道采样
// {
//     ADC_InitTypeDef ADC_InitStructure = {0};
// #if 1
    
//     __SYSCTRL_ADC_CLK_ENABLE();	
    
//     ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;                 // ADCCLK = PCLK/8 = 1MHz
//     ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;    // 单次采样
//     ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to0;     // 单通道
//     ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
//     ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
//     ADC_Init(&ADC_InitStructure);
	
// 	CW_ADC->CR_f.BGREN = 1;//使能BGR1.2V ，内部BGR的启动时间大约为30μs
//     SysTickDelay(2);
//     ADC_ClearITPendingAll();

// #if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
//     ADC_ITConfig(ADC_IT_EOC, ENABLE);  
//     NVIC_EnableIRQ(ADC_IRQn);
// #endif

//     //ADC使能
//     ADC_Enable();
//     ADC_SoftwareStartConvCmd(ENABLE);
// #endif
// }


//////////////
void ADC_Init_Configuartion(void)
{
     ADC_InitTypeDef ADC_InitStructure = {0};
    __SYSCTRL_ADC_CLK_ENABLE();
    
    PB03_ANALOG_ENABLE();
	PB05_ANALOG_ENABLE();//NTC
    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;// ADCCLK = PCLK/8 = 1MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;// 单次采样
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to1; // 双通道
    // ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to0; // 单通道

    // ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputTs;
    // ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime166Clk; 

    // ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
    // ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputCH10;
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime9Clk;

	ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputCH12;//NTC
    ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime9Clk;
    
    ADC_Init(&ADC_InitStructure);

    // CW_ADC->CR_f.BGREN = 0;//关闭使能BGR1.2V
    // SysTickDelay(2);
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
    ADC_ITConfig(ADC_IT_EOC, ENABLE);  
    NVIC_EnableIRQ(ADC_IRQn);
#endif
    // ADC_SetTs(ADC_TsEnable);    
    // SysTickDelay(2);
    ADC_ClearITPendingAll();//清除中断状态
    
    ADC_Enable();//ADC使能
    ADC_SoftwareStartConvCmd(ENABLE);
}

//////////////


//////////////
void ADC_VDD_Detection(void)
{
    ADC_SoftwareStartConvCmd(DISABLE);
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_POLLING)  
            while (!(CW_ADC->ISR & ADC_ISR_EOC_Msk));
            CW_ADC->ISR & ADC_ISR_EOC_Msk
            ADC_ClearITPendingBit(ADC_IT_EOC);
            valueAdc = ADC_GetConversionValue(0);
            BGR_1_2V_value = *((uint16_t*)	0x001007D2);
            MCU_VDD = (4095 * BGR_1_2V_value * 0.001f )/ valueAdc;
#ifndef SGL_CONTINUOUS_MODE_EN
            ADC_SoftwareStartConvCmd(ENABLE); //启动下一次ADC转换
#endif     
           
               
#endif
            
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
            if (gFlagIrq & ADC_ISR_EOC_Msk)
            {
                valueAdc = ADC_GetConversionValue(0);
                BGR_1_2V_value = *((uint16_t*)	0x001007D2);//获取MUC的BGR1.2V的精确值，单位mV
                MCU_VDD = (4.095f * BGR_1_2V_value)/ valueAdc; //
                gFlagIrq = 0;
#ifndef SGL_CONTINUOUS_MODE_EN            
                ADC_SoftwareStartConvCmd(ENABLE); //启动下一次ADC转换
#endif
            }
#endif
    ADC_SoftwareStartConvCmd(ENABLE);
}
//////////////

void ADC_TEMP_Detection(uint16_t* valueAdc)
{
    ADC_SoftwareStartConvCmd(DISABLE);         
    ADC_GetSqr1Result(valueAdc);
    ADC_SoftwareStartConvCmd(ENABLE);
}

uint16_t ADC_Get_FlagStatus(uint8_t CH_num)
{
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_POLLING)  
        while (!(CW_ADC->ISR & ADC_ISR_EOC_Msk));
        ADC_ClearITPendingBit(ADC_IT_EOC);
        valueAdc = ADC_GetConversionValue(CH_num);//0       
#endif
        
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
        if (gFlagIrq & ADC_ISR_EOC_Msk)
        {
            valueAdc = ADC_GetConversionValue(CH_num);
            gFlagIrq = 0;
        }
#endif
    ADC_SoftwareStartConvCmd(ENABLE);
    return valueAdc;
}

uint16_t ADC_Get_NTC_ADC(void)//捕获CH1
{
	
#if 0 
	uint16_t* ADC_NTC_Result;
	// ADC_SoftwareStartConvCmd(DISABLE);
	if (gFlagIrq & ADC_ISR_EOC_Msk)
	{
		ADC_GetSqr1Result(ADC_NTC_Result);
		gFlagIrq = 0;
	}
	ADC_SoftwareStartConvCmd(ENABLE);
	if(ADC_NTC_Result == NULL)
		return 0;
	return ((*ADC_NTC_Result) & 0x3ff);
#else
	uint16_t ADC_NTC_Result;
	// ADC_GetSqr1Result(ADC_NTC_Result);
	ADC_NTC_Result = ADC_GetConversionValue(1);
	return ADC_NTC_Result;
#endif
	
}


/************************************************
;  *    @函数名            : ADC_Get_Value
;  *    @说明              : AD采集
;  *    @输入参数          : CH
;  *    @返回参数          :
;  ***********************************************/
uint16_t ADC_Get_Value(uint8_t CH)
{
  	uint8_t channel = 0;
  	uint32_t tmpBuff = 0;
  	uint16_t AdcMAX = 0;
  	uint16_t AdcMIN = 0xffff;
  	uint16_t temp_value = 0;
	uint8_t CH_num = 0;
  	// ADC_ADCHS(CH);                  //通道选择
	// switch(CH){
	// 	case xSen_VBAT:
	// 	case xSen_IVOL:
	// 	case xSen_IVOR:
	// 		CH_num = 0;
	// 		break;
	// 	default:
	// 		break;

	// }
  	for (channel = 0; channel < 20; channel++)
  	{
		if(CH == 0)
    		temp_value = ADC_Get_FlagStatus(CH);
		else if(CH == 1)
			temp_value = ADC_Get_NTC_ADC();

    	if (channel < 2)
        	continue;                 //丢弃前两次采样值
    	if (temp_value > AdcMAX)
        	AdcMAX = temp_value;      //最大
    	if (temp_value < AdcMIN)
        	AdcMIN = temp_value;      //最小
    	tmpBuff += temp_value;
  	}
  	tmpBuff -= AdcMAX;              //去掉一个最大
  	tmpBuff -= AdcMIN;              //去掉一个最小
  	temp_value = (tmpBuff >> 4);    //除以16,取平均值
  	return temp_value;
}

#define MAX_NUM     36
const uint16_t cur_tab2[MAX_NUM][2]={
{1800,150},{1750,145},{1700,140},{1650,135},{1600,135},{1550,130},
{1500,125},{1450,120},{1400,115},{1350,110},{1300,105},{1250,100},
{1200,95}, {1150,90}, {1100,90}, {1050,90}, {1000,85}, {950,80},
{900,80},  {850,75},  {800,70},  {750,65},  {700,60},  {650,55},
{600,50},  {550,45},  {500,40},  {450,35},  {400,30},  {350,25},
{300,20},  {250,15},  {200,10},  {150,5},   {100,2},   {50,0},
};

uint16_t Get_NTC_Value(void)
{
	uint16_t ADC_R100;
	NTC_ADC_Value = ADC_Get_NTC_ADC();
	ADC_R100 = 4096-NTC_ADC_Value;
	NTC_Resistor = 100.0*NTC_ADC_Value/ADC_R100;
	Ntc_Res_Value = (int)(NTC_Resistor*100);
	return Ntc_Res_Value;
}

void Auto_Compensate_batvoltage(uint16_t CurrentADC)
{
    uint8_t i;

    for(i=0;i<MAX_NUM;i++)
    {
		// 给耳机正常充电过程中的电压补偿
        if(CurrentADC>=cur_tab2[i][0])
        {
            BatteryValue += (uint16_t)cur_tab2[i][1];
            break;
        }
    }
    if(BatteryValue>FULL_BATTERY_VOL)
        BatteryValue=FULL_BATTERY_VOL;
}

void Get_Battery_Percent(void)
{
	uint32_t mm;
	uint8_t i;
	uint16_t comp_bValue = 3278;
    uint16_t AD_V;
    float BatteryValue_fl;
	BatteryVoltage = SY8805_GetSenseADC(xSen_VBAT);//xSen_VBAT
    AD_V = SY8805_GetSenseADC(xSen_VBAT);
    // BatteryValue_fl = AD_V/512.0*750.0;
    // BatteryValue = (int)BatteryValue_fl;
    BatteryValue = AD_V/512.0*750.0;
// 	// 以下算法误差小（0mV~15mV)
// 	if(BatteryVoltage>=LOW_BATTERY_ADC)
// 	{
// 		mm = ((uint32_t)(BatteryVoltage-LOW_BATTERY_ADC))*((uint32_t)1000);
//         BatteryPrecent2 = mm/((uint32_t)(FULL_BATTERY_ADC-LOW_BATTERY_ADC));
// 		if(BatteryPrecent2>1000)
// 		{
// 			BatteryPrecent2 = 1000;
// 		}	
// 		BatteryPrecent = BatteryPrecent2/10;
// 	}
// 	else
// 	{
// 		BatteryPrecent = 0;        
// 	}
// 	//-------------------------------------------------------
// #if defined(CASE_BAT4_45V_ENABLE)
// 	//BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*125/10);// 100%是1250mV，1%=12.5mV
// 	//BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent*25)>>1);
// 	BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent2*5)>>2);
// #elif defined(CASE_BAT4_4V_ENABLE)  
//     BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*12);// 100%是1200mV，1%=12mV
// #elif defined(CASE_BAT4_35V_ENABLE)
//     //BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*115/10);// 100%是1150mV，1%=11.5mV
//     BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent*23)>>1);// 100%是1150mV，1%=11.5mV
// #else
//     //BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*10);// 100%是1000mV，1%=10mV
//     BatteryValue = LOW_BATTERY_VOL+BatteryPrecent2;
// #endif
    //-------------------------------------------------------
    if(USBstatus)
	{
        {    
			// 充电时，根据1108反馈的充电状态，减掉虚高的电压     
			if(sy8805_st_bChipStat <= SY8805_ChipStat_ChgTC
				|| sy8805_st_bChipStat == SY8805_ChipStat_ChgEnd)
			{
				// 电流小，不考虑电池虚压
				BatteryOffsetVol = 0;
			}
			else if(sy8805_st_bChipStat == SY8805_ChipStat_ChgCC)
			{
				// 恒流充电，电流固定，电池虚压也是固定的
				// VIN电压输入小于VDPM电压，暂时这么处理
				// 芯片温度过高，暂时这么处理
				if(Ntc_big_current_flag)
					BatteryOffsetVol = FULL_VIRTUAL_VOL1;
				else
					BatteryOffsetVol = HALF_VIRTUAL_VOL1;
			}
			else //if(sy8805_st_bChipStat == SY8805_ChipStat_ChgCV)
			{
				// 恒压充电，电流逐渐变小，电池虚压也是逐渐变小
				// 这要显示准确的电池电压，很难，暂时未想好怎么写
				BatteryOffsetVol = 0;
			}
			if(SY8805_Vin_Charging())
			{
				BatteryValue -= BatteryOffsetVol;
			}
			#if 1
			for(i=0;i<VOLTAB_MAX;i++)
			{	
				comp_bValue += battery_discharge_voltab[i];			
				if(BatteryValue<=comp_bValue)
				{
					BatteryPrecent = i+1;
					break;
				}
			}
			#else
			BatteryPrecent = (BatteryValue - LOW_BATTERY_VOL)/10;
			if(BatteryPrecent>100)
				BatteryPrecent=100;
			#endif
               
        }
    }
    else
    { 
		//if(Earphone_Current[EP_L] || Earphone_Current[EP_R] || Earphone_Current[EP_B])
		{
            //此处放电需计算左右耳电流
			// Auto_Compensate_batvoltage(Earphone_Current_ADC[EP_L]+Earphone_Current_ADC[EP_R]); 
			#if 1
			for(i=0;i<VOLTAB_MAX;i++)
			{
				comp_bValue += battery_discharge_voltab[i];
				if(BatteryValue<=comp_bValue)
				{
					BatteryPrecent = i+1;
					break;
				}
			}
			#else
			BatteryPrecent = (BatteryValue - LOW_BATTERY_VOL)/10;
			if(BatteryPrecent>100)
				BatteryPrecent=100;
			#endif
		}
    }
	//-------------------------------------------------------	
}

/**************************************************************************************
* FunctionName	 : Task_Read_AD()
* Description	 : read charging current and battery voltage
* EntryParameter : None
* ReturnValue	 : None
**************************************************************************************/
void Task_Read_AD(void)
{
    static uint8_t ReadChannel;
#if 1	

	/*
	该任务20ms执行一次，所以每个case函数执行时间间隔是60ms
	*/
	ReadChannel++;
	if(ReadChannel>3)
	{
		ReadChannel=0;
	}
	
	switch(ReadChannel)
	{
	case 0: // 检测L/R耳机的充电电流
		Earphone_Current[EP_L] = 0;	   
        if((Earphone_putin_f[EP_L] && Earphone_L_Stopf==0))
	    {
	        // 检测左耳电流       
	        Earphone_Current_ADC[EP_L] = SY8805_GetSenseADC(xSen_IVOL);  
            if(Earphone_Current_ADC[EP_L] != 0) 
                Earphone_Current[EP_L] = Earphone_Current_ADC[EP_L]*375.0/2048;  
            else
                Earphone_Current[EP_L] = 0;           
        }
		break;
    case 1:
        Earphone_Current[EP_R] = 0;
        if((Earphone_putin_f[EP_R] && Earphone_R_Stopf==0))
	    {
	        // 检测右耳电流       
	        Earphone_Current_ADC[EP_R] = SY8805_GetSenseADC(xSen_IVOR);	 
            if(Earphone_Current_ADC[EP_R] != 0) 
                Earphone_Current[EP_R] = Earphone_Current_ADC[EP_R]*375.0/2048; 
            else
                Earphone_Current[EP_R] = 0;           	        
        }
        break;
	case 2:
		// Battery_Scan();
        Get_Battery_Percent();
		//-------------------------------------------------------
		// 当插入USB充电时，判断满电
		// 放入耳机充电或开关盖时，判断耳机低电和关机
		if(USBstatus)
		{
			// 插入USB充电，判断电池盒电池是否充满
			Batterylow = 0; 	// 清充电盒电池低电标志
			Batterylowcnt = 0;
			Batterypoweroff = 0;// 清充电盒低电关机标志
			Batterypoweroffcnt = 0;
			//BatterypoweroffDelay = 0;
          
			//if(SY8805_Vin_Chargefull() || Batterychargetimer>=14400)   //  Charge Full
			if(SY8805_Vin_Chargefull())
			{
				//Batteryidlecnt = 0;
				Batteryfullcnt ++;
				if(Batteryfullcnt >= BATTERY_FULL_COUNTER_MAX)  //  CHARGE_FULL_PIN持续3sec高电平
				{
					Batteryfullcnt = 0;
                    if(Batteryfull==0)
                    {
						Batteryfull = 1;	// 设置电池满电标志			
					    SleepTimer=DELAY_TO_SLEEP;// 为了送电量信息给耳机留时间
                    }
				}
			}
			else
			{		
				Batteryfullcnt = 0;         
			}		 
		}
		else//无usb in
		{
			Batteryfull = 0;
			Batteryfullcnt = 0;
			//Batteryidlecnt = 0;           
			
			// 未插入USB充电，判断电池盒电池低电和低电关机
			/*
			1. 无耳机在盒，低电电压3.55V(35%)以下
			2. 双耳在盒，低电电压3.45V(25%)以下（耳机充电会拉低电池电压，双耳最大充电电流140mA左右）
			3. 单耳在盒，低电电压3.50V(30%)以下（单耳充电会拉低电池电压，单耳最大充电电流70mA左右）
            */
            #if 1
				if((BatteryPrecent<=5 && Earphone_putin_f[EP_L]==0 && Earphone_putin_f[EP_R]==0)
                	|| (BatteryPrecent<=15 && Earphone_putin_f[EP_L]==1 && Earphone_putin_f[EP_R]==1)
                	|| (BatteryPrecent<=10 && (Earphone_putin_f[EP_L]==1 || Earphone_putin_f[EP_R]==1)))
            #else
				if(BatteryPrecent<=5)
            #endif
			{
			    if(Batterylow==0)
                {         
    				Batterylowcnt++;
    				if(Batterylowcnt>BATTERY_LOW_COUNTER_MAX)   //	持续9sec保持低电电压
    				{
    					Batterylowcnt=0;  	
                        Batterylow=1;		// 设置充电盒电池低电标志	  
                        // EEPROM_Store(); 	// store Batterylow
    				}
                }
			}
            else
            {
                Batterylowcnt=0;
            }
            //----------------------------------------------------------
            //低电关机
            if((BatteryPrecent<5) && Batterylow && (BatteryValue < 3200))
			{
				Batterypoweroffcnt++;
				if(Batterypoweroffcnt>BATTERY_PWROFF_COUNTER_MAX)   //	持续9sec保持关机电压
				{
					
					Batterypoweroffcnt=0; 
					Batterypoweroff=1;	// 设置充电盒电池低电关机标志		
					//BatterypoweroffDelay = 0;
					// 给耳机送关机指令
					BatteryEarPrecent = 0;
					if(Hall_Status==CLOSE_STATUS)
                    {               
    					if(Earphone_putin_f[EP_L])
                        {                               
                            // 给左耳送关机命令
                            //ICP_Write(ICP1108_CHN1_CON1,Chnx_det_cfg);
							//delay_1ms(100);
                            ICP_UART_LoopCommand(CMD_SEND_L_PWROFF,3);
                        }
                        if(Earphone_putin_f[EP_R])
                        {    
                            // 给右耳送关机命令
                            //ICP_Write(ICP1108_CHN2_CON1,Chnx_det_cfg);
							//delay_1ms(100);
                            ICP_UART_LoopCommand(CMD_SEND_R_PWROFF,3);
                        }         
                    }
					else
					{
						if(Earphone_putin_f[EP_L])
                        {  
							ICP_UART_LoopCommand(CMD_SEND_L_OPEN,3);
						}
						if(Earphone_putin_f[EP_R])
                        { 
                        	ICP_UART_LoopCommand(CMD_SEND_R_OPEN,3);
						}
					}
					// Task_Sleep_Process();
				}
			}
			else
			{				
                Batterypoweroffcnt = 0;
			}
		}
		//------------------------------------------------------
		break;
	case 3:
		Get_NTC_Value();
#if 0//是否使能NTC检测
		{
		#if 1
			Get_NTC_Value();	          
		#else
            Ntc_Res_Value = 8500;
			// Ntc_Res_Value = 16300;//4400
        #endif
		#if 1
			if(USBstatus==1)// USB充电才有效
			{
				// 小于15度，电流减半
				if(Ntc_Res_Value>CASE_NTC_15DEG_TH
					#ifdef CONFIG_BAT_NTC_TEST
					|| (ntc_test_flag&0x04)
					#endif
					&& (Ntc_15Under_cnt < NTC_15DU_COUNTER_MAX)
					&& (Ntc_Res_Value < CASE_NTC_LDEG_TH)//大于0度
					&& (chargetype != CASE_HALF_CHARGE)
					)
	            {    
	                Ntc_15Under_cnt++;
	                if(Ntc_15Under_cnt==NTC_15DU_COUNTER_MAX)
	                {
	                    // Ntc_15Under_cnt = 0;
	                    // if(Ntc_big_current_flag)
	                    {
	                        // Ntc_big_current_flag = 0;  
							// SY8805_Case_Charge_Setting(CASE_HALF_CHARGE);
							chargetype = CASE_HALF_CHARGE;
							printf("#1 ");
	                    }
	                }          
	            }
	            else
	            {
	                Ntc_15Under_cnt = 0;
	            }
				// 大于16度，电流恢复
				if(Ntc_Res_Value<CASE_NTC_16DEG_TH 
					#ifdef CONFIG_BAT_NTC_TEST
					&& (ntc_test_flag&0x04)==0
					#endif
					&& (Ntc_15Over_cnt < NTC_15DU_COUNTER_MAX)
					&& (Ntc_Res_Value > CASE_NTC_HDEG_TH)//小于41度
					&& (chargetype != CASE_FULL_CHARGE)
					)
	            {    
	                Ntc_15Over_cnt++;
	                if(Ntc_15Over_cnt==NTC_15DU_COUNTER_MAX)
	                {
	                    // Ntc_15Over_cnt = 0;
	                    // if(Ntc_big_current_flag == 0)
						// if(chargetype != CASE_FULL_CHARGE)
	                    {
	                        // Ntc_big_current_flag = 1;   
							// SY8805_Case_Charge_Setting(CASE_FULL_CHARGE);
							chargetype = CASE_FULL_CHARGE;
							printf("#2 ");
	                    }
	                }
				}
				else
	            {
	                Ntc_15Over_cnt = 0;
	            }
			}		
		#endif
			//====================================
			// 以下是充电盒充电NTC检测和保护处理
			//====================================
			if(Ntc_Protectf == 0 && USBstatus.status==1)
			{
	            // 2度以下，43度以上     
	            if((Ntc_Res_Value>=CASE_NTC_LDEG_TH) || (Ntc_Res_Value<=CASE_NTC_HDEG_TH)
					#ifdef CONFIG_BAT_NTC_TEST	
					||(ntc_test_flag&0x01)
					#endif
					)      
	            {					
					Ntc_Protect_cnt++;
					if(Ntc_Protect_cnt>= NTC_PROTECT_COUNTER_MAX)	// 大约持续3秒
					{
						Ntc_Protect_cnt = 0;
						
						//if(Ntc_Protectf == 0)
						{
							Ntc_Protectf = 1;
	                        Ntc_Protect_Timer = CASE_NTC_PROTECT_TIMOUT;
	                   
	                        if(DisplayStatus == STATUS_USB_PLUGIN)
	                        {
	                            // NTC出错，取消充电灯显示
	                            //DisplayStatus = STATUS_IDLE;
	                            DisplayTimer = 0;
	                            //charge_led_st = 0;
	                            //sy8805_st[SY8805_DEV0].bits.bchgerror = 0;  
	                        }
#ifdef ENABLE_CASE_NTC_DISPLAY
	                        DisplayStatus = STATUS_NTC_PROTECT;
	                        DisplayTimer = 0xff;    						
#endif    
							printf("stop cc");
							// 阻止对充电盒电池充电			                        
	                        // SY8805_ChargeEn(SY8805_DEV0, ClrBit);
							// SY8805_Case_Charge_Setting(CASE_MIN_CHARGE);//CASE_CLOSE_CHARGE
							chargetype = CASE_MIN_CHARGE;
	                        EEPROM_Store(); // store Ntc_Protectf                         
	                        // 即使NTC出错，若无充电状态，延时20秒进入休眠
	                        SleepTimer=DELAY_TO_SLEEP;
							//printf("ntc_pro\n");
						}
					}
				}
	            else
	            {
	                Ntc_Protect_cnt = 0;
	            }
			}
			else
			{
				// 4度到40度 
	            if((Ntc_Res_Value>=CASE_NOR_HDEG_TH) && (Ntc_Res_Value<=CASE_NOR_LDEG_TH) 
					#ifdef CONFIG_BAT_NTC_TEST  	
					&& (ntc_test_flag&0x01)==0
					#endif
					)
				{				
					Ntc_Normal_cnt++;
					if(Ntc_Normal_cnt>=NTC_NORMAL_COUNTER_MAX)	// 大约持续3秒
					{
						Ntc_Normal_cnt = 0;

						//if(Ntc_Protectf == 1)
						{
							Ntc_Protectf = 0;
	                        Ntc_Protect_Timer = 0;

	                        DisplayTimer = 0;// 关闭NTC显示,Task_Display_Led程序中回到充电显示
	                        //if(USBstatus.status)
	                        //{
	                        //    // NTC正常，USB正插着，恢复呼吸灯显示
	                        //    DisplayStatus = STATUS_USB_PLUGIN;
							//    DisplayTimer = 0xff;
	                        //    charge_led_st = 0;
	                        //}
	                        LED_USBCharge_Display();
	                        SleepTimer=DELAY_TO_SLEEP;                    
							
							// 放开对充电盒电池充电
							SY8805_ChargeEn(SY8805_DEV0, SetBit);
	                        EEPROM_Store(); // clear Ntc_Protectf   
	                        //printf("ntc_nor\n");
						}
					}
				}
	            else
	            {
	                Ntc_Normal_cnt = 0;
	            }
			}
			//====================================
			// 以下是充电盒放电NTC检测和保护处理
			//====================================
			if(Earphone_Ntc_Protectf == 0)
			{
	            // -17度以下，57度以上          
	            if((Ntc_Res_Value>=EAR_NTC_LDEG_TH) || (Ntc_Res_Value<=EAR_NTC_HDEG_TH)
					#ifdef CONFIG_BAT_NTC_TEST
					||(ntc_test_flag&0x02)
					#endif
					)
				{				
					Earphone_Ntc_Protect_cnt++;
					if(Earphone_Ntc_Protect_cnt>= NTC_PROTECT_COUNTER_MAX)	// 大约持续3秒
					{
						Earphone_Ntc_Protect_cnt = 0;	
						
						//if(Earphone_Ntc_Protectf == 0)
						{
							Earphone_Ntc_Protectf = 1;
							Earphone_Ntc_Protect_Timer = CASE_NTC_PROTECT_TIMOUT;
							
	                        Earphone_NTC_Protect();
							if(Hall_Status==CLOSE_STATUS)
							{
								// 实际用耳机测试，0到45度之外耳机会先NTC保护停止充电，退出效率充了。
								// 如果客户用假负载测试，需要做以下处理；							
								// 关闭效率充20230322
								#if 0//def CASE_EfficeCharge_TO_EAR_ENABLE
								ICP1108_EfficeChargeInit();
								#endif
								#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
								if(Earphone_L_recharge)
									Earphone_pwroff_delay[EP_L] = Earphone_reset_delay[EP_R]+DELAY_PWROFF_COMMAND;
								if(Earphone_R_recharge)
									Earphone_pwroff_delay[EP_R] = Earphone_reset_delay[EP_R]+DELAY_PWROFF_COMMAND;
								#else
								if(Earphone_L_recharge)
									Earphone_pwroff_delay[EP_L] = DELAY_PWROFF_COMMAND;
								if(Earphone_R_recharge)
									Earphone_pwroff_delay[EP_R] = DELAY_PWROFF_COMMAND;
								#endif
							}
	                        // 即使NTC出错，若无充电状态，延时20秒进入休眠
	                        SleepTimer=DELAY_TO_SLEEP2;
	                    }
	                }
	            }
	            else
	            {
	                Earphone_Ntc_Protect_cnt = 0;
	            }
			}
			else
			{
            	// -14度到54度     
            	if(Ntc_Res_Value>=EAR_NOR_HDEG_TH && Ntc_Res_Value<=EAR_NOR_LDEG_TH 
				#ifdef CONFIG_BAT_NTC_TEST 
				&& (ntc_test_flag&0x02)==0
				#endif
				)
				{              
					Earphone_Ntc_Normal_cnt++;
					if(Earphone_Ntc_Normal_cnt>=NTC_NORMAL_COUNTER_MAX)	// 大约持续3秒
					{
						Earphone_Ntc_Normal_cnt = 0;         
						
	                    //if(Earphone_Ntc_Protectf == 1)
	    				{
	    					Earphone_Ntc_Protectf = 0;
							Earphone_Ntc_Protect_Timer = 0;

	                        if(Earphone_putin_f[EP_R] == 1 && Earphone_R_recharge == 1)
	                        {
	                            // NTC恢复，右耳需要复充                                                     
	                            //重新入仓处理
	                            Earphone_In_Deal(1, 1);// NTC恢复
	                           	//if(Hall_Status==CLOSE_STATUS)
	                            	Earphone_hall_delay[EP_R] = DELAY_CLOSE_COMMAND1;
	                        }
	                        if(Earphone_putin_f[EP_L] == 1 && Earphone_L_recharge == 1)
	                        {
	                            // NTC恢复，左耳需要复充                                                      
	                            // 重新入仓处理    
	                            Earphone_In_Deal(0, 1);// NTC恢复
	                            //if(Hall_Status==CLOSE_STATUS)
	                            	Earphone_hall_delay[EP_L] = DELAY_CLOSE_COMMAND1;
	                        } 
	                        SleepTimer=DELAY_TO_SLEEP;
	                    }
	                }
	            }
            	else
            	{
                	Earphone_Ntc_Normal_cnt = 0;
            	}
			}
		}
#endif
		break;
	default:
		break;
	}
#endif
}