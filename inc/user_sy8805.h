#ifndef USER_SY8805_H__
#define USER_SY8805_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "user_I2C.h"
#include "main.h"

typedef enum
{
	ClrBit = 0 ,
	SetBit = 1 
}Stat_TYPE ;


typedef enum
{
  VDPM_4P5V  = 0,
  VDPM_4P6V  = 1,
  VDPM_4P7V  = 2,
  VDPM_4P8V  = 3,
} VDPM_Voltage_TYPE ;

typedef enum
{
  VDPM_PMID  = 0,
  VDPM_VIN   = 1,
} VDPM_FB_TYPE ;

typedef struct
{
	Stat_TYPE           VDPM_Dis         ;
	VDPM_FB_TYPE        VDPM_Sel         ;
	VDPM_Voltage_TYPE   VDPM_Voltage_Set ;
}VDPM_Conf_TypeDef ;

typedef enum
{
  VFLOAT_SET_4000mV  = 0,
  VFLOAT_SET_4050mV  = 1,
  VFLOAT_SET_4100mV  = 2,
  VFLOAT_SET_4150mV  = 3,
  VFLOAT_SET_4200mV  = 4,
  VFLOAT_SET_4250mV  = 5,
  VFLOAT_SET_4275mV  = 6,
  VFLOAT_SET_4300mV  = 7,
  VFLOAT_SET_4325mV  = 8,
  VFLOAT_SET_4350mV  = 9,
  VFLOAT_SET_4375mV  = 0xA,
  VFLOAT_SET_4400mV  = 0xB,
  VFLOAT_SET_4425mV  = 0xC,
  VFLOAT_SET_4450mV  = 0xD,
  VFLOAT_SET_4475mV  = 0xE,
  VFLOAT_SET_4500mV  = 0xF
} VFLOAT_SET_TYPE ;

typedef enum
{
  ICC_SET_40mA   = 0,
  ICC_SET_100mA  = 1,
  ICC_SET_150mA  = 2,
  ICC_SET_200mA  = 3,
  ICC_SET_250mA  = 4,
  ICC_SET_300mA  = 5,
  ICC_SET_350mA  = 6,
  ICC_SET_400mA  = 7,
  ICC_SET_500mA  = 8,
  ICC_SET_600mA  = 9,
  ICC_SET_700mA  = 0xA,
  ICC_SET_800mA  = 0xB,
  ICC_SET_900mA  = 0xC,
  ICC_SET_1000mA = 0xD,
  ICC_SET_1200mA = 0xE,
  ICC_SET_1500mA = 0xF
} ICC_SET_TYPE ;

typedef enum
{
	ITC_SET_20mA = 0 ,
	ITC_SET_30mA = 1 ,
	ITC_SET_40mA = 2 ,
	ITC_SET_50mA = 3 ,
	ITC_SET_60mA = 4 ,
	ITC_SET_70mA = 5 ,
	ITC_SET_80mA = 6 ,
	ITC_SET_90mA = 7 
	
}ITC_SET_TYPE ;

typedef enum
{
	ITERM_SET_20mA = 0 ,
	ITERM_SET_30mA = 1 ,
	ITERM_SET_40mA = 2 ,
	ITERM_SET_50mA = 3 ,
	ITERM_SET_60mA = 4 ,
	ITERM_SET_70mA = 5 ,
	ITERM_SET_80mA = 6 ,
	ITERM_SET_100mA = 7  
	
}ITERM_SET_TYPE ;


typedef enum
{
	AutoPTM    = 0 ,
	ForcePTM   = 1 , 
	ForceBOOST = 2 , 
}PTM_BST_MODE_TYPE ;

//typedef enum {DISABLE = 0, ENABLE = !DISABLE} FunState;

typedef enum
{
	LeverShift_1P8V = 0 ,
	LeverShift_VOXS = 1 
}Gate_Ctrl_TYPE ;

typedef enum
{
	VOX_Vup_1P8V = 0 ,
	VOX_Vup_VDD  = 1 ,
	VOX_Vup_VOXS = 2
}VOX_Vup_TYPE ;

typedef enum
{
	VOX_Rup_Floating = 0 ,
	VOX_Rup_2K       = 1 ,
	VOX_Rup_5K       = 2 ,
	VOX_Rup_10K      = 3
}VOX_Rup_TYPE ;

typedef enum
{
	VCOMX_Rup_Floating = 0 ,
	COMX_Rup_2K        = 1 ,
	COMX_Rup_5K        = 2 ,
	COMX_Rup_10K       = 3
}COMX_Rup_TYPE ;

typedef struct
{
	Gate_Ctrl_TYPE  LS_Vol_Set   ;
	VOX_Vup_TYPE    VOX_Vup_Set  ;
	VOX_Rup_TYPE    VOX_Rup_Set  ;
	COMX_Rup_TYPE   COMX_Rup_Set ;
}COMM_SET_TypeDef ;

typedef enum
{
	xSen_IVOL = 0 ,
	xSen_VBAT = 1 ,
	xSen_VIN  = 2 ,
	xSen_PMID = 3 ,
	xSen_VOR  = 4 ,
	xSen_VOL  = 5 ,
	xSen_VDD  = 6 ,
	xSen_IVOR = 7
}xSen_TYPE ;

typedef enum
{
	HALL_PosEdge = 0 ,
	HALL_NegEdge = 1
}HALL_WakeupMode_TYPE ;


typedef struct
{
	Stat_TYPE VINOK_IRQ       ;
	Stat_TYPE ReChg_IRQ       ;
	Stat_TYPE VDPM_IRQ        ;
	Stat_TYPE VOX_OS_IRQ      ;
	Stat_TYPE NC_Bit          ;
	Stat_TYPE VOxLoadStat_IRQ ;
	Stat_TYPE BoostUV_IRQ     ;
	Stat_TYPE ChipStat_IRQ    ;
}SY8805_IRQ_EN0_TYPE ;

typedef struct
{
	Stat_TYPE NC_Bit7         ;
	Stat_TYPE NC_Bit6         ;
	Stat_TYPE PMID_OCP_OS_IRQ ;
	Stat_TYPE CHIP_OTP_IRQ    ;
	Stat_TYPE HALL_IRQ        ;
	Stat_TYPE KEY_IRQ         ;
	Stat_TYPE WDTimeOut_IRQ   ;
	Stat_TYPE I2CWDT_IRQ      ;
}SY8805_IRQ_EN1_TYPE ;

typedef enum
{
	I2C_CMD_EnReChg = 0x11 ,
	I2C_CMD_CMD_RST = 0x17 ,
	I2C_CMD_EnterShipmode = 0xAA ,
	I2C_CMD_RstVDD = 0x33
}I2C_CMD_TYPE ;

#define SY8805_PMID_MAX 5200
#define SY8805_PMID_MIN 3700

#define FAIL                1
#define PASS                0

// #define USB_CHARGING_FULL_CURRENT		ICC_SET_500mA	// USB充电全流（大于15度）
// #define USB_CHARGING_HALF_CURRENT		ICC_SET_250mA	// USB充电半流（小于15度）
#define USB_CHARGING_FULL_CURRENT		ICC_SET_600mA	// USB充电全流（大于15度）
#define USB_CHARGING_HALF_CURRENT		ICC_SET_300mA	// USB充电半流（小于15度）
#define CHARGING_MIN_CURRENT			ICC_SET_40mA	// 充电最小电流


// uint8_t ICP_Read(uint8_t reg);
// void ICP_Write(uint8_t reg, uint8_t wbuf);
uint8_t ICP_Read(uint8_t Addr,uint8_t reg);
void ICP_Write(uint8_t Addr,uint8_t reg, uint8_t wbuf);

uint16_t SY8805_GetSenseADC(xSen_TYPE Sen_Sel);
void SY8805_ICC_Set( ICC_SET_TYPE ICC_SET_NUM ) ;
void SY8805_VFLOAT_Set( VFLOAT_SET_TYPE VFLOAT_SET_NUM) ;
uint8_t SY8805_PMID_Set( uint16_t VPMID_mV) ;
uint8_t SY8805_BOOST_PMID_MODE( PTM_BST_MODE_TYPE PTMMode) ;
uint8_t SY8805_VDPM_Conf( VDPM_Conf_TypeDef VDPM_Mode) ;
void SY8805_VDDbypass_En( uint8_t stat) ;
uint8_t SY8805_VINOFF_En( uint8_t stat) ;
uint8_t SY8805_ChargeEn( uint8_t stat) ;
uint8_t SY8805_WDT_En( uint8_t stat) ;
uint8_t SY8805_COMM_MODE_Set( COMM_SET_TypeDef  COMM_SET_SY8805) ;
void SY8805_VOX_POW_En( Stat_TYPE StaCOML ,Stat_TYPE StaCOMR) ;
void SY8805_VOXL_POW_En( Stat_TYPE StaVOL);
void SY8805_VOXR_POW_En( Stat_TYPE StaVOR);
void SY8805_VOX_COMM_En( Stat_TYPE StaCOML ,Stat_TYPE StaCOMR);
void SY8805_VOXL_COMM_En( Stat_TYPE StaCOML);
void SY8805_VOXR_COMM_En( Stat_TYPE StaCOMR);
void SY8805_BOOST_En( Stat_TYPE boosten) ;
uint8_t SY8805_xSen_En( Stat_TYPE xSenSta ,xSen_TYPE xSenChx) ;
uint8_t SY8805_HALL_WakeupShipmode( HALL_WakeupMode_TYPE HALL_Edge ,Stat_TYPE en) ;
uint8_t SY8805_LKEY_RstVDD( Stat_TYPE en) ;
uint8_t SY8805_WDT_RstVDD( Stat_TYPE en) ;
uint8_t SY8805_VINPlug_RstVDD( Stat_TYPE en) ;
uint8_t SY8805_LED_En( uint8_t StatLED) ;
uint8_t SY8805_IRQx_Config( SY8805_IRQ_EN0_TYPE SetIRQ0 ,SY8805_IRQ_EN1_TYPE SetIRQ1) ;
uint8_t SY8805_I2C_CMD( I2C_CMD_TYPE cmd) ;
uint8_t SY8805_WDT_RST(void) ;
uint8_t SY8805_VOX_Disable_ADT( Stat_TYPE DIS_ADT);
uint8_t SY8805_Get_Hall_State(void);
uint8_t SY8805_Get_Key_State(void);
void SY8805_InitFun(void) ;
#endif


