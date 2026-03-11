
/******************************************************************************
;  *   	@MCU				 : MC51F7424A1ZG
;  *   	@Create Date         : 2024.11.25
;  *   	@Author/Corporation  : Jack/WLT
;  *   	@Copyright           : 2024 Worldelite Corporation,All Rights Reserved.
;  *----------------------Abstract Description---------------------------------
;  *			          休眠程序                              		
******************************************************************************/

#include "user_sleep.h"
uint8_t Batterypoweroff;
uint8_t Batterylowcnt;
uint8_t Recharge_flag;
void Earphone_Recharge_en(uint8_t EP_n)
{
	if(Earphone_putin_f[EP_n])// && Earphone_B_Stopf)
    {
    	if(EP_n == EP_L){
			Earphone_pwroff_flag[EP_L] = 0;
        	Earphone_L_recharge=1;  // 为了不亮灯
		}else if(EP_n == EP_R){
			Earphone_pwroff_flag[EP_R] = 0;
        	Earphone_R_recharge=1;  // 为了不亮灯
		}
        Earphone_In_Deal(EP_n,1);	// 插外电，关盖/开盖满电复充
        						// 未插外电，开盖满电复充
        Earphone_hall_delay[EP_n] = DELAY_CLOSE_COMMAND1;
		//printf("bchg\n");
		
	}
}

void Gpio_Sleep_config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
////DEBUG TX
    GPIO_InitStructure.Pins = Pin_to_Pin(DEBUG_TX_PIN);//DEBUG_UART_TX_GPIO_PIN;//DEBUG_TX_PIN
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;////输出高，和上拉输入差别不大
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////
    GPIO_Init(Pin_to_Port(DEBUG_TX_PIN), &GPIO_InitStructure);
    // PA03_SETHIGH();
    PA03_SETLOW();////输出高和低，功耗上差距不大
    COMM_TX2_DISABLE;

    //BES2710
#if 1 //800mA

    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);
    PB01_SETHIGH();
    // PB01_SETLOW();//输出低电平 功耗高很多

//TX2
    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_RX2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;//输入，带不带上拉都差距不大
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_Init(Pin_to_Port(COMM_RX2_PIN), &GPIO_InitStructure);

    COMM_TX2_DISABLE;
    COMM_RX2_DISABLE;
    // COMM_TX2_ENABLE;//使能TX 看log
#endif

#if 0//功耗较高 3mA
    GPIO_InitStructure.Pins = Pin_to_Pin(BT_ON_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_Init(Pin_to_Port(BT_ON_PIN), &GPIO_InitStructure);
#else
    GPIO_InitStructure.Pins = Pin_to_Pin(BT_ON_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_Init(Pin_to_Port(BT_ON_PIN), &GPIO_InitStructure);
    BT_OFF_SET_LOW;
    // BT_ON_SET_HIGH;
#endif

#if 0
    GPIO_InitStructure.Pins = Pin_to_Pin(BT_RST_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_Init(Pin_to_Port(BT_RST_PIN), &GPIO_InitStructure);
#else
    BT_RST_PIN_SET_LOW;
#endif

#if 0//功耗较高
    GPIO_InitStructure.Pins = Pin_to_Pin(NTC_PIN) | Pin_to_Pin(NTC_POWER_PIN) /*| Pin_to_Pin(RSTN_PIN) */| Pin_to_Pin(XSEN_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(Pin_to_Port(NTC_PIN), &GPIO_InitStructure);
#else
    GPIO_InitStructure.Pins = Pin_to_Pin(XSEN_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////上拉输入或输出高，功耗差距不大
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;////
    GPIO_Init(Pin_to_Port(XSEN_PIN), &GPIO_InitStructure);
    // PB03_SETHIGH();
    // PB03_SETLOW();//x

    GPIO_InitStructure.Pins = Pin_to_Pin(NTC_POWER_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;////
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////
    GPIO_Init(Pin_to_Port(NTC_POWER_PIN), &GPIO_InitStructure);
    // PB06_SETHIGH();////x
    // PB06_SETLOW();//x 输出低电平，功耗更高

    GPIO_InitStructure.Pins = Pin_to_Pin(NTC_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;////
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////和输出高电平差不多功耗
    GPIO_Init(Pin_to_Port(NTC_POWER_PIN), &GPIO_InitStructure);
    PB05_SETHIGH();////
    // PB05_SETLOW();//功耗更高
#endif

    GPIO_InitStructure.Pins = Pin_to_Pin(RSTN_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(Pin_to_Port(RSTN_PIN), &GPIO_InitStructure);
    PB04_SETLOW();//要低电平让LED ic待机

////LED_ON
#if 1
    GPIO_InitStructure.Pins = Pin_to_Pin(LED_ON_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;//x 待机功耗反而更高
    GPIO_Init(Pin_to_Port(RSTN_PIN), &GPIO_InitStructure);
    PA04_SETLOW();//
    // PA04_SETHIGH();
#endif

/////IIC
#if 1//原始
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN) | Pin_to_Pin(IIC1_SCL_PIN);   
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
    // PA05_SETHIGH();////
    // PA06_SETHIGH();////
    PA05_SETLOW();////
    PA06_SETLOW();////
#elif 0
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN) | Pin_to_Pin(IIC1_SCL_PIN);   
    GPIO_InitStructure.Mode = GPIO_MODE_ANALOG;////
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
#elif 1
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN) | Pin_to_Pin(IIC1_SCL_PIN);   
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;////
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
    PA05_SETHIGH();////
    PA06_SETHIGH();////
#endif

#if 0//是否设定似乎没差别
    GPIO_InitStructure.Pins = Pin_to_Pin(PA07) | Pin_to_Pin(PA08);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;////
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(Pin_to_Port(PA07), &GPIO_InitStructure);
    // PA07_SETLOW();////
    // PA08_SETLOW();////
    PA07_SETHIGH();////
    PA08_SETHIGH();////
#endif
}

void Task_Sleep_Process(void)
{	
#if 1
    if(DisplayTimer == 0xff){
        SleepTimer = DELAY_TO_SLEEP;
        return;
    }
        
    if(SleepTimer)
		SleepTimer--;
	if(Batterypoweroff == 0)
	{  
#ifdef CASE_WAIT_EAR_NTC_RESTORE_ENABLE
		if(Earphone_ntc_alarm)
		{
			// 放电，耳机ntc保护，等待温度恢复
	        return;
	    }		
#endif		

		if(USBstatus)
		{
			// 插外电不进入休眠
			return;	
		}
		if(Ntc_Protectf && Ntc_Protect_Timer)
		{
			// 充电盒充电NTC温度保护，但是保护持续时间未到（60分钟）。
            return;
		}

		if(SleepTimer)
        {
			// 进入sleep倒计时时间未到
	        return;
	    }	
#if 1
	    if(Earphone_putin_f[EP_L] && Earphone_L_Stopf == 0)
	    {
			// 充电盒正在给耳机充电
	        return;
	    }       
        if(Earphone_putin_f[EP_R] && Earphone_R_Stopf == 0)
        {
            // 充电盒正在给耳机充电      
            return;
        }
// #else
//         if(!Earphone_pwroff_flag[EP_L] && Earphone_putin_f[EP_L]){//在仓且未关机
//             return;
//         }
//         if(!Earphone_pwroff_flag[EP_R] && Earphone_putin_f[EP_R]){//在仓且未关机
//             return;
//         }
#endif
		
        if(Earphone_OCPf)// || icp_record_flag)
        {
            // 左耳或右耳在充电盒内充电过流保护          
            return;
        }
        if(DisplayStatus != STATUS_IDLE){
            DisplayStatus = STATUS_IDLE;
            DisplayTimer = 0;
            Task_Display_Led();
        }

	}
		
    if((DisplayStatus==STATUS_IDLE && Batterypoweroff==0) 
//		|| (Batterypoweroff && BatterypoweroffDelay==0) 
		|| (Batterypoweroff)
//		|| (USBstatus && Batteryfull)
		)
    {                
       
//        Batteryfull = 0;   
        // DisplayStatus = STATUS_IDLE;
		Batterylowcnt = 0;
//        Batterypoweroffcnt = 0;
        
		if(Batterypoweroff /*|| Hall_Status==CLOSE_STATUS*/)  //充电仓低电关机
	    {   
            SY8805_I2C_CMD(I2C_CMD_EnterShipmode);	// 进入船运，mcu将断电，pogopin->0V
            //6uA
	    }
	    else
	    {

	    }
        SY8805_VDDbypass_En(1);
        //关闭8805的通讯功能
        SY8805_VOX_COMM_En(ClrBit,ClrBit);//与耳机通讯时会对应开启
        ICP_Write(SY8805_ADDR,RegAddr_SY8805_VOX_Conf, 0x43);//0x40
        printf("sta:%x ",ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChipSTA));
        // Set_BES2710_Sleep();//不能待机前让2710也待机，否则会造成无法唤醒、功耗高等问题
        SY8805_ChargeEn(ClrBit);
		
        //IO口设置
		//=======================================
        Gpio_Sleep_config();

        //关闭各个模块
	 	//=======================================        
        // GPIO_GPIO2RST();
        ADC_DeInit();
        ADC_Disable();
        ICP_Write(SY8805_ADDR,RegAddr_SY8805_IRQ_EN0, 0xC6);//0xb7
		ICP_Write(SY8805_ADDR,RegAddr_SY8805_IRQ_EN1, 0x2C);
        CH_IQR_Wakeup_f = false;
#if 1//def ENABLE_PRINT_SYSINFO
        if(!Batterypoweroff)
            printf("sleep:%d %d\r\n",Batterypoweroff,CH_IQR_Wakeup_f);
#endif
        
        __SYSCTRL_ADC_CLK_DISABLE();
        __SYSCTRL_GTIM1_CLK_DISABLE();
        __SYSCTRL_ATIM_CLK_DISABLE();//
        __SYSCTRL_GPIOA_CLK_DISABLE();
#if 0//GPIOB CLK必须使能，才能接收到中断
        // __SYSCTRL_GPIOB_CLK_DISABLE();//ok     
#endif
        __SYSCTRL_I2C_CLK_DISABLE(); //使能IIC模块时钟 no
        __SYSCTRL_UART1_CLK_DISABLE();
        __SYSCTRL_UART2_CLK_DISABLE();//
        SYSCTRL_HSI_Disable();//
        SYSCTRL_AHBPeriphClk_Enable(DEBUG_UART_GPIO_CLK, DISABLE);
        DEBUG_UART_APBClkENx(DEBUG_UART_CLK, DISABLE);

        GPIO_GPIO2RST();
        ATIM_DeInit();
        ATIM_Cmd(DISABLE);
        while(SleepTimer == 0){   
            // SCB->SCR = 0x04;
            // __WFI();
            // SYSCTRL_GotoSleep();
            SYSCTRL_GotoDeepSleep();
            if(CH_IQR_Wakeup_f){
                SleepTimer = DELAY_TO_SLEEP;
                __SYSCTRL_GTIM1_CLK_ENABLE();
                __SYSCTRL_ATIM_CLK_ENABLE();//
                SYSCTRL_AHBPeriphClk_Enable(DEBUG_UART_GPIO_CLK, ENABLE);
                DEBUG_UART_APBClkENx(DEBUG_UART_CLK, ENABLE);
                __SYSCTRL_I2C_CLK_ENABLE();
                __SYSCTRL_ADC_CLK_ENABLE();
                __SYSCTRL_UART1_CLK_ENABLE();
                __SYSCTRL_UART2_CLK_ENABLE();
                __SYSCTRL_GPIOA_CLK_ENABLE();
                SYSCTRL_Configuration();
                ATIM_Configuration();
                UART_ITConfig(CW_UART1, UART_IT_RC, ENABLE); 
                GPIO_Configuration();
                SY8805_VDDbypass_En(0);
                ADC_Init_Configuartion(); 
                LED_IIC_Set();
                SY8805_ChargeEn(SetBit);
                SY8805_InitFun();
                // ICP_Write(SY8805_ADDR,RegAddr_SY8805_VOX_Conf, 0x74);
                printf("wake up ");
                break;
            }               
        }

    }
#endif
}




