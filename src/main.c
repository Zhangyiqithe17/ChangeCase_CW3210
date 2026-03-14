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
#include "user_gpio.h"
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
unsigned char ATIM_5ms_f;
unsigned char ATIM_2ms_f;
unsigned char ATIM_500ms_f;


int32_t main(void)
{
    // uint16_t temp;
    // float v_value;
    uint8_t i;
    uint8_t init_f = 0;
    uint8_t count_1s = 0;
    // volatile uint32_t u32Ticks, u32ElapsedTicks;
    GPIO_GPIO2SWD();
    /* System Clocks Configuration */
    SYSCTRL_Configuration();//时钟使能

    InitTick(4000000);
    
    ATIM_Configuration();
    // GTIM_Init();
    // GTIM_Cmd(CW_GTIM1, ENABLE);
    //配置RCC
    RCC_Configuration();

    //配置GPIO 引脚初始化
    GPIO_Configuration();
 
	//配置NVIC 中断使能
	NVIC_Configuration();

//////////////////////////////////////////////////////////////////////////////////////////////////////
    //ADC初始化配置
    ADC_Init_Configuartion();  
    //ADC外部中断触发源配置
    ADC_ExtTrigCfg(ADC_TRIG_GTIM1TRGO, ENABLE);
    SysTickDelay(2);
    

    //IIC初始化配置
    I2C_Configuration();

    //配置UART
    // UART_Configuration();
    UART_mode_Set(DEBUG_UARTx,DIRECTION_TRX,UART_SINGLE);
    UART_mode_Set(CW_UART1,DIRECTION_TRX,UART_DOUBLE);//COMM_TX1_UARTx
    //使能UARTx RC中断
    UART_ITConfig(DEBUG_UARTx, UART_IT_RC, ENABLE);
    // UART_ITConfig(CW_UART1, UART_IT_RC, ENABLE);
    UART_ITConfig(CW_UART1,UART_IT_RC,ENABLE);

    UART_SendString(DEBUG_UARTx, "\r\nCW32L010 UART Interrupt\r\n");
    // u32Ticks = GetTick();
    // SysTickDelay(1000);
    // u32ElapsedTicks = GetTick() - u32Ticks;
    // printf("T:%d ",u32ElapsedTicks);
    // UART_SendString(CW_UART1, "\r\nUart1 ENable\r\n");
	UART_ClearITPendingBit(DEBUG_UARTx, UART_IT_RC);
    
    LED_IIC_Set();
    SY8805_InitFun();
    SleepTimer = DELAY_TO_SLEEP;
    chargetype = CASE_FULL_CHARGE;
    if(BES2710_Reset_f == false){
        BES2710_Reset_f = true;
        BES2710_LOW_Time = 10;
        BT_OFF_SET_LOW;
        // BT_RST_PIN_SET_SIGH;
    }
    Hall_Status = !SY8805_Get_Hall_State();
 //////////////////////////////////////////////////////////////////////////////////////////////////////
    
    while(1)
    {
#if defined(ENABLE_FACTORY_TEST)
		if(uart_testmode)
		{
        	at_cmd_udpate_exec();
        	at_cmd_main_loop();
#if defined(ENABLE_FAC_TRANSLAT)
            if(FACTORY_RX_END && Fac_translate_flag)
			{
				uint8_t i;
				// if(Earphone_putin_f[EP_L])
                if(sy8805_st_bVOL_Loadon){
                    // ICP_UART_Command(CMD_SEND_L_FAC_CMD);
                    ICP_UART_LoopCommand(CMD_SEND_L_FAC_CMD,1);
                }
            		
				// else if(Earphone_putin_f[EP_R])
                else if(sy8805_st_bVOR_Loadon){
                    // ICP_UART_Command(CMD_SEND_R_FAC_CMD);
                    ICP_UART_LoopCommand(CMD_SEND_R_FAC_CMD,1);
                }
            		
				if(UART0_rx_succ)
				{
					// for(i=0;i<Trans_rxbuff_num;i++)
					// 	putchar(Fac_translate_buff[i]);
                    for(i=0;i<Trans_rxbuff_num;i++)
						my_send_char(Fac_translate_buff[i]);
                        
				}
                Trans_rxbuff_num = 0;
				FACTORY_RX_END = 0;
			}
#endif
		}		
		else 
#endif
        {
            if(ATIM_2ms_f){
                ATIM_2ms_f = FALSE;
                // BES2710_Receive_Command();//2710回复
            }
            if(ATIM_20ms_f){
                ATIM_20ms_f = FALSE; 
                if(BES2710_Reset_f){
                    BT_RST_PIN_SET_LOW;
                }    
                Task_Key_Process();
                Task_Read_AD();
            }
            if(ATIM_50ms_f){
                ATIM_50ms_f = false;
                SY8805_IQR_Handle();
                Earphone_In_And_Out_Detection();
                Task_Hall_Scan();
                Task_USB_Scan();
                Task_BES2710_Reset();
                Task_Display_Led();
                BES2710_Receive_Command();//2710回复
            }
            if(ATIM_500ms_f){
                ATIM_500ms_f = FALSE;
                ICP_UART_ReCommand();   // 重发命令            
            }
            if(ATIM_1000ms_f){
                ATIM_1000ms_f = FALSE;
                SY8805_Case_Charge_Setting();
                Debug_print();
                Task_Sleep_Process();
                #if 0
                if(count_1s<3){
                    count_1s++;
                    if(count_1s == 3){
                        count_1s = 0;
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
                    }
                }
                #else
                if(DisplayStatus != STATUS_PAIRING){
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
                }
                #endif
                
                
            }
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
                // PA03_SETHIGH();
                COMM_TX1_SETHIGH;
            }
            else
            {
                // SY8805_COML_OUT_L;
                // PA03_SETLOW();
                COMM_TX1_SETLOW;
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
        if(ATIM_count && ATIM_count%2 == 0){
            ATIM_2ms_f = TRUE;
        }
        if(ATIM_count && ATIM_count%5 == 0){
            ATIM_5ms_f = TRUE;
        }
        if(ATIM_count && ATIM_count%20 == 0){
            ATIM_20ms_f = TRUE;
            if(UART0_rx_timout)
                UART0_rx_timout--;
        }
        if(ATIM_count && ATIM_count%50 == 0){
            ATIM_50ms_f = TRUE;
            if(DisplayStatus == STATUS_PAIRING){
                flash_time++;
                if(flash_time == FLASH_3000ms){
                    flash_time = 0;
                    // Pair_flag ^= 1;
                }
            }else{
                flash_time = 0;
                // Pair_flag = 0;
            }
                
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
    // DEBUG_TX_ENABLE;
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
    // DEBUG_TX_DISABLE;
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

