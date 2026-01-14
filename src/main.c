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
#include "user_I2C.h"
/******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/******************************************************************************
 * Global variable definitions (declared in header file with 'extern')
 ******************************************************************************/

/******************************************************************************
 * Local type definitions ('typedef')
 ******************************************************************************/

/******************************************************************************
 * Local function prototypes ('static')
 ******************************************************************************/
// void RCC_Configuration(void);
// void GPIO_Configuration(void);
// void UART_Configuration(void);
// void NVIC_Configuration(void);
void UART_SendString(UART_TypeDef *UARTx, char *String);
void ATIM_IRQHandlerCallBack(void);
void SYSCTRL_Configuration(void);
// void ADC_Detction(void);
/******************************************************************************
 * Local variable definitions ('static')                                      *
 ******************************************************************************/

/******************************************************************************
 * Local pre-processor symbols/macros ('#define')
 ******************************************************************************/

/*****************************************************************************
 * Function implementation - global ('extern') and local ('static')
 ******************************************************************************/

void GTIM_Init(void)
{
    GTIM_InitTypeDef GTIM_InitStruct = { 0 };

    //打开GTIM时
    __SYSCTRL_GTIM1_CLK_ENABLE();
    
    GTIM_InitStruct.AlignMode = GTIM_ALIGN_MODE_EDGE;
    GTIM_InitStruct.ARRBuffState = GTIM_ARR_BUFF_DIS;
    GTIM_InitStruct.Direction = GTIM_DIRECTION_UP;
    GTIM_InitStruct.EventOption = GTIM_EVENT_NORMAL;
    GTIM_InitStruct.Prescaler = 8000-1;    //实际分频为 Prescaler+1 = 8000, 频率为1kHz
    GTIM_InitStruct.PulseMode = GTIM_PULSE_MODE_DIS;
    GTIM_InitStruct.ReloadValue = 1000-1;    // 1秒
    GTIM_InitStruct.UpdateOption = GTIM_UPDATE_EN;
    
    GTIM_TimeBaseInit(CW_GTIM1, &GTIM_InitStruct);
    
    GTIM_MasterTRGOCfg(CW_GTIM1, GTIM_MASTER_TRGO_UPDATE);
    
}


/**
 ******************************************************************************
 ** \brief  Main function of project
 **
 ** \return uint32_t return value, if needed
 **
 ******************************************************************************/
unsigned char ATIM_1000ms_f;
unsigned char ATIM_50ms_f;
unsigned char ATIM_20ms_f;
unsigned char ATIM_500ms_f;


int32_t main(void)
{
    float fTsDegree;
    uint16_t valueAdc;
    uint8_t LED_time = 0;
    uint8_t temp;
    uint8_t i;
    InitTick(4000000);
    /////////////////////////////////////////////////////////////////////////////////////
    ATIM_InitTypeDef ATIM_InitStruct = {DISABLE,0};

    /* System Clocks Configuration */
    SYSCTRL_Configuration();//时钟使能

    ATIM_InitStruct.BufferState = ENABLE;               //使能缓存寄存器    
    ATIM_InitStruct.CounterAlignedMode = ATIM_COUNT_ALIGN_MODE_EDGE;    //边沿对齐
    ATIM_InitStruct.CounterDirection = ATIM_COUNTING_UP;        //向上计数；
    ATIM_InitStruct.CounterOPMode = ATIM_OP_MODE_REPETITIVE;    //连续运行模式   
    ATIM_InitStruct.Prescaler = 80-1;    // 80分频
    // ATIM_InitStruct.ReloadValue = 9999;                 // 重载周期9999+1
    ATIM_InitStruct.ReloadValue = 100-1;
    ATIM_InitStruct.RepetitionCounter = 0;              // 重复周期0

    ATIM_Init(&ATIM_InitStruct);
    ATIM_ITConfig(ATIM_IT_UIE, ENABLE);             // 有重复计数器溢出产生进入中断
   
    ATIM_Cmd(ENABLE);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////

    //配置RCC
    RCC_Configuration();

    //配置GPIO 引脚初始化
    GPIO_Configuration();

    //配置UART
    UART_Configuration();
	//配置NVIC 中断使能
	NVIC_Configuration();

//////////////////////////////////////////////////////////////////////////////////////////////////////
    //ADC初始化配置
    ADC_Init_Configuartion();

    GTIM_Init();
    //ADC外部中断触发源配置
    ADC_ExtTrigCfg(ADC_TRIG_GTIM1TRGO, ENABLE);
    SysTickDelay(2);
    GTIM_Cmd(CW_GTIM1, ENABLE);

    //IIC初始化配置
    I2C_Configuration();

    //使能UARTx RC中断
    UART_ITConfig(DEBUG_UARTx, UART_IT_RC, ENABLE);
    UART_SendString(DEBUG_UARTx, "\r\nCW32L010 UART Interrupt\r\n");
    // printf("II:%x %x %x ",(GPIO_TypeDef*)DEBUG_UART_TX_GPIO_PORT,(GPIO_TypeDef*)CW_GPIOA,(GPIO_TypeDef*)CW_GPIOB);
    // printf("PA4:%x PB6:%x",Pin_to_Pin(PA04),(GPIO_TypeDef*)Pin_to_Port(PB06));
	UART_ClearITPendingBit(CW_UART2, UART_IT_RC);

    
    LED_IIC_Set();
    SY8805_InitFun();
    chargetype = CASE_FULL_CHARGE;
 //////////////////////////////////////////////////////////////////////////////////////////////////////
    while(1)
    {
        if(ATIM_20ms_f){
            ATIM_20ms_f = FALSE;
            
            // Task_Key_Process();
        }
        if(ATIM_50ms_f){
            ATIM_50ms_f = false;
            SY8805_IQR_Handle();
            Earphone_In_And_Out_Detection();
			Task_Hall_Scan();
            Task_USB_Scan();
        }
        if(ATIM_500ms_f){
            ATIM_500ms_f = FALSE;
            ICP_UART_ReCommand();   // 重发命令
            // PB03_TOG();
            // printf("T:%d ",GetTick());
        }
        if(ATIM_1000ms_f){
            ATIM_1000ms_f = FALSE;
            // PA03_AFx_GPIO();
            printf("V0.0.1 %d ",LED_f);
            SY8805_Case_Charge_Setting();
            // ADC_VDD_Detection();
            // printf("adc:%d:%.3fV ",Get_ADC_Value(),Get_MCU_VDD());

            // ADC_TEMP_Detection(&valueAdc);
            // fTsDegree = ADC_GetTs(3.3, valueAdc);
            // printf("TsD:%.3f ",fTsDegree);
            printf("u:%d %d %d ",USBstatus,sy8805_st_bVbusUVL,LED_f);
            printf("L:%d R:%d H:%d %d %d ",Earphone_putin_f[EP_L],Earphone_putin_f[EP_R],Hall_Status,Earphone_L_Stopf,Earphone_R_Stopf);
            printf("%d %d ",sy8805_st_bVOL_Ioff,sy8805_st_bVOR_Ioff);
            printf("st:%x %x %x %x %x ",st_temp[0],st_temp[1],st_temp[2],st_temp[3],st_temp[4]);

            printf(">>%d %x--",UART0_rx_succ,ep_return_buff[2]+5);
            for(i=0;i<(ep_return_buff[2]+5);i++)
               printf("%x,",ep_return_buff[i]);  
            // if(rx_buff_num >=5 ){
            //     printf(">>%x ",UART0_rx_buff[2]+5);
            //     for(i=0;i<(UART0_rx_buff[2]+5);i++)
            //         printf("%x,",UART0_rx_buff[i]); 
            //    rx_buff_num = 0; 
            // }
            printf("\n");
            // printf("%x ",ICP_Read(SY8805_ADDR,0x21));//st_temp[4]
            
#if 1
            // LED_time++;
            // if(LED_time == 1){
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0x01);
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0x00);
            // }else if(LED_time == 2){
            //     // LED_time = 0;
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0x0D);
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0xFB);
            // }
            // else if(LED_time == 3){
            //     // LED_time = 0;
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0x16);
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0xFD);
                
            // }else if(LED_time == 4){
            //     // LED_time = 0;
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0x04);
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0xF9);
            // }else if(LED_time == 5){
            //     LED_time = 0;
            //     ICP_Write(LED_DRIVER_ADDR,0x02,0xff);
            //     ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
            // }
            // if(LED_f){
            //     LED_time++;
            //     if(LED_time == 1){
            //         ICP_Write(LED_DRIVER_ADDR,0x02,0x01);
            //         ICP_Write(LED_DRIVER_ADDR,0x03,0x00);
            //     }
            //     if(LED_time == 2){
            //         LED_time = 0;
            //         LED_f = 0;
            //         ICP_Write(LED_DRIVER_ADDR,0x02,0xff);
            //         ICP_Write(LED_DRIVER_ADDR,0x03,0xff);
            //     }
            // }
#else
            // LED_time++;
            // if(LED_time == 1){
            //     ICP_Write(SY8805_ADDR,0x21,0x04);
            // }else if(LED_time == 2){
            //     // LED_time = 0;
            //     ICP_Write(SY8805_ADDR,0x21,0x05);
            // }
            // else if(LED_time == 3){
            //     // LED_time = 0;
            //     ICP_Write(SY8805_ADDR,0x21,0x06); 
            // }else if(LED_time == 4){
            //     // LED_time = 0;
            //     ICP_Write(SY8805_ADDR,0x21,0x07);
            // }else if(LED_time == 5){
            //     LED_time = 0;
            //     ICP_Write(SY8805_ADDR,0x21,0x08);
            // }
            // temp = ICP_Read(SY8805_ADDR,0x27);
            // printf("temp:%x ",temp);
#endif   
            printf("\n");
        }
    }
}


//////////////
void SYSCTRL_Configuration(void)
{
    SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV6);    //  配置PCLK为8MHz
    __SYSCTRL_ATIM_CLK_ENABLE();
    __SYSCTRL_GPIOB_CLK_ENABLE();

    __SYSCTRL_GPIOA_CLK_ENABLE();
    __SYSCTRL_I2C_CLK_ENABLE(); //使能IIC模块时钟
    __SYSCTRL_UART1_CLK_ENABLE();
}
/////////////
                        




// ////////中断服务程序
void ATIM_IRQHandlerCallBack(void)
{
    static uint16_t ATIM_count;
    if (ATIM_GetITStatus(ATIM_STATE_UIF))
    {
        ATIM_ClearITPendingBit(ATIM_STATE_UIF);
        // PB02_TOG();
        ATIM_count++;
        
#if 1
        if(sy5501_cmdlen<CMDLEN_MAX)
        {
            if(UART0_tx_buff[sy5501_cmdlen]&sy5501_cmdbit)
            {
                // SY8805_COML_OUT_H;
                PA03_SETHIGH();
            }
            else
            {
                // SY8805_COML_OUT_L;
                PA03_SETLOW();
            }
            sy5501_cmdbit>>=1;
            if(sy5501_cmdbit==0)
            {
                // 下一个字节
                sy5501_cmdbit=0x80;
                sy5501_cmdlen++;
            }
        }
#endif
        if(ATIM_count && ATIM_count%20 == 0){
            ATIM_20ms_f = TRUE;
            if(UART0_rx_timout)
                UART0_rx_timout--;
        }
        if(ATIM_count && ATIM_count%50 == 0){
            ATIM_50ms_f = TRUE;
        }
        if(ATIM_count && ATIM_count%500 == 0){
            // PB02_TOG();
            ATIM_500ms_f = TRUE;
        }
        if(ATIM_count == 1000)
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

