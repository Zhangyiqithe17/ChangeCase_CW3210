
#include "user_sy8805.h"





uint8_t IIC_Writedata[2]= {0x00};
uint8_t IIC_Readdata;

#if 1
uint8_t sy8805_fault_sta0;   	// Address: offset (0x10)
uint8_t sy8805_fault_sta1;   	// Address: offset (0x11)	
uint8_t sy8805_fault_sta2;   	// Address: offset (0x12)
uint8_t sy8805_chip_sta;     	// Address: offset (0x13)
uint8_t sy8805_vox_sta;      	// Address: offset (0x14)
uint8_t sy8805_vdpm_vdd_chgen;	// Address: offset (0x20)
uint8_t sy8805_vfloat;       	// Address: offset (0x21)
uint8_t sy8805_icc;     		// Address: offset (0x22)
uint8_t sy8805_itc_iterm;    	// Address: offset (0x23)
uint8_t sy8805_vpmid;    		// Address: offset (0x25)
uint8_t sy8805_i2c_wdt;    	// Address: offset (0x26)	
uint8_t sy8805_bst_comm_en;   	// Address: offset (0x27)	
uint8_t sy8805_xsen;    		// Address: offset (0x31)
uint8_t sy8805_rst_wakeup;    	// Address: offset (0x35)
uint8_t sy8805_vox_conf;     	// Address: offset (0x37)
uint8_t sy8805_led;   			// Address: offset (0x39)
uint8_t sy8805_irq_en0;   		// Address: offset (0x40)
uint8_t sy8805_irq_en1;   		// Address: offset (0x41)
uint8_t sy8805_i2c_cmd;   		// Address: offset (0x4f)
uint8_t sy8805_wdt_rst;   		// Address: offset (0x5a)
uint8_t sy8805_i2c_devid;   	// Address: offset (0x5b)
uint8_t sy8805_user_ram;   	// Address: offset (0x5c)
#endif

uint8_t sy8805_st_bVbusUVL;// VBUS输入欠压信号<4.5V
uint8_t sy8805_st_bVbusOVP;// VBUS输入过压信号>6V
uint8_t sy8805_st_bBoostUV;// boostUV 异常(vbat欠压)

uint8_t sy8805_st_bVOL_OCP;// VOL 过流保护
uint8_t sy8805_st_bVOR_OCP;// VOR 过流保护
// uint8_t sy8805_st_bPMID_OCP_SHP;// PMID 过流保护、短路保护
// uint8_t sy8805_st_bCHIP_OTP;// 过热异常指示
// uint8_t sy8805_st_bVDPM;// VDPM 状态指示
uint8_t sy8805_st_bChipStat;// 系统状态指示
// uint8_t sy8805_st_bINIT_OK;// 芯片初始化完成状态
// uint8_t sy8805_st_bKeyPress;// KEY 管脚状态
uint8_t sy8805_st_bHallOpen;// HALL 管脚状态
uint8_t sy8805_st_bChgerror;// usb输入时，过压或欠压标志
uint8_t sy8805_st_bBoosterr;// bat欠压无法升压5V标志

uint8_t sy8805_st_bVOL_Loadon;// VOL 负载存在状态
uint8_t sy8805_st_bVOR_Loadon;// VOR 负载存在状态
uint8_t sy8805_st_bVOL_LoadIn;// VOL 负载插入状态
uint8_t sy8805_st_bVOR_LoadIn;// VOR 负载插入状态
uint8_t sy8805_st_bVOL_Ioff;// VOL 轻载状态
uint8_t sy8805_st_bVOR_Ioff;// VOR 轻载状态

static uint8_t icp_bspshort_cnt;	// pogopin短路计时器
//static uint8_t icp_bspshort_time;	// pogopin短路测试时间
static uint8_t icp_chgerr_cnt;	// 充电盒充电错误（欠压或过压）

static uint8_t icp_Bbspshort_cnt;	// 背夹pogopin短路计时器

//static uint8_t vbus_in_cnt;
static uint8_t vbus_out_cnt;

static uint8_t icp_boosterr_cnt;	// vbat欠压无法升压5V的标志计数器



extern I2C_ErrorDef I2C_MasterSendDataToSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
extern I2C_ErrorDef I2C_MasterRecDataFromSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
uint8_t ICP_Read(uint8_t reg)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    uint8_t read_Ret = 0;
    IIC_Readdata = reg; //寄存器地址
    IIC_Send_p = &IIC_Readdata;
    IIC_Send_length = 1;
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Re:%d-%d\n",send_ret,IIC_Readdata);
    return 0;
}

void ICP_Write(uint8_t reg, uint8_t wbuf)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    IIC_Send_length = 2;     // 发送的数据长度
    IIC_Writedata[0] = reg;//寄存器地址
    IIC_Writedata[1] = wbuf;//写入数值
    IIC_Send_p = &IIC_Writedata[0];
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Wr:%d\n",send_ret);
}


uint8_t IIC_TX( uint8_t reg, uint8_t wbuf)
{
	ICP_Write(reg, wbuf);
	return 1;
}

uint8_t IIC_RX( uint8_t reg, uint8_t *rbuf)
{
	(*rbuf) =  ICP_Read(reg);
	return 1;
}


/****************************************************************
 ** Function     : set SY8805 VFLOAT
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_VFLOAT_Set( VFLOAT_SET_TYPE VFLOAT_SET_NUM)
{
	ICP_Write(RegAddr_SY8805_VFLOAT ,VFLOAT_SET_NUM) ;
}

/****************************************************************
 ** Function     : set SY8805 ICC
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_ICC_Set( ICC_SET_TYPE ICC_SET_NUM )
{
  	ICP_Write(RegAddr_SY8805_ICC ,ICC_SET_NUM) ;
}

/****************************************************************
 ** Function     : set SY8805 ITC
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_ITC_Set( ITC_SET_TYPE ITC_SET_NUM )
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_ITC ,&rxdata) ;	
	rxdata = rxdata | ((ITC_SET_NUM & SY8805_ITCMAX) << SY8805_ITCSt) ;
  	return IIC_TX(RegAddr_SY8805_ITC ,ITC_SET_NUM) ;
}

/****************************************************************
 ** Function     : set SY8805 ITERM
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_ITERM_Set( ITERM_SET_TYPE ITERM_SET_NUM)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_ITERM ,&rxdata) ;	
	rxdata = rxdata | ((ITERM_SET_NUM & SY8805_ITERMMAX) << SY8805_ITERMSt) ;
  	return IIC_TX(RegAddr_SY8805_ITERM ,rxdata) ;
}

/****************************************************************
 ** Function     : set SY8805 BOOST PMID voltage
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_PMID_Set( uint16_t VPMID_mV)
{
	uint8_t  rxdata ;
	uint16_t PMID_step ;
	
	IIC_RX(RegAddr_SY8805_VPMID ,&rxdata) ;
	
	if( VPMID_mV >= SY8805_PMID_MAX )
	{
		PMID_step = 0x3C ;
	}
	else if( VPMID_mV <= SY8805_PMID_MIN )
	{
		PMID_step = 0 ;
	}
	{
		PMID_step = (VPMID_mV - SY8805_PMID_MIN + 12) / 25 ;
		if( PMID_step > 0x3C )
		{
			PMID_step = 0x3C ;
		}
	}
	
	rxdata = (rxdata & (~SY8805_VPMID)) | ((PMID_step & SY8805_VPMIDMAX)<<SY8805_VPMIDSt) ;
	return IIC_TX(RegAddr_SY8805_VPMID ,rxdata) ;
}


/****************************************************************
 ** Function     : set SY8805 BOOST/PTM mode
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_BOOST_PMID_MODE( PTM_BST_MODE_TYPE PTMMode)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_PTM_BST_SEL ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_PTM_BST_SEL)) | ((PTMMode & SY8805_PTM_BST_SELMAX)<<SY8805_PTM_BST_SELSt) ;
	
	return IIC_TX(RegAddr_SY8805_PTM_BST_SEL ,rxdata) ;
}
/****************************************************************
 ** Function     : set SY8805 VDPM
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_VDPM_Conf( VDPM_Conf_TypeDef VDPM_Mode)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_VDPM_DIS ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_VDPM)) | (VDPM_Mode.VDPM_Voltage_Set<<SY8805_VDPMSt) ;  // VDPM = 4.5V ~ 4.8V
	rxdata = (rxdata & (~SY8805_VDPM_SEL)) | (VDPM_Mode.VDPM_Sel<<SY8805_VDPM_SELSt) ;  // VIN or PMID as VDPM point
	rxdata = (rxdata & (~SY8805_VDPM_DIS)) | (VDPM_Mode.VDPM_Dis<<SY8805_VDPM_DISSt) ;  // VDPM enable
	
	return IIC_TX(RegAddr_SY8805_VDPM_DIS ,rxdata) ;
}


/****************************************************************
 ** Function     : set SY8805 VDDbypass
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_VDDbypass_En( uint8_t stat)
{
#if 0
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_VDD_MODE ,&rxdata) ;
	stat = stat & SY8805_VDD_MODEMAX ;
	rxdata = (rxdata & (~SY8805_VDD_MODE)) | (stat<<SY8805_VDD_MODESt) ;
	
	IIC_TX(RegAddr_SY8805_VDD_MODE ,rxdata) ;
#else
	sy8805_vdpm_vdd_chgen &= 0xfb;
	sy8805_vdpm_vdd_chgen |= (stat<<SY8805_VDD_MODESt);
	IIC_TX(RegAddr_SY8805_VDD_MODE ,sy8805_vdpm_vdd_chgen) ;
#endif
}

/****************************************************************
 ** Function     : set SY8805 VINOFF
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_VINOFF_En( uint8_t stat)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_VINOFF ,&rxdata) ;
	stat = stat & SY8805_VINOFFMAX ;
	rxdata = (rxdata & (~SY8805_VINOFF)) | (stat<<SY8805_VINOFFSt) ;
	
	return IIC_TX(RegAddr_SY8805_VINOFF ,rxdata) ;
}

/****************************************************************
 ** Function     : set SY8805 ChgEn
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_ChargeEn( uint8_t stat)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_ChgEn ,&rxdata) ;
	stat = stat & SY8805_ChgEnMAX ;
	rxdata = (rxdata & (~SY8805_ChgEn)) | (stat<<SY8805_ChgEnSt) ;
	
	return IIC_TX(RegAddr_SY8805_ChgEn ,rxdata) ;
}
/****************************************************************
 ** Function     : set SY8805 BOOST/PTM mode
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_WDT_En( uint8_t stat)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_WatchDog ,&rxdata) ;
	stat = stat & SY8805_WatchDogMAX ;
	rxdata = (rxdata & (~SY8805_WatchDog)) | (stat<<SY8805_WatchDogSt) ;
	
	return IIC_TX(RegAddr_SY8805_WatchDog ,rxdata) ;
}


/****************************************************************
 ** Function     : set SY8805 COMM 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_COMM_MODE_Set( COMM_SET_TypeDef  COMM_SET_SY8805)
{
	uint8_t  Reg27H_data ,Reg37H_data ;
	uint8_t  result ;
	
	IIC_RX(RegAddr_SY8805_BST_COMM_EN ,&Reg27H_data) ;
	Reg27H_data = Reg27H_data & (~SY8805_Gate_Ctrl) ;
	Reg27H_data = Reg27H_data | (((COMM_SET_SY8805.LS_Vol_Set) & SY8805_Gate_CtrlMAX)<<SY8805_Gate_CtrlSt) ;
	
	IIC_RX(RegAddr_SY8805_VOX_Conf ,&Reg37H_data) ;
	Reg37H_data = Reg37H_data & 0xFC ;
	Reg37H_data = (COMM_SET_SY8805.VOX_Vup_Set<<SY8805_VOX_VupSt) | (COMM_SET_SY8805.VOX_Rup_Set<<SY8805_VOX_RupSt) | (COMM_SET_SY8805.COMX_Rup_Set<<SY8805_COMX_RupSt) ;
	result = IIC_TX(RegAddr_SY8805_VOX_Conf ,Reg37H_data) ;
	if( result==FAIL )
	{
		return FAIL ;
	}
	
	if( (COMM_SET_SY8805.LS_Vol_Set ==  LeverShift_VOXS) || (COMM_SET_SY8805.VOX_Vup_Set == VOX_Vup_VOXS) )
	{
		Reg27H_data = Reg27H_data | SY8805_EN_BT ;
	  	result = IIC_TX(RegAddr_SY8805_BST_COMM_EN ,Reg27H_data) ;
	  	if( result==FAIL )
	  	{
		  	return FAIL ;
	  	}
	}
	
	return result ;
}


/****************************************************************
 ** Function     : set SY8805 VOX power En 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_VOX_POW_En( Stat_TYPE StaVOL, Stat_TYPE StaVOR)
{
#if 0
	uint8_t  rxdata ;
	
	StaVOL = StaVOL & 1 ;
	StaVOR = StaVOR & 1 ;
	
	IIC_RX(RegAddr_SY8805_BST_COMM_EN ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_EN_VOL)) | (StaVOL<<SY8805_EN_VOLSt) ;
	rxdata = (rxdata & (~SY8805_EN_VOR)) | (StaVOR<<SY8805_EN_VORSt) ;
	//rxdata = rxdata | SY8805_EN_BT ;
	sy8805_bst_comm_en = rxdata;
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,rxdata) ;
#else
	sy8805_bst_comm_en &= 0xf9;
	sy8805_bst_comm_en |= ((StaVOL<<SY8805_EN_VOLSt)|(StaVOR<<SY8805_EN_VORSt));
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
#endif
}
void SY8805_VOXL_POW_En( Stat_TYPE StaVOL)
{
#if 0
	uint8_t  rxdata ;
	
	StaVOL = StaVOL & 1 ;
	
	IIC_RX(RegAddr_SY8805_BST_COMM_EN ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_EN_VOL)) | (StaVOL<<SY8805_EN_VOLSt) ;
	//rxdata = rxdata | SY8805_EN_BT ;
	sy8805_bst_comm_en = rxdata;
	
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,rxdata) ;
#else
	sy8805_bst_comm_en &= 0xfd;
	sy8805_bst_comm_en |= (StaVOL<<SY8805_EN_VOLSt);
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
#endif
}
void SY8805_VOXR_POW_En( Stat_TYPE StaVOR)
{
#if 0
	uint8_t  rxdata ;
	
	StaVOR = StaVOR & 1 ;
	
	IIC_RX(RegAddr_SY8805_BST_COMM_EN ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_EN_VOR)) | (StaVOR<<SY8805_EN_VORSt) ;
	//rxdata = rxdata | SY8805_EN_BT ;
	sy8805_bst_comm_en = rxdata;
	
	return IIC_TX(RegAddr_SY8805_BST_COMM_EN ,rxdata) ;
#else
	sy8805_bst_comm_en &= 0xfb;
	sy8805_bst_comm_en |= (StaVOR<<SY8805_EN_VORSt);
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
#endif
}

/****************************************************************
 ** Function     : set SY8805 VOX comm En 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_VOX_COMM_En( Stat_TYPE StaCOML ,Stat_TYPE StaCOMR)
{
#if 0
	uint8_t  rxdata ;
	
	StaCOML = StaCOML & 1 ;
	StaCOMR = StaCOMR & 1 ;
	
	IIC_RX(RegAddr_SY8805_BST_COMM_EN ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_EnCOMVOL)) | (StaCOML<<SY8805_EnCOMVOLSt) ;
	rxdata = (rxdata & (~SY8805_EnCOMVOR)) | (StaCOMR<<SY8805_EnCOMVORSt) ;
	//rxdata = rxdata | SY8805_EN_BT ;
	
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,rxdata) ;
#else
	sy8805_bst_comm_en &= 0xe7;
	sy8805_bst_comm_en |= ((StaCOML<<SY8805_EnCOMVOLSt)|(StaCOMR<<SY8805_EnCOMVORSt));
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
#endif
}
void SY8805_VOXL_COMM_En( Stat_TYPE StaCOML)
{
	sy8805_bst_comm_en &= 0xf7;
	sy8805_bst_comm_en |= (StaCOML<<SY8805_EnCOMVOLSt);
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
}
void SY8805_VOXR_COMM_En( Stat_TYPE StaCOMR)
{
	sy8805_bst_comm_en &= 0xef;
	sy8805_bst_comm_en |= (StaCOMR<<SY8805_EnCOMVORSt);
	IIC_TX(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
}
/****************************************************************
 ** Function     : set SY8805 boost En 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_BOOST_En( Stat_TYPE boosten)
{
#if 0
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_EN_BT ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_EN_BT)) | ((boosten & SY8805_EN_BTMAX)<<SY8805_EN_BTSt) ;
	
	IIC_TX(RegAddr_SY8805_EN_BT ,rxdata) ;
#else
	sy8805_bst_comm_en &= 0xfe;
	sy8805_bst_comm_en |= boosten;
	ICP_Write(RegAddr_SY8805_BST_COMM_EN ,sy8805_bst_comm_en) ;
#endif
}
/****************************************************************
 ** Function     : set SY8805 xSen 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_xSen_En( Stat_TYPE xSenSta ,xSen_TYPE xSenChx)
{
	uint8_t  txdata ;
	
	txdata = (xSenSta & 1)<<SY8805_ENxSenSt ;
	xSenChx = xSenChx & SY8805_xSenSelMAX ;
	txdata = txdata | xSenChx ;
	
	return IIC_TX(RegAddr_SY8805_xSen ,txdata) ;
	
}
/****************************************************************
 ** Function     : set SY8805 wakeup HALL
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_HALL_WakeupShipmode( HALL_WakeupMode_TYPE HALL_Edge ,Stat_TYPE en)
{
	uint8_t rxdata ;
	
	IIC_RX(RegAddr_SY8805_HALL_INV ,&rxdata) ;
	HALL_Edge = HALL_Edge & SY8805_HALL_INVMAX ;
	rxdata = (rxdata & (~SY8805_HALL_INV)) | (HALL_Edge<<SY8805_HALL_INVSt) ;
	if( en )
	{
		rxdata = rxdata | SY8805_HALL_INV ;
	}
	else
	{
		rxdata = rxdata & (~SY8805_HALL_INV) ;
	}
	return IIC_TX(RegAddr_SY8805_HALL_INV ,rxdata) ;
}

/****************************************************************
 ** Function     : set SY8805 wakeup LKEY
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_LKEY_RstVDD( Stat_TYPE en)
{
	uint8_t rxdata ;
	
	IIC_RX(RegAddr_SY8805_LKeyEn ,&rxdata) ;
	if( en )
	{
		rxdata = rxdata | SY8805_LKeyEn ;
	}
	else
	{
		rxdata = rxdata & (~SY8805_LKeyEn) ;
	}
	return IIC_TX(RegAddr_SY8805_LKeyEn ,rxdata) ;
}

/****************************************************************
 ** Function     : set SY8805 WDT reset VDD
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_WDT_RstVDD( Stat_TYPE en)
{
	uint8_t rxdata ;
	
	IIC_RX(RegAddr_SY8805_EnRstVDDByWD ,&rxdata) ;
	if( en )
	{
		rxdata = rxdata | SY8805_EnRstVDDByWD ;
	}
	else
	{
		rxdata = rxdata & (~SY8805_EnRstVDDByWD) ;
	}
	return IIC_TX(RegAddr_SY8805_EnRstVDDByWD ,rxdata) ;
}

/****************************************************************
 ** Function     : set SY8805 VIN plus rset VDD
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_VINPlug_RstVDD( Stat_TYPE en)
{
	uint8_t rxdata ;
	
	IIC_RX(RegAddr_SY8805_VDDRstAsVINPlugIn ,&rxdata) ;
	if( en )
	{
		rxdata = rxdata | SY8805_VDDRstAsVINPlugIn ;
	}
	else
	{
		rxdata = rxdata & (~SY8805_VDDRstAsVINPlugIn) ;
	}
	return IIC_TX(RegAddr_SY8805_VDDRstAsVINPlugIn ,rxdata) ;
}



/****************************************************************
 ** Function     : set SY8805 LED 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_LED_En( uint8_t StatLED)
{
	StatLED = StatLED & SY8805_LEDMAX ;
	return IIC_TX(RegAddr_SY8805_LED ,StatLED) ;
}

/****************************************************************
 ** Function     : set SY8805 IRQ EN 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_IRQx_Config( SY8805_IRQ_EN0_TYPE SetIRQ0 ,SY8805_IRQ_EN1_TYPE SetIRQ1)
{
	uint8_t RegIRQ0 ,RegIRQ1 ,result ;
	
	//IIC_RX(RegAddr_SY8805_IRQ_EN0 ,&RegIRQ0) ;
	RegIRQ0 = (SetIRQ0.VINOK_IRQ       << SY8805_VIN_STAT_IRQSt)    |
	          (SetIRQ0.ReChg_IRQ       << SY8805_ReChg_IRQSt)       |
	          (SetIRQ0.VDPM_IRQ        << SY8805_VDPM_IRQSt)        |
	          (SetIRQ0.VOX_OS_IRQ      << SY8805_VOX_OS_IRQSt)      |
	          (SetIRQ0.VOxLoadStat_IRQ << SY8805_VOxLoadStat_IRQSt) |
	          (SetIRQ0.BoostUV_IRQ     << SY8805_BoostUV_IRQSt)     |
	          (SetIRQ0.ChipStat_IRQ    << SY8805_ChipStat_IRQSt)    ;
	result = IIC_TX(RegAddr_SY8805_IRQ_EN0 ,RegIRQ0) ;
	if( result==FAIL )
	{
		return FAIL ;
	}
	
	//IIC_RX(RegAddr_SY8805_IRQ_EN1 ,&RegIRQ1) ;
	RegIRQ1 = (SetIRQ1.PMID_OCP_OS_IRQ << SY8805_PMID_OCP_OS_IRQSt) |
	          (SetIRQ1.CHIP_OTP_IRQ    << SY8805_CHIP_OTP_IRQSt)    |
	          (SetIRQ1.HALL_IRQ        << SY8805_HALL_IRQSt)        |
	          (SetIRQ1.KEY_IRQ         << SY8805_KEY_IRQSt)         |
	          (SetIRQ1.WDTimeOut_IRQ   << SY8805_WDTimeOut_IRQSt)   |
	          (SetIRQ1.I2CWDT_IRQ      << SY8805_I2CWDT_IRQSt)      ;
	return IIC_TX(RegAddr_SY8805_IRQ_EN1 ,RegIRQ1) ;
}

/****************************************************************
 ** Function     : set SY8805 I2C_CMD 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_I2C_CMD( I2C_CMD_TYPE cmd)
{
	return IIC_TX(RegAddr_SY8805_I2C_CMD ,cmd) ;
}

/****************************************************************
 ** Function     : set SY8805 WDT RST 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_WDT_RST(void)
{
	return IIC_TX(RegAddr_SY8805_WDT_RST ,SY8805_WDT_RST_DATA) ;
}

/****************************************************************
 ** Function     : set SY8805 VOX Disable ADT (OUT LOW)
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_VOX_Disable_ADT( Stat_TYPE DIS_ADT)
{
	uint8_t  rxdata ;
	
	IIC_RX(RegAddr_SY8805_DIS_ADT ,&rxdata) ;
	rxdata = (rxdata & (~SY8805_DIS_ADT)) | (DIS_ADT<<SY8805_DIS_ADTSt) ;
	
	return IIC_TX(RegAddr_SY8805_DIS_ADT ,rxdata) ;
}

/****************************************************************
 ** Function     : get SY8805 Hall state 
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
uint8_t SY8805_Get_Hall_State(void)
{
	if(ICP_Read(RegAddr_SY8805_ChipSTA) & SY8805_HALL)
		return 1;
	else 
		return 0;
}

/****************************************************************
 ** Function     : Initial SY8805
 ** input para   :
 ** output para  :
 ** return value :
 ** description  :
*****************************************************************/
void SY8805_InitFun(void)
{
	//SY8805_IRQ_EN0_TYPE xdata SetIRQ0 ;
	//SY8805_IRQ_EN1_TYPE xdata SetIRQ1 ;
	//COMM_SET_TypeDef xdata COMM_SET_SY8805 ;
	//VDPM_Conf_TypeDef xdata VDPM_Mode_SY8805 ;
	
	uint8_t rxdata ;
	rxdata = ICP_Read(RegAddr_SY8805_I2C_DevID) ;
	if(rxdata != 0x06)
	{
		//printf("err devid=%x\n", (int)rxdata);
		return;
	}
	//rxdata = ICP_Read(RegAddr_SY8805_INIT_OK) ;
	//if(rxdata & SY8805_INIT_OK)
	//{
	//	printf("init ok\n");
	//	return;
	//}
	
	// config IRQ even
#if 0
	SetIRQ0.VINOK_IRQ       = SetBit ;
	SetIRQ0.ReChg_IRQ       = ClrBit ;  // ReChg_IRQ must be 0 for all application
	SetIRQ0.VDPM_IRQ        = SetBit ;
	SetIRQ0.VOX_OS_IRQ      = SetBit ;
	//bit3 nouse
	SetIRQ0.VOxLoadStat_IRQ = SetBit ;
	SetIRQ0.BoostUV_IRQ     = SetBit ;
	SetIRQ0.ChipStat_IRQ    = SetBit ;

	//bit7 nouse
	//bit6 nouse
	SetIRQ1.PMID_OCP_OS_IRQ = SetBit ;
	SetIRQ1.CHIP_OTP_IRQ    = SetBit ;
	SetIRQ1.HALL_IRQ        = SetBit ;
	SetIRQ1.KEY_IRQ         = ClrBit ;
	SetIRQ1.WDTimeOut_IRQ   = ClrBit ;
	SetIRQ1.I2CWDT_IRQ      = ClrBit ;
	SY8805_IRQx_Config(SetIRQ0 ,SetIRQ1) ;
#else
	// if(devid == SY8805_DEV0)
	{
		ICP_Write(RegAddr_SY8805_IRQ_EN0, 0xf7);//0xb7
		ICP_Write(RegAddr_SY8805_IRQ_EN1, 0x38);
	}
	// else
	// {
	// 	ICP_Write(RegAddr_SY8805_IRQ_EN0, 0xf7);//0xb7
	// 	ICP_Write(RegAddr_SY8805_IRQ_EN1, 0x30);
	// }
#endif
	// enable WDT
	//SY8805_WDT_En(DISABLE) ; //default wdt close

	// if(devid == SY8805_DEV0)
	{
		// VDPM
		//VDPM_Mode_SY8805.VDPM_Dis = ClrBit ;
		//VDPM_Mode_SY8805.VDPM_Sel = VDPM_VIN ;
		//VDPM_Mode_SY8805.VDPM_Voltage_Set = VDPM_4P5V ;
		//SY8805_VDPM_Conf(VDPM_Mode_SY8805) ;
		ICP_Write(RegAddr_SY8805_VDPM_VDD_ChgEn, 0x20); // VDPM_VIN, VDPM_4P5V
		sy8805_vdpm_vdd_chgen = 0x20;
			
		// config VFLOAT ,ICC ,ITC ,ITERM ,PMID
		//SY8805_VFLOAT_Set(VFLOAT_SET_4200mV);  // VFLOAT
		ICP_Write(RegAddr_SY8805_VFLOAT, VFLOAT_SET_4200mV);
		//SY8805_ICC_Set(ICC_SET_40mA);  // ICC
		ICP_Write(RegAddr_SY8805_ICC, ICC_SET_40mA);
		//SY8805_ITC_Set(ITC_SET_20mA);
		//SY8805_ITERM_Set(ITERM_SET_50mA);
		ICP_Write(RegAddr_SY8805_ITC_ITERM, ITERM_SET_50mA);
		//SY8805_PMID_Set(4600);  // PMID = 4600 mV
		// enable BOOST auto switch to PTM
		//SY8805_BOOST_PMID_MODE(AutoPTM) ;
		ICP_Write(RegAddr_SY8805_VPMID, 0x34);// AutoPTM, 0x24 PMID=4.6V 0x34 5V
	
		// enable HALL 0->1 edge wakeup shipmode
		//SY8805_HALL_WakeupShipmode(HALL_PosEdge ,SetBit) ;
		// enable LKEY reset VDD and wakeup shipmode
		//SY8805_LKEY_RstVDD(SetBit) ;
		// enable reset VDD by VIN plug in 
		//SY8805_VINPlug_RstVDD(SetBit) ;
		ICP_Write(RegAddr_SY8805_RstWakeup, 0x09);
	}
#if 0
	// enable COMM mode
	COMM_SET_SY8805.LS_Vol_Set   = LeverShift_1P8V ;  // Gate_Ctrl = 1.8V
	COMM_SET_SY8805.COMX_Rup_Set = COMX_Rup_2K ;  // COMX_Rup = 2K
	COMM_SET_SY8805.VOX_Vup_Set  = VOX_Vup_VDD ;  // VOX_Vup = VDD
	//COMM_SET_SY8805.VOX_Vup_Set  = VOX_Vup_1P8V ;  // VOX_Vup = 1.8V
	COMM_SET_SY8805.VOX_Rup_Set  = VOX_Rup_10K ;  // VOX_Rup = 10K
	SY8805_COMM_MODE_Set(COMM_SET_SY8805) ;
	rxdata = ICP_Read(RegAddr_SY8805_BST_COMM_EN) ;
	printf("reg_0x27=%x\n", (int)rxdata);
	rxdata = ICP_Read(RegAddr_SY8805_VOX_Conf) ;
	printf("reg_0x37=%x\n", (int)rxdata);
#else
	ICP_Write(RegAddr_SY8805_VOX_Conf, 0x74);
	sy8805_bst_comm_en = 0;
#endif
}










