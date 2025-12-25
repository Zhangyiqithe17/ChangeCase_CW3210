/**
 * @file main.c
 * @author WHXY
 * @brief
 * @version 0.1
 * @date 2024-08-07
 *
 * @copyright Copyright (c) 2022
 *
 */
/*******************************************************************************
*
* 代码许可和免责信息
* 武汉芯源半导体有限公司授予您使用所有编程代码示例的非专属的版权许可，您可以由此
* 生成根据您的特定需要而定制的相似功能。根据不能被排除的任何法定保证，武汉芯源半
* 导体有限公司及其程序开发商和供应商对程序或技术支持（如果有）不提供任何明示或暗
* 含的保证或条件，包括但不限于暗含的有关适销性、适用于某种特定用途和非侵权的保证
* 或条件。
* 无论何种情形，武汉芯源半导体有限公司及其程序开发商或供应商均不对下列各项负责，
* 即使被告知其发生的可能性时，也是如此：数据的丢失或损坏；直接的、特别的、附带的
* 或间接的损害，或任何后果性经济损害；或利润、业务、收入、商誉或预期可节省金额的
* 损失。
* 某些司法辖区不允许对直接的、附带的或后果性的损害有任何的排除或限制，因此某些或
* 全部上述排除或限制可能并不适用于您。
*
*******************************************************************************/
/******************************************************************************
 * Include files
 ******************************************************************************/
#include "main.h"
#include "interrupts_cw32l010.h"
#include "cw32l010_systick.h"
#include "cw32l010_atim.h"
#include "key.h"
/******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/
//UARTx
#define  DEBUG_UARTx                   CW_UART2
#define  DEBUG_UART_CLK                SYSCTRL_APB1_PERIPH_UART2
#define  DEBUG_UART_APBClkENx          SYSCTRL_APBPeriphClk_Enable1
#define  DEBUG_UART_BaudRate           9600
#define  DEBUG_UART_UclkFreq           8000000

//UARTx GPIO
#define  DEBUG_UART_GPIO_CLK           (SYSCTRL_AHB_PERIPH_GPIOB)
#define  DEBUG_UART_TX_GPIO_PORT       CW_GPIOB
#define  DEBUG_UART_TX_GPIO_PIN        GPIO_PIN_5
#define  DEBUG_UART_RX_GPIO_PORT       CW_GPIOB
#define  DEBUG_UART_RX_GPIO_PIN        GPIO_PIN_6

//GPIO AF
#define  DEBUG_UART_AFTX               PB05_AFx_UART2TXD()
#define  DEBUG_UART_AFRX               PB06_AFx_UART2RXD()

//中断
#define  DEBUG_UART_IRQ                UART2_IRQn
#define  ATIMER_IRQ                     ATIM_IRQn 
/******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
void RCC_Configuration(void);
void GPIO_Configuration(void);
void UART_Configuration(void);
void NVIC_Configuration(void);
void UART_SendString(UART_TypeDef *UARTx, char *String);
void ATIM_IRQHandlerCallBack(void);
void SYSCTRL_Configuration(void);
void ADC_Detction(void);
/******************************************************************************
 * Local variable definitions ('static')                                      *
 ******************************************************************************/

/******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/*****************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/


/**
 ******************************************************************************
 ** \brief  Main function of project
 **
 ** \return uint32_t return value, if needed
 **
 ******************************************************************************/
unsigned char ATIM_1000ms_f;
unsigned char ATIM_20ms_f;
unsigned char ATIM_500ms_f;
uint16_t valueAdc;

volatile uint8_t gFlagIrq;

float MCU_VDD = 0.0f;
uint16_t BGR_1_2V_value;
int32_t main(void)
{
    // InitTick();
    /////////////////////////////////////////////////////////////////////////////////////
    ATIM_InitTypeDef ATIM_InitStruct = {DISABLE,0};
    ADC_InitTypeDef ADC_InitStructure = {0};
    /* System Clocks Configuration */
    SYSCTRL_Configuration();

    ATIM_InitStruct.BufferState = ENABLE;               //使能缓存寄存器    
    ATIM_InitStruct.CounterAlignedMode = ATIM_COUNT_ALIGN_MODE_EDGE;    //边沿对齐
    ATIM_InitStruct.CounterDirection = ATIM_COUNTING_UP;        //向上计数；
    ATIM_InitStruct.CounterOPMode = ATIM_OP_MODE_REPETITIVE;    //连续运行模式   
    ATIM_InitStruct.Prescaler = 80-1;    // 80分频
    // ATIM_InitStruct.ReloadValue = 9999;                 // 重载周期9999+1
    ATIM_InitStruct.ReloadValue = 1000-1;
    ATIM_InitStruct.RepetitionCounter = 0;              // 重复周期0

    ATIM_Init(&ATIM_InitStruct);
    ATIM_ITConfig(ATIM_IT_UIE, ENABLE);             // 有重复计数器溢出产生进入中断
   
    ATIM_Cmd(ENABLE);

    ///////////////////////////////////////////////////////////////////////////////////////////////////////

    //配置RCC
    RCC_Configuration();

    //配置GPIO
    GPIO_Configuration();

    //配置UART
    UART_Configuration();
	//配置NVIC
	NVIC_Configuration();

//////////////////////////////////////////////////////////////////////////////////////////////////////
    //打开ADC时钟
#if 1
    __SYSCTRL_ADC_CLK_ENABLE();	
    
    ADC_InitStructure.ADC_ClkDiv = ADC_Clk_Div8;                 // ADCCLK = PCLK/8 = 1MHz
    ADC_InitStructure.ADC_ConvertMode = ADC_ConvertMode_Once;    // 单次采样
    ADC_InitStructure.ADC_SQREns = ADC_SqrEns0to0;     // 单通道
    ADC_InitStructure.ADC_IN0.ADC_InputChannel = ADC_InputVref1P2;//采内部BGR1.2V，反推MCU供电电压VDD
    ADC_InitStructure.ADC_IN0.ADC_SampTime = ADC_SampTime390Clk;    //// 采样TS和BGR时需要保证采样时间至少40uS, 因此采样时钟至少 = 40uS / (1/1MHz) = 40个
    
    ADC_Init(&ADC_InitStructure);
	
	CW_ADC->CR_f.BGREN = 1;//使能BGR1.2V ，内部BGR的启动时间大约为30μs
    while(!ATIM_20ms_f);
    ADC_ClearITPendingAll();

#if (ADC_RETRIEVE_MODE == ADC_RETRIEVE_INTERRUPTION)
    ADC_ITConfig(ADC_IT_EOC, ENABLE);  
    NVIC_EnableIRQ(ADC_IRQn);
#endif

    //ADC使能
    ADC_Enable();
    ADC_SoftwareStartConvCmd(ENABLE);
#endif

    //使能UARTx RC中断
    UART_ITConfig(DEBUG_UARTx, UART_IT_RC, ENABLE);
    UART_SendString(DEBUG_UARTx, "\r\nCW32L010 UART Interrupt\r\n");
    printf("\r\nCW32L010 UART Interrupt Example\r\n");
	UART_ClearITPendingBit(CW_UART2, UART_IT_RC);
 //////////////////////////////////////////////////////////////////////////////////////////////////////
    while(1)
    {
        if(ATIM_20ms_f){
            ATIM_20ms_f = FALSE;
            Task_Key_Process();
        }
        if(ATIM_500ms_f){
            ATIM_500ms_f = FALSE;
            PB02_TOG();
        }
        if(ATIM_1000ms_f){
            ATIM_1000ms_f = FALSE;
            ADC_Detction();
            printf(" adc:%d:%.3fV\n",valueAdc,MCU_VDD);
        }
    }
}

//////////////
void ADC_Detction(void)
{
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
}
//////////////


//////////////
void SYSCTRL_Configuration(void)
{
    SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV6);    //  配置PCLK为8MHz
    __SYSCTRL_ATIM_CLK_ENABLE();
    __SYSCTRL_GPIOB_CLK_ENABLE();
}
/////////////

/**
 * @brief 配置RCC
 *
 */
void RCC_Configuration(void)
{
    //SYSCLK = HSI = 8MHz = HCLK = PCLK
    SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV6);

    //外设时钟使能
    SYSCTRL_AHBPeriphClk_Enable(DEBUG_UART_GPIO_CLK, ENABLE);
    DEBUG_UART_APBClkENx(DEBUG_UART_CLK, ENABLE);
}                            

/**
 * @brief 配置GPIO
 *
 */
void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    ///////uart初始化
    GPIO_InitStructure.Pins = DEBUG_UART_TX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(DEBUG_UART_TX_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pins = DEBUG_UART_RX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(DEBUG_UART_RX_GPIO_PORT, &GPIO_InitStructure);


    //////PB02 LED引脚初始化
    // GPIO_InitTypeDef GPIO_InitStruct = {0};

    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pins = GPIO_PIN_2;

    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);

    ///////PB04 S1按键引脚初始化
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pins = GPIO_PIN_4;
    GPIO_Init(CW_GPIOB, &GPIO_InitStructure);

    ///////PA06 S2按键引脚初始化
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pins = GPIO_PIN_6;
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);

    //UART TX RX 复用
    DEBUG_UART_AFTX;
    DEBUG_UART_AFRX;
}

/**
 * @brief 配置UART
 *
 */
void UART_Configuration(void)
{
    UART_InitTypeDef UART_InitStructure = {0};

    UART_InitStructure.UART_BaudRate = DEBUG_UART_BaudRate;
    UART_InitStructure.UART_Over = UART_Over_16;
    UART_InitStructure.UART_Source = UART_Source_PCLK;
    UART_InitStructure.UART_UclkFreq = DEBUG_UART_UclkFreq;
    UART_InitStructure.UART_StartBit = UART_StartBit_FE;
    UART_InitStructure.UART_StopBits = UART_StopBits_1;
    UART_InitStructure.UART_Parity = UART_Parity_No ;
    UART_InitStructure.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
    UART_InitStructure.UART_Mode = UART_Mode_Rx | UART_Mode_Tx;
    UART_Init(DEBUG_UARTx, &UART_InitStructure);
}

/**
 * @brief 配置NVIC
 *
 */
void NVIC_Configuration(void)
{
    //优先级，无优先级分组
    NVIC_SetPriority(DEBUG_UART_IRQ, 0);
    //UARTx中断使能
    NVIC_EnableIRQ(DEBUG_UART_IRQ);

    //////ATIMER中断使能
    // __disable_irq();
    NVIC_SetPriority(ATIMER_IRQ, 1);
    NVIC_EnableIRQ(ATIMER_IRQ);
    // __enable_irq();
    //////
}

// ////////中断服务程序
void ATIM_IRQHandlerCallBack(void)
{
    static unsigned char ATIM_count;
    if (ATIM_GetITStatus(ATIM_STATE_UIF))
    {
        ATIM_ClearITPendingBit(ATIM_STATE_UIF);
        // PB02_TOG();
        ATIM_count++;
        if(ATIM_count && ATIM_count%2 == 0){
            ATIM_20ms_f = TRUE;
        }
        if(ATIM_count && ATIM_count%50 == 0){
            // PB02_TOG();
            ATIM_500ms_f = TRUE;
        }
        if(ATIM_count == 100)
        {
            ATIM_count = 0;
            // PB02_TOG();
            ATIM_1000ms_f = TRUE;
        }
    }

}

/**
 * @brief Retargets the C library printf function to the UART.
 *
 */
int __retarget_putchar(int ch)
{
    UART_SendData_8bit(DEBUG_UARTx, (uint8_t)ch);

    while (UART_GetFlagStatus(DEBUG_UARTx, UART_FLAG_TXE) == RESET);

    return ch;
}

size_t __write(int handle, const unsigned char * buffer, size_t size)
{
    size_t nChars = 0;

    if (buffer == 0)
    {
        /*
         * This means that we should flush internal buffers.  Since we
         * don't we just return.  (Remember, "handle" == -1 means that all
         * handles should be flushed.)
         */
        return 0;
    }


    for (/* Empty */; size != 0; --size)
    {
        UART_SendData_8bit(DEBUG_UARTx, *buffer++);
        while (UART_GetFlagStatus(DEBUG_UARTx, UART_FLAG_TXE) == RESET);
        ++nChars;
    }

    return nChars;
}

/******************************************************************************
 * EOF (not truncated)
 ******************************************************************************/
#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

