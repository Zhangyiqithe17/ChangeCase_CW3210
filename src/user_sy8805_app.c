#include "user_sy8805_app.h"

uint8_t Earphone_L_Stopf;
uint8_t Earphone_R_Stopf;
uint8_t Earphone_OCPf;
uint8_t Earphone_stop_cnt[2];

//出仓检测计时器
uint8_t Earphone_putout_count[2];

uint16_t sy8801_boost_timer[2];


uint8_t USBstatus;
static uint8_t icp_chgerr_cnt;	// 充电盒充电错误（欠压或过压）
static uint8_t icp_bspshort_cnt;	// pogopin短路计时器
static uint8_t icp_Bbspshort_cnt;	// 背夹pogopin短路计时器
static uint8_t vbus_out_cnt;
static uint8_t icp_boosterr_cnt;	// vbat欠压无法升压5V的标志计数器

/**
 *******************************************************************************
 ** \brief 1108Sen通道AD转换
 **
 ** \param [in]  Sen_Sel:通道选择
 **							 
 **
 ** \retval uint16_t            返回平均的AD值
 ******************************************************************************/
uint16_t SY8805_GetSenseADC( xSen_TYPE Sen_Sel)////此处获取ADC数值函数还需要补充
{
 	uint16_t AD_Value;
	uint8_t u8dat=0;

	SY8805_xSen_En(SetBit, Sen_Sel);
	// delay1ms(1);	
    SysTickDelay(4);			
	// AD_Value = ADC_Get_Value(SY8805_SEN_ADC_CH);
	SY8805_xSen_En(ClrBit, Sen_Sel);
		
	return AD_Value;
}
//================================================
//
//
//
//================================================
void SY8805_VOL_DI(void)    // 关左耳5V
{
    // 关闭VOL输出,负载检测状态
    SY8805_VOXL_POW_En(ClrBit);
	Earphone_L_Stopf = 1; 
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("VOL DI\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOL_EN( uint8_t boost_timer_en)    // 开升压开关和左耳5V
{
    // 打开BOOST
    SY8805_BOOST_En(SetBit);
    // 打开VOL输出
	SY8805_VOXL_POW_En(SetBit);

	Earphone_L_Stopf = 0;  
    Earphone_stop_cnt[EP_L] = 0;
    if(boost_timer_en)
        sy8801_boost_timer[EP_L] = 0;// 设置左耳充电开始计时
#ifdef ENABLE_PRINT_POGOPIN_BST
    printf("bst VOL EN\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOL_DI(void)  // 关升压开关和左耳5V
{       
    // 关闭BOOST
    SY8805_BOOST_En(ClrBit);
    // 关闭输出,负载检测状态
    SY8805_VOXL_POW_En(ClrBit);
	Earphone_L_Stopf = 1;
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("bst VOL DI\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_VOR_DI(void)    // 关右耳5V
{
    // 关闭输出,负载检测状态
    SY8805_VOXR_POW_En(ClrBit);
	Earphone_R_Stopf = 1; 
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("VOR DI\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOR_EN( uint8_t boost_timer_en)    // 开升压开关和右耳5V
{
    // 打开BOOST
    SY8805_BOOST_En(SetBit);
    // 打开VOR输出
    SY8805_VOXR_POW_En(SetBit);

	Earphone_R_Stopf = 0;  
    Earphone_stop_cnt[EP_R] = 0;
    if(boost_timer_en)
        sy8801_boost_timer[EP_R] = 0;// 设置左耳充电开始计时
#ifdef ENABLE_PRINT_POGOPIN_BST
    printf("bst VOR EN\n");   
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOR_DI(void)  // 关升压开关和右耳5V
{
    // 关闭BOOST
    SY8805_BOOST_En(ClrBit);
    // 关闭VOR输出,负载检测状态
    SY8805_VOXR_POW_En(ClrBit);
	Earphone_R_Stopf = 1; 
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("bst VOR DI\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOLR_EN(void)   // 开升压开关和左右耳5V
{
    // 打开BOOST
    SY8805_BOOST_En(SetBit);
    // 打开VOL,VOLR输出
    SY8805_VOX_POW_En(SetBit, SetBit);
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("bst VOLR EN\n");
#endif
}
//================================================
//
//
//
//================================================
void SY8805_BOOST_VOLR_DI(void)   // 关升压开关和左右耳5V
{
    // 关闭BOOST
    SY8805_BOOST_En(ClrBit);
    // 关闭VOL,VOLR输出,负载检测状态
    SY8805_VOX_POW_En(ClrBit, ClrBit);
	Earphone_R_Stopf = 1; 
	Earphone_L_Stopf = 1; 
#ifdef ENABLE_PRINT_POGOPIN_BST
	printf("bst VOLR DI\n");
#endif
}

//================================================
//
// 是否在充电中
//
//================================================
uint8_t SY8805_Vin_Charging(void)
{
	if(sy8805_st_bVbusOVP==0 && sy8805_st_bVbusUVL==0)
	{
		if(sy8805_st_bChipStat>=SY8805_ChipStat_ChgTC && sy8805_st_bChipStat<=SY8805_ChipStat_ChgEnd)
		{
			return 1;
		}
	}
	return 0;
}

//================================================
//
// 是否充满电
//
//================================================
uint8_t SY8805_Vin_Chargefull(void)
{
	if(sy8805_st_bVbusOVP==0 && sy8805_st_bVbusUVL==0)
	{
		if(sy8805_st_bChipStat==SY8805_ChipStat_ChgEnd)
		{
			return 1;
		}
	}
	return 0;
}
//================================================
//
// 读SY8805状态和检测USB拔插和检测充电是否异常
//
//================================================
void SY8805_IQR_Handle(void)
{     
    uint8_t st_temp[5];

    if(1)
    {           
        st_temp[0] = ICP_Read(SY8805_ADDR,RegAddr_SY8805_FAULT_STA0);
        st_temp[1] = ICP_Read(SY8805_ADDR,RegAddr_SY8805_FAULT_STA1);
        st_temp[2] = ICP_Read(SY8805_ADDR,RegAddr_SY8805_FAULT_STA2); 
		st_temp[3] = ICP_Read(SY8805_ADDR,RegAddr_SY8805_ChipSTA);
		st_temp[4] = ICP_Read(SY8805_ADDR,RegAddr_SY8805_VOX_STA);
		sy8805_fault_sta0 = st_temp[0];
		sy8805_fault_sta1 = st_temp[1];
		sy8805_fault_sta2 = st_temp[2];
		sy8805_chip_sta = st_temp[3];
		sy8805_vox_sta = st_temp[4];
        //printf("st:0x%x,0x%x,0x%x,0x%x,0x%x\n",(int)(st_temp[0]), (int)(st_temp[1]), (int)(st_temp[2]), (int)(st_temp[3]), (int)(st_temp[4]));
        //================================================= 
        // sy8805_st_bWDTimeOut_WC = (st_temp[0] & 0x20)?1:0;
		// sy8805_st_bVINPlusInRstVDD_WC = (st_temp[0] & 0x40)?1:0;
		// sy8805_st_bLKEYRstVDD_WC = (st_temp[0] & 0x80)?1:0;
		
		// sy8805_st_bI2C_WDT_WC = (st_temp[1] & 0x01)?1:0;

		sy8805_st_bVbusUVL = (st_temp[2] & 0x01)?1:0;	
		sy8805_st_bVbusOVP = (st_temp[2] & 0x02)?1:0;   
      	sy8805_st_bBoostUV = (st_temp[2] & 0x04)?1:0;
        sy8805_st_bVOL_OCP = (st_temp[2] & 0x08)?1:0;
        sy8805_st_bVOR_OCP = (st_temp[2] & 0x10)?1:0; 
        // sy8805_st_bPMID_OCP_SHP = (st_temp[2] & 0x20)?1:0;
        // sy8805_st_bCHIP_OTP = (st_temp[2] & 0x40)?1:0;
		// sy8805_st_bVDPM = (st_temp[2] & 0x80)?1:0;      

		sy8805_st_bChipStat = (st_temp[3] & 0x07); 
		// sy8805_st_bINIT_OK = (st_temp[3] & 0x08)?1:0;
		// sy8805_st_bKeyPress = (st_temp[3] & 0x10)?1:0;
		sy8805_st_bHallOpen = (st_temp[3] & 0x20)?1:0;
      
        sy8805_st_bVOL_LoadIn = (st_temp[4] & 0x01)?1:0;
        sy8805_st_bVOR_LoadIn = (st_temp[4] & 0x02)?1:0;
        sy8805_st_bVOL_Loadon = (st_temp[4] & 0x04)?1:0;
        sy8805_st_bVOR_Loadon = (st_temp[4] & 0x08)?1:0;
        sy8805_st_bVOL_Ioff = (st_temp[4] & 0x10)?1:0;
		sy8805_st_bVOR_Ioff = (st_temp[4] & 0x20)?1:0;

		if(st_temp[0]&0xe0)
		{
			ICP_Write(SY8805_ADDR,RegAddr_SY8805_FAULT_STA0, 0xe0);
		}
		if(st_temp[0]&SY8805_I2C_WDT_WC)
		{
			ICP_Write(SY8805_ADDR,RegAddr_SY8805_FAULT_STA1, SY8805_I2C_WDT_WC);
		}
#ifdef ENABLE_FACTORY_TEST
        if(uart_testmode)
            return;
#endif
		//=================================================
		// when BOOSTUV=1 and VINOK=0 ,then turn off boost and VOX
		//=================================================
		if(sy8805_st_bBoostUV)
		{
			icp_boosterr_cnt++;
			if(icp_boosterr_cnt>=6)
			{
				icp_boosterr_cnt = 0;
				if(sy8805_st_bVbusUVL || sy8805_st_bVbusOVP)
	        	{  
	        		// 关闭boost升压
	        		sy8805_st_bBoosterr = 1;
				}
			}
		}
        //=================================================
 		// if(devid == SY8805_DEV0)
 		// {
	        if(sy8805_st_bVbusUVL)
	        {         	
	        	// 欠压，未插USB/USB电压过低，不充电
	            sy8805_st_bChgerror = 0;
	            icp_chgerr_cnt=0;   
      
	            if(sy8805_st_bVOL_OCP||sy8805_st_bVOR_OCP)
	            {                   
	            	// VOL/VOR过流（左耳或右耳过流）
	                icp_bspshort_cnt++;
	                //printf("LRshort:%d\n",(int)icp_bspshort_cnt);
	                if(icp_bspshort_cnt>=6)
	                {                    
	                    // 异常状态指示，包含VOL/R 短路保护   
	                    icp_bspshort_cnt=0;
						
						Earphone_putout_count[EP_L] = 5;
						// Earphone_Out_Deal(0);	
						Earphone_putout_count[EP_R] = 5;
						// Earphone_Out_Deal(1);
						Earphone_OCPf = 1; // 设置耳机过流保护标志 			
						// 关5V输出
						SY8805_BOOST_VOLR_DI();
	                }
	            }  
	            else
	            {              
	                icp_bspshort_cnt = 0;
	            }    

				// 检测USB拔出
	        	vbus_out_cnt++;
	        	if(vbus_out_cnt<2)  // 持续100ms防抖
					return;
				vbus_out_cnt=0;        
	            if(USBstatus)
	            {
	                // 拔出USB    
	                USBstatus = 0;  
					//USBstatus.last_status = 0;
					//SY8805_ChargeEn(SetBit);	
#ifdef ENABLE_FACTORY_TEST
#ifdef ENABLE_CASE_BATTERY_PERCENT_CONTROL
	                if(uart_enterchargemode)                   
	                {
	                    // 电量管理状态下，拔掉USB则直接灭灯 
	                    DisplayTimer=0;
	                }
	                else
#endif
#endif
	                {
	                    // 正常工作模式，拔掉USB则显示剩余电量5秒
	                    // Earphone_lid_open_close_Display(); 
	                }                
	            }
	        }  
	        else
	        {
	            // 芯片处于充电状态   
	            vbus_out_cnt=0;
	            if(sy8805_st_bVbusOVP)
	            {
	            	// USB过压，充电错误
	                icp_chgerr_cnt++;
	                if(icp_chgerr_cnt>=4)	// 200ms
	                {
	                    icp_chgerr_cnt=0;
	                    sy8805_st_bChgerror=1; // 过压，关闭USB充电灯效  
	                    //printf("OVP\n");
	                }
	            }
	            else
	            {
	            	// VINOK
	                icp_chgerr_cnt=0; 
	                sy8805_st_bChgerror = 0; // 欠压和过压恢复，显示USB充电灯效   
	            }
	        }
 		// }
		
        //=================================================               
        //=================================================        
        //=================================================
    }
}



uint8_t chargetype = 0xff;//最新数值
uint8_t chargeset = 0xff;//原先数值
void SY8805_Case_Charge_Setting(void)  
{
	
    if(chargetype == chargeset)
        return;
    chargeset = chargetype;
    
    if(chargeset == CASE_FULL_CHARGE)
    {
        // 设置恒流充电电流1C
		// Ntc_big_current_flag = true;
		ICP_Write(SY8805_ADDR,RegAddr_SY8805_ICC ,USB_CHARGING_FULL_CURRENT) ;
        #ifdef ENABLE_PRINT_CHARGE
        printf("full_chg\n");
        #endif
    }
#if 0    
    else if(chargeset == CASE_FULLSUB_CHARGE)
    {
        // 设置恒流充电电流=全流-0.125C
		SY8805_ICC_Set(ICC_SET_450mA);
        #ifdef ENABLE_PRINT_CHARGE
        debug_print("fsub_chg\n");
        #endif
    }
#endif
    else if(chargeset == CASE_HALF_CHARGE)
    {
		// Ntc_big_current_flag = false;
        // 设置恒流充电电流0.5C
		ICP_Write(SY8805_ADDR,RegAddr_SY8805_ICC ,USB_CHARGING_HALF_CURRENT) ;
        #ifdef ENABLE_PRINT_CHARGE
        printf("half_chg\n");
        #endif
    }
#if 0
    else if(chargeset == CASE_Trickle_CHARGE)
    {
        // 设置恒流充电电流0.25C
		SY8805_ICC_Set(ICC_SET_110mA);
        #ifdef ENABLE_PRINT_CHARGE
        debug_print("Trickle_chg\n");   
        #endif
    }
#endif
#if 0
    else if(chargeset == CASE_MIN_CHARGE)
    {
        // 设置恒流充电电流0.1C
		ICP_Write(SY8805_ADDR,RegAddr_SY8805_ICC ,CHARGING_MIN_CURRENT) ;
        #ifdef ENABLE_PRINT_CHARGE
        printf("min_chg\n");
        #endif
    }
#endif
    else if(chargeset == CASE_MIN_CHARGE)
    {
		// Ntc_big_current_flag = false;
		ICP_Write(SY8805_ADDR,RegAddr_SY8805_ICC ,CHARGING_MIN_CURRENT) ;
        // #ifdef ENABLE_PRINT_CHARGE
        // printf("close_chg\n");
        // #endif
    }
	if(chargeset > CASE_MIN_CHARGE && chargeset!=0xff){
		SY8805_ChargeEn(SetBit);
		printf("open_chg\n");
	}
		
	else{
		SY8805_ChargeEn(ClrBit);
		printf("close_chg\n");
	}
		
}

uint8_t Is_L_Charging(void)
{
    if(sy8805_bst_comm_en&SY8805_EN_VOL)
        return 1;
    else
        return 0;
}

uint8_t Is_R_Charging(void)
{
    if(sy8805_bst_comm_en&SY8805_EN_VOR)
        return 1;
    else
        return 0;
}




