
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
			Earphone_Lpwroff_flag = 0;
        	Earphone_L_recharge=1;  // 为了不亮灯
		}else if(EP_n == EP_R){
			Earphone_Rpwroff_flag = 0;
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

    ///////uart初始化
    GPIO_InitStructure.Pins = Pin_to_Pin(DEBUG_TX_PIN);//DEBUG_UART_TX_GPIO_PIN;//DEBUG_TX_PIN
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(Pin_to_Port(DEBUG_TX_PIN), &GPIO_InitStructure);
    // GPIO_Init(DEBUG_UART_TX_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pins = Pin_to_Pin(DEBUG_RX_PIN);//DEBUG_UART_RX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;//up?
    GPIO_Init(Pin_to_Port(DEBUG_RX_PIN), &GPIO_InitStructure);
    // GPIO_Init(DEBUG_UART_RX_GPIO_PORT, &GPIO_InitStructure);


    //BES2710
    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);

    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_RX2_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_Init(Pin_to_Port(COMM_RX2_PIN), &GPIO_InitStructure);

    COMM_TX2_DISABLE;
    COMM_RX2_ENABLE;
    // COMM_TX2_ENABLE;//使能TX 看log

    ///IRQ PB02
    GPIO_InitStructure.Pins = Pin_to_Pin(IRQ_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_Init(Pin_to_Port(IRQ_PIN), &GPIO_InitStructure);

    // GPIO_InitStructure.Pins = Pin_to_Pin(KEY1_PIN)| Pin_to_Pin(KEY2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.IT = GPIO_IT_FALLING;
    // GPIO_Init(Pin_to_Port(KEY1_PIN), &GPIO_InitStructure);

    GPIO_InitStructure.Pins = Pin_to_Pin(BT_ON_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_Init(Pin_to_Port(BT_ON_PIN), &GPIO_InitStructure);
    

    //// BT_PIN_Configuration(BT_ON_PIN);
    GPIO_InitStructure.Pins = Pin_to_Pin(NTC_PIN) | Pin_to_Pin(NTC_POWER_PIN) | Pin_to_Pin(RSTN_PIN) | Pin_to_Pin(XSEN_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(Pin_to_Port(NTC_PIN), &GPIO_InitStructure);
    // PA01_SETLOW();

    //HW_RST_PIN
    GPIO_InitStructure.Pins = Pin_to_Pin(HW_RST_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;//only
    GPIO_Init(Pin_to_Port(HW_RST_PIN), &GPIO_InitStructure);

#if 1
    //// IIC_Configuration(IIC1);
    // GPIO_InitStructure.Pins = I2C1_SCL_GPIO_PIN | I2C1_SDA_GPIO_PIN;
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN) | Pin_to_Pin(IIC1_SCL_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    // GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
#else
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    // GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
    PA05_AFx_GPIO();
    PA05_SETLOW();
    
    GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SCL_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    // GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
    PA06_AFx_GPIO();
    PA06_SETLOW();
#endif
}

void Task_Sleep_Process(void)
{	
#if 1
#ifdef CASE_CHANGE_EARPHONE_SHUTDOWN_CURRENT
	uint8_t delay = 160;
	bool lsuc = 0,rsuc = 0;
#endif
#ifdef ENABLE_TIMER_WAKE_SLEEP_FOR_CHARGE
    bool Recharge_flag = 0;
	Earphone_Wake_Timer = 0;
#endif

	if(SleepTimer)
		SleepTimer--;
	//if(BatterypoweroffDelay)
	//	BatterypoweroffDelay--;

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
		
        if(Earphone_OCPf)// || icp_record_flag)
        {
            // 左耳或右耳在充电盒内充电过流保护          
            return;
        }
        if(DisplayStatus != STATUS_IDLE){
            DisplayStatus = STATUS_IDLE;
            Task_Display_Led();
        }

	}
		
    if((DisplayStatus==STATUS_IDLE && Batterypoweroff==0) 
//		|| (Batterypoweroff && BatterypoweroffDelay==0) 
		|| (Batterypoweroff)
//		|| (USBstatus && Batteryfull)
		)
    {                
#if 1//def ENABLE_PRINT_SYSINFO
         printf("sleep:%d\r\n",(int)Batterypoweroff);
#endif       
//        Batteryfull = 0;   
        // DisplayStatus = STATUS_IDLE;
		Batterylowcnt = 0;
//        Batterypoweroffcnt = 0;
        
		//SY8805_I2C_CMD(I2C_CMD_EnterShipmode);	// 进入船运，mcu将断电，pogopin->0V	
		//while(1);
		if(Batterypoweroff)  //充电仓低电关机
	    {   
      
	    }
	    else
	    {
	        // INT_Init();

	    }
		SY8805_VDDbypass_En(1);

        //关闭各个模块

	 	//=======================================
        //IO口设置
		//=======================================
        // 
        
        // GPIO_GPIO2RST();
        ADC_DeInit();
        ADC_Disable();
        GPIO_ConfigFilter(CW_GPIOB,  bv2, GPIO_FLTCLK_LSI);
        GPIO_ConfigFilter(CW_GPIOA,  bv7, GPIO_FLTCLK_LSI);
        GPIO_ConfigFilter(CW_GPIOA,  bv8, GPIO_FLTCLK_LSI);
        SY8805_I2C_CMD(I2C_CMD_EnterShipmode);	// 进入船运，mcu将断电，pogopin->0V
        NVIC_DisableIRQ(I2C1_IRQn); 
        NVIC_DisableIRQ(UART2_IRQn); 
        NVIC_EnableIRQ(GPIOA_IRQn);
        NVIC_EnableIRQ(GPIOB_IRQn);
        Gpio_Sleep_config();
        __SYSCTRL_ADC_CLK_DISABLE();
        __SYSCTRL_GTIM1_CLK_DISABLE();

        __SYSCTRL_ATIM_CLK_DISABLE();
        __SYSCTRL_GPIOB_CLK_DISABLE();//ok
        __SYSCTRL_GPIOA_CLK_DISABLE();//ok
        // __SYSCTRL_I2C_CLK_DISABLE(); //使能IIC模块时钟 no
        // __SYSCTRL_UART1_CLK_DISABLE();//no

        // SYSCTRL_AHBPeriphClk_Enable(DEBUG_UART_GPIO_CLK, DISABLE);
        // DEBUG_UART_APBClkENx(DEBUG_UART_CLK, DISABLE);
        CH_IQR_Wakeup_f = false;
        // GPIO_SWD2GPIO();
        GPIO_GPIO2RST();
		while(1)//进入休眠
    	{  	
			// SCB->SCR = 0x04;
            // __WFI();
            // SYSCTRL_GotoSleep();
            SYSCTRL_GotoDeepSleep();
            if(CH_IQR_Wakeup_f)
                break;
    	}
        //相关初始化
        GPIO_GPIO2SWD();
		SleepTimer = DELAY_TO_SLEEP; 
        __SYSCTRL_ADC_CLK_ENABLE();
        __SYSCTRL_GTIM1_CLK_ENABLE();

        __SYSCTRL_ATIM_CLK_ENABLE();
        __SYSCTRL_GPIOB_CLK_ENABLE();//ok
        __SYSCTRL_GPIOA_CLK_ENABLE();//ok
        // __SYSCTRL_I2C_CLK_ENABLE(); //使能IIC模块时钟  no
        // __SYSCTRL_UART1_CLK_ENABLE();//no
        RCC_Configuration();
        NVIC_EnableIRQ(I2C1_IRQn);
        // NVIC_EnableIRQ(UART2_IRQn); 
		SY8805_VDDbypass_En(0);
        GPIO_Configuration();
        ADC_Init_Configuartion();
        printf("wakeup\n");
#ifdef CASE_POGOPIN_OUT0V_ENABLE
		SY8805_VOX_Disable_ADT(SY8805_DEV0, ClrBit);
#endif
		//printf("%d\n", (int)Earphone_Wake_Number);

#if 1
		if(Recharge_flag) 
		{    
			Earphone_Recharge_en(EP_L);
			Earphone_Recharge_en(EP_R);
		}
#endif
    }
#endif
}




