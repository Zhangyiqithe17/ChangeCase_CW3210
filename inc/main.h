/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 CW.
  * All rights reserved.</center></h2>
  *
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "system_cw32l010.h"
// #include "interrupts_cw32l010.h"
#include "cw32l010_sysctrl.h"
#include "cw32l010_gpio.h"
#include "cw32l010_uart.h"
#include "cw32l010_adc.h"
#include "user_ADC.h"
#include "cw32l010_gtim.h"
#include "user_I2C.h"
#include "user_icp_uart.h"
#include "user_gpio.h"
#include "user_ADC.h"
#include "user_sleep.h"
#include "user_LED.h"
#include "User_factory_test.h"
#include "user_debug.h"
#include "user_BES2710_uart.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */


/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */
/* USER CODE END ET */


/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */
/* USER CODE END EC */


/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */
/* USER CODE END EM */


/* Exported functions prototypes ---------------------------------------------*/
/* USER CODE BEGIN EFP */
/* USER CODE END EFP */


/* Private defines -----------------------------------------------------------*/
/* USER CODE BEGIN Private defines */
/* USER CODE END Private defines */
#define HEAD_VERSION    0   // 头版本号 2：debug      0：official
#define MAJOR_VERSION   0   // 主版本号
#define MINOR_VERSION   1   // 次版本号
#define YEAR_VERSION_CHAR    	26   // 头版本号
#define WEEK_VERSION_CHAR   	11   // 主版本号
#define OUTPUT_VERSION_CHAR   	2   // 次版本号 0：debug      1:official
// #define FAC_VERSION "AT+VC26.06.01\n"
#define RX_LEN  20

#define ENABLE_FACTORY_TEST//产测流程
#define ENABLE_FAC_TRANSLAT //透传
//********************************************
#define RegAddr_SY8805_FAULT_STA0             0x10

#define RegAddr_SY8805_LKEYRstVDD_WC  0x10
#define SY8805_LKEYRstVDD_WC    (1<<7)
#define SY8805_LKEYRstVDD_WCSt   7
#define SY8805_LKEYRstVDD_WCMAX  1

#define RegAddr_SY8805_VINPlusInRstVDD_WC  0x10
#define SY8805_VINPlusInRstVDD_WC    (1<<6)
#define SY8805_VINPlusInRstVDD_WCSt   6
#define SY8805_VINPlusInRstVDD_WCMAX  1

#define RegAddr_SY8805_WDTimeOut_WC  0x10
#define SY8805_WDTimeOut_WC    (1<<5)
#define SY8805_WDTimeOut_WCSt   5
#define SY8805_WDTimeOut_WCMAX  1

//********************************************
#define RegAddr_SY8805_FAULT_STA1             0x11

#define RegAddr_SY8805_I2C_WDT_WC  0x11
#define SY8805_I2C_WDT_WC    (1<<0)
#define SY8805_I2C_WDT_WCSt   0
#define SY8805_I2C_WDT_WCMAX  1

//********************************************
#define RegAddr_SY8805_FAULT_STA2             0x12

#define RegAddr_SY8805_VDPM_STA  0x12
#define SY8805_VDPM_STA    (1<<7)
#define SY8805_VDPM_STASt   1
#define SY8805_VDPM_STAMAX  1

#define RegAddr_SY8805_CHIP_OTP  0x12
#define SY8805_CHIP_OTP    (1<<6)
#define SY8805_CHIP_OTPSt   1
#define SY8805_CHIP_OTPMAX  1

#define RegAddr_SY8805_PMID_OCP_SHP  0x12
#define SY8805_PMID_OCP_SHP    (1<<5)
#define SY8805_PMID_OCP_SHPSt   1
#define SY8805_PMID_OCP_SHPMAX  1

#define RegAddr_SY8805_VOR_OCP  0x12
#define SY8805_VOR_OCP    (1<<4)
#define SY8805_VOR_OCPSt   1
#define SY8805_VOR_OCPMAX  1

#define RegAddr_SY8805_VOL_OCP  0x12
#define SY8805_VOL_OCP    (1<<3)
#define SY8805_VOL_OCPSt   1
#define SY8805_VOL_OCPMAX  1

#define RegAddr_SY8805_BOOSTUV  0x12
#define SY8805_BOOSTUV    (1<<2)
#define SY8805_BOOSTUVSt   1
#define SY8805_BOOSTUVMAX  1

#define RegAddr_SY8805_VINOVP  0x12
#define SY8805_VINOVP    (1<<1)
#define SY8805_VINOVPSt   1
#define SY8805_VINOVPMAX  1

#define RegAddr_SY8805_VINUV  0x12
#define SY8805_VINUV    (1<<0)
#define SY8805_VINUVSt   0
#define SY8805_VINUVMAX  1


//********************************************
#define RegAddr_SY8805_ChipSTA             0x13

#define RegAddr_SY8805_HALL  0x13
#define SY8805_HALL    (1<<5)
#define SY8805_HALLSt   5
#define SY8805_HALLMAX  1

#define RegAddr_SY8805_KEY  0x13
#define SY8805_KEY   (1<<4)
#define SY8805_KEYSt  4
#define SY8805_KEYMAX 1

#define RegAddr_SY8805_INIT_OK  0x13
#define SY8805_INIT_OK     (1<<3)
#define SY8805_INIT_OKSt    3
#define SY8805_INIT_OKMAX   1

#define RegAddr_SY8805_ChipStat  0x13
#define SY8805_ChipStat             (0x7<<0)
#define SY8805_ChipStatSt            0
#define SY8805_ChipStatMAX           0x7
#define SY8805_ChipStat_standby      0x0
#define SY8805_ChipStat_shipmode     0x1
#define SY8805_ChipStat_faultmode    0x2
#define SY8805_ChipStat_ChgTC        0x3
#define SY8805_ChipStat_ChgCC        0x4
#define SY8805_ChipStat_ChgCV        0x5
#define SY8805_ChipStat_ChgEnd       0x6
#define SY8805_ChipStat_BOOST        0x7


//********************************************
#define RegAddr_SY8805_VOX_STA             0x14

#define RegAddr_SY8805_VOR_Ioff  0x14
#define SY8805_VOR_Ioff    (1<<5)
#define SY8805_VOR_IoffSt   5
#define SY8805_VOR_IoffMAX  1

#define RegAddr_SY8805_VOL_Ioff  0x14
#define SY8805_VOL_Ioff    (1<<4)
#define SY8805_VOL_IoffSt   4
#define SY8805_VOL_IoffMAX  1

#define RegAddr_SY8805_VOR_Loadon  0x14
#define SY8805_VOR_Loadon    (1<<3)
#define SY8805_VOR_LoadonSt   3
#define SY8805_VOR_LoadonMAX  1

#define RegAddr_SY8805_VOL_Loadon  0x14
#define SY8805_VOL_Loadon    (1<<2)
#define SY8805_VOL_LoadonSt   2
#define SY8805_VOL_LoadonMAX  1

#define SY8805_VOR_LoadIn    (1<<1)
#define SY8805_VOR_LoadInSt   1
#define SY8805_VOR_LoadInMAX  1

#define RegAddr_SY8805_VOL_LoadIn  0x14
#define SY8805_VOL_LoadIn    (1<<0)
#define SY8805_VOL_LoadInSt   0
#define SY8805_VOL_LoadInMAX  1

//********************************************
#define RegAddr_SY8805_VDPM_VDD_ChgEn             0x20

#define RegAddr_SY8805_VDPM_DIS  0x20
#define SY8805_VDPM_DIS    (1<<6)
#define SY8805_VDPM_DISSt   6
#define SY8805_VDPM_DISMAX  1

#define RegAddr_SY8805_VDPM_SEL  0x20
#define SY8805_VDPM_SEL    (1<<6)
#define SY8805_VDPM_SELSt   5
#define SY8805_VDPM_SELMAX  1

#define RegAddr_SY8805_VDPM  0x20
#define SY8805_VDPM    (0x3<<4)
#define SY8805_VDPMSt   3
#define SY8805_VDPMMAX  3

//#define RegAddr_SY8805_VDD_VOL  0x20
//#define SY8805_VDD_VOL    (1<<3)
//#define SY8805_VDD_VOLSt   3
//#define SY8805_VDD_VOLMAX  1

#define RegAddr_SY8805_VDD_MODE  0x20
#define SY8805_VDD_MODE    (1<<2)
#define SY8805_VDD_MODESt   2
#define SY8805_VDD_MODEMAX  1

#define RegAddr_SY8805_VINOFF  0x20
#define SY8805_VINOFF    (1<<1)
#define SY8805_VINOFFSt   1
#define SY8805_VINOFFMAX  1

#define RegAddr_SY8805_ChgEn  0x20
#define SY8805_ChgEn    (1<<0)
#define SY8805_ChgEnSt   0
#define SY8805_ChgEnMAX  1


//********************************************
#define RegAddr_SY8805_VFLOAT             0x21
#define SY8805_VFLOAT    (0xF<<0)
#define SY8805_VFLOATSt   0
#define SY8805_VFLOATMAX  0xF

//********************************************
#define RegAddr_SY8805_ICC             0x22
#define SY8805_ICC    (0xF<<0)
#define SY8805_ICCSt   0
#define SY8805_ICCMAX  0xF


//********************************************
#define RegAddr_SY8805_ITC_ITERM             0x23

#define RegAddr_SY8805_ITC             0x23
#define SY8805_ITC    (0x7<<4)
#define SY8805_ITCSt   4
#define SY8805_ITCMAX  0x7

#define RegAddr_SY8805_ITERM             0x23
#define SY8805_ITERM    (0x7<<0)
#define SY8805_ITERMSt   0
#define SY8805_ITERMMAX  0x7

//********************************************
#define RegAddr_SY8805_VPMID           0x25

#define RegAddr_SY8805_PTM_BST_SEL  0x25
#define SY8805_PTM_BST_SEL    (3<<6)
#define SY8805_PTM_BST_SELSt   6
#define SY8805_PTM_BST_SELMAX  3

#define SY8805_VPMID    (0x3F<<0)
#define SY8805_VPMIDSt   0
#define SY8805_VPMIDMAX  0x3F

//********************************************
#define RegAddr_SY8805_I2C_WDT             0x26

#define RegAddr_SY8805_WatchDog  0x26
#define SY8805_WatchDog    (1<<2)
#define SY8805_WatchDogSt   2
#define SY8805_WatchDogMAX  1

#define RegAddr_SY8805_I2CWDT  0x26
#define SY8805_I2CWDT    (1<<1)
#define SY8805_I2CWDTSt   1
#define SY8805_I2CWDTMAX  1

#define RegAddr_SY8805_I2CRup  0x26
#define SY8805_II2CRup   (1<<0)
#define SY8805_I2CRupSt   0
#define SY8805_I2CRupMAX  1

//********************************************
#define RegAddr_SY8805_BST_COMM_EN             0x27

#define RegAddr_SY8805_Gate_Ctrl  0x27
#define SY8805_Gate_Ctrl    (1<<7)
#define SY8805_Gate_CtrlSt   7
#define SY8805_Gate_CtrlMAX  1

#define RegAddr_SY8805_VOX_DisIst  0x27
#define SY8805_VOX_DisIst    (1<<6)
#define SY8805_VOX_DisIstSt   6
#define SY8805_VOX_DisIstMAX  1

#define RegAddr_SY8805_EnCOMVOR  0x27
#define SY8805_EnCOMVOR    (1<<4)
#define SY8805_EnCOMVORSt   4
#define SY8805_EnCOMVORMAX  1

#define RegAddr_SY8805_EnCOMVOL  0x27
#define SY8805_EnCOMVOL    (1<<3)
#define SY8805_EnCOMVOLSt   3
#define SY8805_EnCOMVOLMAX  1

#define RegAddr_SY8805_EN_VOR  0x27
#define SY8805_EN_VOR    (1<<2)
#define SY8805_EN_VORSt   2
#define SY8805_EN_VORMAX  1

#define RegAddr_SY8805_EN_VOL  0x27
#define SY8805_EN_VOL    (1<<1)
#define SY8805_EN_VOLSt   1
#define SY8805_EN_VOLMAX  1

#define RegAddr_SY8805_EN_BT  0x27
#define SY8805_EN_BT    (1<<0)
#define SY8805_EN_BTSt   0
#define SY8805_EN_BTMAX  1

//********************************************
#define RegAddr_SY8805_xSen             0x31

#define RegAddr_SY8805_ENxSen    0x31
#define SY8805_SY8805_ENxSen    (1<<3)
#define SY8805_ENxSenSt   3
#define SY8805_ENxSenMAX  1

#define RegAddr_SY8805_xSenSel    0x31
#define SY8805_SY8805_xSenSel    (0x7<<0)
#define SY8805_xSenSelSt   0
#define SY8805_xSenSelMAX  0x7
#define SY8805_xSen_IVOL   0x0
#define SY8805_xSen_VBAT   0x1
#define SY8805_xSen_VIN    0x2
#define SY8805_xSen_PMID   0x3
#define SY8805_xSen_VOR    0x4
#define SY8805_xSen_VOL    0x5
#define SY8805_xSen_VDD    0x6
#define SY8805_xSen_IVOR   0x7


//********************************************
#define RegAddr_SY8805_RstWakeup             0x35

#define RegAddr_SY8805_HALL_INV  0x35
#define SY8805_HALL_INV    (1<<4)
#define SY8805_HALL_INVSt   4
#define SY8805_HALL_INVMAX  1

#define RegAddr_SY8805_HallExitShipmodeEn  0x35
#define SY8805_HallExitShipmodeEn    (1<<3)
#define SY8805_HallExitShipmodeEnSt   3
#define SY8805_HallExitShipmodeEnMAX  1

#define RegAddr_SY8805_LKeyEn  0x35
#define SY8805_LKeyEn    (1<<2)
#define SY8805_LKeyEnSt   2
#define SY8805_LKeyEnMAX  1

#define RegAddr_SY8805_EnRstVDDByWD  0x35
#define SY8805_EnRstVDDByWD    (1<<1)
#define SY8805_EnRstVDDByWDSt   1
#define SY8805_EnRstVDDByWDMAX  1

#define RegAddr_SY8805_VDDRstAsVINPlugIn  0x35
#define SY8805_VDDRstAsVINPlugIn    (1<<0)
#define SY8805_VDDRstAsVINPlugInSt   0
#define SY8805_VDDRstAsVINPlugInMAX  1

//********************************************
#define RegAddr_SY8805_VOX_Conf             0x37

#define RegAddr_SY8805_VOX_Vup  0x37
#define SY8805_VOX_Vup    (0x3<<6)
#define SY8805_VOX_VupSt   6
#define SY8805_VOX_VupMAX  0x3
#define SY8805_VOX_Vup_1P8V  0x0
#define SY8805_VOX_Vup_VDD   0x1
#define SY8805_VOX_Vup_VOXS  0x2

#define RegAddr_SY8805_VOX_Rup  0x37
#define SY8805_VOX_Rup    (0x3<<4)
#define SY8805_VOX_RupSt   4
#define SY8805_VOX_RupMAX  0x3

#define RegAddr_SY8805_COMX_Rup  0x37
#define SY8805_COMX_Rup    (0x3<<2)
#define SY8805_COMX_RupSt   2
#define SY8805_COMX_RupMAX  0x3

#define RegAddr_SY8805_DIS_ADT  0x37
#define SY8805_DIS_ADT    (0x1<<1)
#define SY8805_DIS_ADTSt   1
#define SY8805_DIS_ADTMAX  0x1

#define RegAddr_SY8805_VOX_DisAdt  0x37
#define SY8805_VOX_DisAdt    (0x1<<0)
#define SY8805_VOX_DisAdtSt   0
#define SY8805_VOX_DisAdtMAX  0x1


//********************************************
#define RegAddr_SY8805_LED             0x39

#define SY8805_LED    (0x7<<0)
#define SY8805_LEDSt   0
#define SY8805_LEDMAX  0x7
#define SY8805_LEDON_LED1 0x1
#define SY8805_LEDON_LED2 0x2
#define SY8805_LEDON_LED3 0x4

//********************************************
#define RegAddr_SY8805_IRQ_EN0             0x40

#define RegAddr_SY8805_VIN_STAT_IRQ  0x40
#define SY8805_VIN_STAT_IRQ    (1<<7)
#define SY8805_VIN_STAT_IRQSt   7
#define SY8805_VIN_STAT_IRQMAX  1

#define RegAddr_SY8805_ReChg_IRQ  0x40
#define SY8805_ReChg_IRQ    (1<<6)
#define SY8805_ReChg_IRQSt   6
#define SY8805_ReChg_IRQMAX  1

#define RegAddr_SY8805_VDPM_IRQ  0x40
#define SY8805_VDPM_IRQ    (1<<5)
#define SY8805_VDPM_IRQSt   5
#define SY8805_VDPM_IRQMAX  1

#define RegAddr_SY8805_VOX_OS_IRQ  0x40
#define SY8805_VOX_OS_IRQ    (1<<4)
#define SY8805_VOX_OS_IRQSt   4
#define SY8805_VOX_OS_IRQMAX  1

#define RegAddr_SY8805_VOxLoadStat_IRQ  0x40
#define SY8805_VOxLoadStat_IRQ    (1<<2)
#define SY8805_VOxLoadStat_IRQSt   2
#define SY8805_VOxLoadStat_IRQMAX  1

#define RegAddr_SY8805_BoostUV_IRQ  0x40
#define SY8805_BoostUV_IRQ    (1<<1)
#define SY8805_BoostUV_IRQSt   1
#define SY8805_BoostUV_IRQMAX  1

#define RegAddr_SY8805_ChipStat_IRQ  0x40
#define SY8805_ChipStat_IRQ    (1<<0)
#define SY8805_ChipStat_IRQSt   0
#define SY8805_ChipStat_IRQMAX  1

//********************************************
#define RegAddr_SY8805_IRQ_EN1             0x41

#define RegAddr_SY8805_PMID_OCP_OS_IRQ  0x41
#define SY8805_PMID_OCP_OS_IRQ    (1<<5)
#define SY8805_PMID_OCP_OS_IRQSt   5
#define SY8805_PMID_OCP_OS_IRQMAX  1

#define RegAddr_SY8805_CHIP_OTP_IRQ  0x41
#define SY8805_CHIP_OTP_IRQ    (1<<4)
#define SY8805_CHIP_OTP_IRQSt   4
#define SY8805_CHIP_OTP_IRQMAX  1

#define RegAddr_SY8805_HALL_IRQ  0x41
#define SY8805_HALL_IRQ   (1<<3)
#define SY8805_HALL_IRQSt   3
#define SY8805_HALL_IRQMAX  1

#define RegAddr_SY8805_KEY_IRQ  0x41
#define SY8805_KEY_IRQ    (1<<2)
#define SY8805_KEY_IRQSt   2
#define SY8805_KEY_IRQMAX  1

#define RegAddr_SY8805_WDTimeOut_IRQ  0x41
#define SY8805_WDTimeOut_IRQ    (1<<1)
#define SY8805_WDTimeOut_IRQSt   1
#define SY8805_WDTimeOut_IRQMAX  1

#define RegAddr_SY8805_I2CWDT_IRQ  0x41
#define SY8805_I2CWDT_IRQ    (1<<0)
#define SY8805_I2CWDT_IRQSt   0
#define SY8805_I2CWDT_IRQMAX  1

//********************************************
#define RegAddr_SY8805_I2C_CMD            0x4F

#define SY8805_I2C_CMD_EnReChg        0x11
#define SY8805_I2C_CMD_CMD_RST        0x17
#define SY8805_I2C_CMD_EnterShipmode  0xAA
#define SY8805_I2C_CMD_RstVDD         0x33

//********************************************
#define RegAddr_SY8805_WDT_RST            0x5A
#define SY8805_WDT_RST_DATA  0x94

//********************************************
#define RegAddr_SY8805_I2C_DevID            0x5B
#define SY8805_I2C_DevID_Num1   SY8805_I2C_ID
#define SY8805_I2C_DevID_Num2   SY8805_I2C_ID2


//********************************************
#define RegAddr_SY8805_UserRAM            0x5C

#define SY8805_ADDR			0x0C
#define LED_DRIVER_ADDR		0xB6

#define ENABLE_PRINT_EAR_INOUT ////////////////打印
#define ENABLE_PRINT_POGOPIN_BST

#define EP_L				0
#define EP_R				1

#define DELAY_TO_SLEEP 20//休眠时间
#define DELAY_TO_SLEEP2 40

#define RX_MAX_LEN  30
#define CMDLEN_MAX 8

#define EAR_CHARGING_10MIN              600     // 耳机充电10分钟后，后面不再执行强制充电功能
#define EAR_CHARGING_TIMESUM            7200    // 耳机充电总时间设置2小时
#define EAR_LOOPSTOP_TIMESUM            600     // 耳机停止充电后再循环充电10分钟
#define CASE_CMDFAIL_TIMESUM            120   // 送命令失败后，间隔1分钟送一次命令

#define Breath_step                 50
#define Breath_fadein_time          1200
#define Breath_fadeout_time         1500
#define Breath_fadein_delay_time    150
// #define Breath_fadeout_delay_time   200
#define Breath_fadeout_delay_time   150

#define FLASH_300ms                 (300/Breath_step)
#define FLASH_600ms                 (600/Breath_step)
#define FLASH_3000ms                (3000/Breath_step)
#define FLASH_1200ms                (1200/Breath_step) 
#define FLASH_2400ms                (2400/Breath_step)
#define FLASH_3000ms                (3000/Breath_step)
#define Breath_MAX_LIGHT            (Breath_fadein_time/Breath_step)//120/150/120-15/150-15 的公积数:7、9、8、10的公倍数

//全局宏 LED //////////////////////////////////////
typedef enum _DISPLAY_STATUS
{
	STATUS_IDLE = 0,			//off LED
	STATUS_SHORT_KEY = 1,		//on 3s red/green LED
	STATUS_OPEN_CASE = 2,   	//on 3s red/green LED
	STATUS_CLOSE_CASE = 3,		//on 10s red/green LED
	STATUS_PAIRING = 4,			//breath 10s white LED
	STATUS_USB_PLUGIN = 5,		//USB plugin, on orange LED
	STATUS_EARPHONE_PROTECT = 6,//current protect, always flash red LED
	STATUS_NTC_PROTECT = 7,             // 充电盒的NTC温度保护显示
	STATUS_EARPHONE_NTC_PROTECT = 8,   // 耳机在盒内充电时，发生NTC温度保护显示
	STATUS_EARPHONE_PAIR_OK = 9,    // 耳机在盒内配对成功灯效
	STATUS_BATTERY_ERROR = 10,		// 电池错误显示
	STATUS_EP_L_IN = 11,
	STATUS_EP_R_IN = 12,
	STATUS_EP_L_OUT = 13,
	STATUS_EP_R_OUT = 14,
	STATUS_BT_ON = 15,
	STATUS_EP_RST = 16,
	STATUS_KEY_TEST = 17,
	STATUS_BT_RECODING = 18,//25
	STATUS_BT_TRANSLATING = 19,
  	STATUS_MAX              
} DISPLAY_STATUS;

typedef enum _ENENT
{
	EVENT_IDLE,			//off LED
	EVENT_OPEN_CASE = 1,
	EVENT_CLOSE_CASE = 2,
	EVENT_EP_L_IN = 3,
	EVENT_EP_R_IN  = 4,
	EVENT_EP_L_OUT = 5,
	EVENT_EP_R_OUT = 6,
  	EVENT_MAX              
} ENENT_T;

#define LED_R   1
#define LED_B   3
#define LED_G   5
#define LED_O   4//2//4//6
#define LED_W   0
#define LED_N   7



/// @brief main.c//////////////////////////////////////
extern unsigned char ATIM_1000ms_f;
extern unsigned char ATIM_20ms_f;
extern unsigned char ATIM_50ms_f;
extern unsigned char ATIM_5ms_f;
extern unsigned char ATIM_2ms_f;
extern unsigned char ATIM_500ms_f;

/// @brief user_sy8805.c //////////////////////////////////////
#if 1
extern uint8_t sy8805_fault_sta0;
extern uint8_t sy8805_fault_sta1;
extern uint8_t sy8805_fault_sta2;
extern uint8_t sy8805_chip_sta;
extern uint8_t sy8805_vox_sta;
extern uint8_t sy8805_vdpm_vdd_chgen;
extern uint8_t sy8805_vfloat;
extern uint8_t sy8805_icc;
extern uint8_t sy8805_itc_iterm;
extern uint8_t sy8805_vpmid;
extern uint8_t sy8805_i2c_wdt;
extern uint8_t sy8805_bst_comm_en;
extern uint8_t sy8805_xsen;
extern uint8_t sy8805_rst_wakeup;
extern uint8_t sy8805_vox_conf;
extern uint8_t sy8805_led;
extern uint8_t sy8805_irq_en0;
extern uint8_t sy8805_irq_en1;
extern uint8_t sy8805_i2c_cmd;
extern uint8_t sy8805_wdt_rst;
extern uint8_t sy8805_i2c_devid;
extern uint8_t sy8805_user_ram;
#endif

extern uint8_t sy8805_st_bVbusUVL;// VBUS输入欠压信号<4.5V
extern uint8_t sy8805_st_bVbusOVP;// VBUS输入过压信号>6V
extern uint8_t sy8805_st_bBoostUV;// boostUV 异常(vbat欠压)

extern uint8_t sy8805_st_bVOL_OCP;// VOL 过流保护
extern uint8_t sy8805_st_bVOR_OCP;// VOR 过流保护
// extern uint8_t sy8805_st_bPMID_OCP_SHP;// PMID 过流保护、短路保护
// extern uint8_t sy8805_st_bCHIP_OTP;// 过热异常指示
// extern uint8_t sy8805_st_bVDPM;// VDPM 状态指示
extern uint8_t sy8805_st_bChipStat;// 系统状态指示
// extern uint8_t sy8805_st_bINIT_OK;// 芯片初始化完成状态
// extern uint8_t sy8805_st_bKeyPress;// KEY 管脚状态
extern uint8_t sy8805_st_bHallOpen;// HALL 管脚状态
extern uint8_t sy8805_st_bChgerror;// usb输入时，过压或欠压标志
extern uint8_t sy8805_st_bBoosterr;// bat欠压无法升压5V标志

extern uint8_t sy8805_st_bVOL_Loadon;// VOL 负载存在状态
extern uint8_t sy8805_st_bVOR_Loadon;// VOR 负载存在状态
extern uint8_t sy8805_st_bVOL_LoadIn;// VOL 负载插入状态
extern uint8_t sy8805_st_bVOR_LoadIn;// VOR 负载插入状态
extern uint8_t sy8805_st_bVOL_Ioff;// VOL 轻载状态
extern uint8_t sy8805_st_bVOR_Ioff;// VOR 轻载状态


/// @brief user_sy8805_app.c //////////////////////////////////////
extern uint8_t Earphone_L_Stopf;
extern uint8_t Earphone_R_Stopf;
extern uint8_t Earphone_OCPf;
extern uint8_t Earphone_stop_cnt[];
extern uint8_t Earphone_putout_count[];
extern uint16_t sy8801_boost_timer[];
extern uint8_t USBstatus;

/// @brief IIC有关//////////////////////////////////////
extern uint8_t IIC_Comm_cnt;
extern uint8_t *IIC_Send_p;
extern uint8_t IIC_Send_length;
extern uint8_t u8TransferMode;
extern uint8_t u8State;
extern uint8_t u8Senddata[];
extern uint8_t u8Senddata2[];

/// @brief user_detection.c//////////////////////////////////////
extern uint8_t Earphone_putin_f[];
extern uint8_t EP_Pair_St;
extern uint8_t Earphone_batcap[];
extern uint8_t Earphone_putin_count[];
extern float Earphone_Current[];
extern uint16_t Earphone_Current_ADC[];
extern uint8_t Earphone_charge_delay[];

#if 0//def CONFIG_ENABLE_CASEINFO_CMD
// extern uint8_t Earphone_Lcaseinfo_delay;
// extern uint8_t Earphone_Rcaseinfo_delay;
extern uint8_t Earphone_caseinfo_delay[];
////extern uint8_t Earphone_Lcaseinfo_wait;
////extern uint8_t Earphone_Rcaseinfo_wait;
#endif
#ifdef ENABLE_BES_COMMAND_TO_EARPHONE
extern uint8_t Earphone_reset_delay[];
#endif
extern uint8_t Earphone_hall_delay[];
// extern uint8_t Earphone_Lpwroff_flag;
// extern uint8_t Earphone_Rpwroff_flag;
extern uint8_t Earphone_pwroff_flag[];
extern uint16_t xEarphone_pwroff_delay[];  

extern uint8_t Earphone_L_recharge;  
extern uint8_t Earphone_R_recharge;

extern uint8_t Ntc_Protectf;
extern uint8_t Ntc_Protect_Timer;

extern uint8_t DisplayStatus;
extern uint8_t DisplayTimer;

extern uint8_t Batteryfull;
extern uint8_t Batteryfullcnt; 
extern uint8_t Batterypoweroff;
extern uint8_t Batterypoweroffcnt;
extern uint8_t Batterylow;
extern uint8_t BatterylowDelay;
extern uint8_t Batterylowcnt;
extern uint8_t Recharge_flag;

extern uint8_t Earphone_Ntc_Protectf;

extern uint8_t SleepTimer;

extern uint8_t Earphone_cmd_Fail;
extern uint16_t Earphone_cmd_Fail_time;
extern uint8_t Earphone_LRTWS_time;
extern uint8_t icp_cmdtype;
extern uint8_t Earphone_L_Addr_OK;
extern uint8_t Earphone_R_Addr_OK;
extern uint8_t UART0_rx_succ;

extern uint16_t Earphone_rechg_timer[];

extern uint8_t Hall_Status;
extern uint8_t Hall_Closecnt;
extern uint8_t Hall_Opencnt;
//////////////////////////////////////


/// @brief user_icp_uart.c //////////////////////////////////////
extern uint8_t UART0_tx_buff[];
extern uint8_t sy5501_cmdchx;
extern uint8_t sy5501_cmdbit;
extern uint8_t sy5501_cmdlen;
extern uint8_t UART0_rx_cmd;
extern uint8_t UART0_tx_flag;
extern uint8_t UART0_rx_buff[];
extern uint8_t Earphone_L_Addr[];
extern uint8_t Earphone_R_Addr[];
extern uint8_t BatteryEarPrecent;  
extern uint8_t UART0_rx_timout;
extern uint16_t UART0_rx_crc;
extern uint8_t icp_cmdcnt;
extern uint8_t icp_cmdtimer;
extern uint8_t rx_buff_num;
extern uint8_t Pair_flag;
//////////////////////////////////////

extern uint8_t chargetype;
extern uint8_t chargeset;
extern uint8_t st_temp[];
extern uint8_t LED_f;
extern uint8_t LED_Color;
extern uint8_t LED_Color_Prev;
extern uint8_t LED_Reg20_Red;
extern uint8_t LED_Reg21_Green;
extern uint8_t LED_Reg22_Blue;
extern uint8_t LED_Reg23_Red;
extern uint8_t LED_Reg24_Green;
extern uint8_t LED_Reg25_Blue;
extern uint8_t LED_Reg26_Red;
extern uint8_t LED_Reg27_Green;
extern uint8_t LED_Reg28_Blue;
extern uint8_t ep_return_buff[];
extern uint8_t bt_return_buff[];
extern uint8_t LED_Show_Time;
extern uint8_t event_state;
extern uint8_t Deteciton_BT_State;
extern uint8_t Breath_time;
extern uint8_t Middle_lightValue;
extern uint8_t Other_lightValue;
extern uint8_t flash_time;
////////////////key////////////////////
#define RECOR_KEY_PRESS() 	(SY8805_Get_Key_State() == 0)
#define RECOR_KEY_RELEASE() (SY8805_Get_Key_State() == 1)
//////////////BES2710///////////////////
extern uint8_t BES2710_Reset_f;
extern uint8_t BES2710_LOW_Time;
extern uint8_t BT_rxbuff_num;
extern uint16_t UART1_rx_crc;
extern uint8_t BT_COMM_St;
extern uint8_t BT_Pair_St;
extern uint8_t BT_PWRON_St;
extern uint8_t Cmd_2710;
extern uint8_t Sta_2710;
extern char BES2710_SendBuff[];
///////////////ADC Battery////////////////////
extern float BatteryValue;    // 电池电压值
extern uint16_t BatteryVoltage;	// 电池电压ADC值
// extern float BV_fValue;
// extern float BV_fValue1;
// extern float EPL_fValue;
// extern float EPR_fValue;
extern uint8_t BatteryPrecent;		// 电池剩余百分比
extern uint16_t BatteryPrecent2;
extern uint8_t BatteryOffsetVol;		// 插外电充电时，电池电压的虚高电压值
extern uint8_t Ntc_big_current_flag;
extern uint8_t CH_IQR_Wakeup_f;
extern uint16_t NTC_ADC_Value;//检测到的NTC端的ADC值
extern uint16_t Ntc_Res_Value;
extern float NTC_Resistor;
//////////////////factory test/////////////////////////////
extern uint8_t uart_testmode;//产测标志
extern uint8_t factory_flag;
extern uint8_t UART_interval;
extern char UART_Fac_rxbuff[];
// extern uint8_t UART_Fac_rxlen;
extern uint16_t uart_testmode_timeout;
extern uint8_t Fac_rxbuff_num;
extern uint8_t Fac_translate_buff[];
extern uint8_t Fac_translate_flag;
extern uint8_t FACTORY_RX_END;
extern uint8_t Trans_rxbuff_num;
extern uint8_t Trans_rxwait_flag;//置1表示正在等上位机发送完数据
// extern uint8_t Fac_Send_Cmd;

extern void SYSCTRL_Configuration(void);
#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT CW *****END OF FILE****/
