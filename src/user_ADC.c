
#include "user_ADC.h"

uint16_t valueAdc;
volatile uint8_t gFlagIrq;
float MCU_VDD = 0.0f;
uint16_t BGR_1_2V_value;

uint16_t BatteryValue;    // 电池电压值
uint16_t BatteryVoltage;	// 电池电压ADC值
float BV_fValue;
float EPL_fValue;
float EPR_fValue;
uint8_t BatteryPrecent;		// 电池剩余百分比
uint16_t BatteryPrecent2;
uint8_t BatteryOffsetVol;		// 插外电充电时，电池电压的虚高电压值
uint8_t Ntc_big_current_flag = 1; // 根据温度，充电盒设置全电流充电标志
const uint8_t battery_discharge_voltab[VOLTAB_MAX]={
40,//1%
45,//2%
31,//3%
33,//4%
28,//5%
15,//6%
9,//7%
7,//8%
7,//9%
7,//10%

10,//11%
10,//12%
8,//13%
8,//14%
8,//15%
7,//16%
8,//17%
6,//18%
5,//19%
5,//20%

4,//21%
4,//22%
4,//23%
4,//24%
3,//25%
3,//26%
3,//27%
4,//28%
4,//29%
3,//30%

4,//31%
5,//32%
5,//33%
4,//34%
4,//35%
4,//36%
5,//37%
6,//38%
5,//39%
5,//40%

5,//41%
5,//42%
7,//43%
6,//44%
6,//45%
5,//46%
6,//47%
7,//48%
7,//49%
8,//50%

6,//51%
8,//52%
8,//53%
10,//54%
8,//55%
8,//56%
9,//57%
10,//58%
11,//59%
11,//60%

9,//61%
11,//62%
11,//63%
12,//64%
11,//65%
10,//66%
11,//67%
10,//68%
12,//69%
13,//70%

10,//71%
12,//72%
12,//73%
11,//74%
13,//75%
11,//76%
13,//77%
12,//78%
11,//79%
10,//80%

10,//81%
10,//82%
9,//83%
9,//84%
9,//85%
9,//86%
9,//87%
9,//88%
10,//89%
8,//90%

7,//91%
7,//92%
7,//93%
7,//94%
7,//95%
7,//96%
7,//97%
7,//98%
6,//99%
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
    
    // PA00_ANALOG_ENABLE();
    // PA01_ANALOG_ENABLE();
    PB03_ANALOG_ENABLE();

    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;// ADCCLK = PCLK/8 = 1MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;// 单次采样
    // ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to1; // 双通道
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to0; // 双通道

    // ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputTs;
    // ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime166Clk; 

    // ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
    // ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputCH10;
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime9Clk;
    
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

uint16_t ADC_Get_FlagStatus(void)
{
    // uint16_t temp;//XSEN_PIN
    // ADC_SoftwareStartConvCmd(DISABLE);
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_POLLING)  
        while (!(CW_ADC->ISR & ADC_ISR_EOC_Msk));
        ADC_ClearITPendingBit(ADC_IT_EOC);
        valueAdc = ADC_GetConversionValue(0);
// #ifndef SGL_CONTINUOUS_MODE_EN
//         ADC_SoftwareStartConvCmd(ENABLE); //启动下一次ADC转换
// #endif        
#endif
        
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
        if (gFlagIrq & ADC_ISR_EOC_Msk)
        {
            valueAdc = ADC_GetConversionValue(0);
            gFlagIrq = 0;
// #ifndef SGL_CONTINUOUS_MODE_EN            
//             ADC_SoftwareStartConvCmd(ENABLE); //启动下一次ADC转换
// #endif
        }
#endif
    ADC_SoftwareStartConvCmd(ENABLE);
    return valueAdc;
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
  	// ADC_ADCHS(CH);                  //通道选择
  	for (channel = 0; channel < 20; channel++)
  	{
    	temp_value = ADC_Get_FlagStatus();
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


void Get_Battery_Percent(void)
{
	uint32_t mm;
	uint8_t i;
	uint16_t comp_bValue = 3200;
 
	BatteryVoltage = SY8805_GetSenseADC(xSen_VBAT);//xSen_VBAT
    BV_fValue = BatteryVoltage/750*512;
	// 以下算法误差小（0mV~15mV)
	if(BatteryVoltage>=LOW_BATTERY_ADC)
	{
		mm = ((uint32_t)(BatteryVoltage-LOW_BATTERY_ADC))*((uint32_t)1000);
        BatteryPrecent2 = mm/((uint32_t)(FULL_BATTERY_ADC-LOW_BATTERY_ADC));
		if(BatteryPrecent2>1000)
		{
			BatteryPrecent2 = 1000;
		}	
		BatteryPrecent = BatteryPrecent2/10;
	}
	else
	{
		BatteryPrecent = 0;        
	}
	//-------------------------------------------------------
#if defined(CASE_BAT4_45V_ENABLE)
	//BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*125/10);// 100%是1250mV，1%=12.5mV
	//BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent*25)>>1);
	BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent2*5)>>2);
#elif defined(CASE_BAT4_4V_ENABLE)  
    BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*12);// 100%是1200mV，1%=12mV
#elif defined(CASE_BAT4_35V_ENABLE)
    //BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*115/10);// 100%是1150mV，1%=11.5mV
    BatteryValue = LOW_BATTERY_VOL+((BatteryPrecent*23)>>1);// 100%是1150mV，1%=11.5mV
#else
    //BatteryValue = LOW_BATTERY_VOL+(BatteryPrecent*10);// 100%是1000mV，1%=10mV
    BatteryValue = LOW_BATTERY_VOL+BatteryPrecent2;
#endif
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
			// Auto_Compensate_batvoltage(Earphone_Current[EP_L]+Earphone_Current[EP_R]); 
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
