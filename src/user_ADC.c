
#include "user_ADC.h"

uint16_t valueAdc;
volatile uint8_t gFlagIrq;
float MCU_VDD = 0.0f;
uint16_t BGR_1_2V_value;

uint16_t Get_ADC_Value(void)
{
    return valueAdc;
}

float Get_MCU_VDD(void)
{
    return MCU_VDD;
}

void ADC_VDD_Configuartion(void)//VDD 单通道采样
{
    ADC_InitTypeDef ADC_InitStructure = {0};
#if 1
    
    __SYSCTRL_ADC_CLK_ENABLE();	
    
    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;                 // ADCCLK = PCLK/8 = 1MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;    // 单次采样
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to0;     // 单通道
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
    ADC_Init(&ADC_InitStructure);
	
	CW_ADC->CR_f.BGREN = 1;//使能BGR1.2V ，内部BGR的启动时间大约为30μs
    SysTickDelay(2);
    ADC_ClearITPendingAll();

#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
    ADC_ITConfig(ADC_IT_EOC, ENABLE);  
    NVIC_EnableIRQ(ADC_IRQn);
#endif

    //ADC使能
    ADC_Enable();
    ADC_SoftwareStartConvCmd(ENABLE);
#endif
}


//////////////
void ADC_Init_Configuartion(void)
{
     ADC_InitTypeDef ADC_InitStructure = {0};
    __SYSCTRL_ADC_CLK_ENABLE();
    
    PA00_ANALOG_ENABLE();
    PA01_ANALOG_ENABLE();

    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;// ADCCLK = PCLK/8 = 1MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;// 单次采样
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to1; // 双通道

    ADC_InitStructure.ADC_IN1.ADC_InputChannel = ADC_InputTs;
    ADC_InitStructure.ADC_IN1.ADC_SampTime = ADC_SampTime166Clk; 

    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
    
    ADC_Init(&ADC_InitStructure);

    // CW_ADC->CR_f.BGREN = 0;//关闭使能BGR1.2V
    // SysTickDelay(2);
#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
    ADC_ITConfig(ADC_IT_EOC, ENABLE);  
    NVIC_EnableIRQ(ADC_IRQn);
#endif
    ADC_SetTs(ADC_TsEnable);    
    SysTickDelay(2);
    ADC_ClearITPendingAll();//清除中断状态
    
    ADC_Enable();//ADC使能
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


