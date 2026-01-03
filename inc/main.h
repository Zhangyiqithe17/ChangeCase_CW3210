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

#include "system_cw32l010.h"
// #include "interrupts_cw32l010.h"
#include "cw32l010_sysctrl.h"
#include "cw32l010_gpio.h"
#include "cw32l010_uart.h"
#include "cw32l010_adc.h"
#include "user_ADC.h"
#include "cw32l010_gtim.h"
#include "user_I2C.h"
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
#if 1
extern uint8_t sy8805_fault_sta0[2];
extern uint8_t sy8805_fault_sta1[2];
extern uint8_t sy8805_fault_sta2[2];
extern uint8_t sy8805_chip_sta[2];
extern uint8_t sy8805_vox_sta[2];
extern uint8_t sy8805_vdpm_vdd_chgen[2];
extern uint8_t sy8805_vfloat[2];
extern uint8_t sy8805_icc[2];
extern uint8_t sy8805_itc_iterm[2];
extern uint8_t sy8805_vpmid[2];
extern uint8_t sy8805_i2c_wdt[2];
extern uint8_t sy8805_bst_comm_en[2];
extern uint8_t sy8805_xsen[2];
extern uint8_t sy8805_rst_wakeup[2];
extern uint8_t sy8805_vox_conf[2];
extern uint8_t sy8805_led[2];
extern uint8_t sy8805_irq_en0[2];
extern uint8_t sy8805_irq_en1[2];
extern uint8_t sy8805_i2c_cmd[2];
extern uint8_t sy8805_wdt_rst[2];
extern uint8_t sy8805_i2c_devid[2];
extern uint8_t sy8805_user_ram[2];
#endif

extern uint8_t sy8805_st_bVbusUVL[2];// VBUS输入欠压信号<4.5V
extern uint8_t sy8805_st_bVbusOVP[2];// VBUS输入过压信号>6V
extern uint8_t sy8805_st_bBoostUV[2];// boostUV 异常(vbat欠压)

extern uint8_t sy8805_st_bVOL_OCP[2];// VOL 过流保护
extern uint8_t sy8805_st_bVOR_OCP[2];// VOR 过流保护
// extern uint8_t sy8805_st_bPMID_OCP_SHP[2];// PMID 过流保护、短路保护
// extern uint8_t sy8805_st_bCHIP_OTP[2];// 过热异常指示
// extern uint8_t sy8805_st_bVDPM[2];// VDPM 状态指示
extern uint8_t sy8805_st_bChipStat[2];// 系统状态指示
// extern uint8_t sy8805_st_bINIT_OK[2];// 芯片初始化完成状态
// extern uint8_t sy8805_st_bKeyPress[2];// KEY 管脚状态
extern uint8_t sy8805_st_bHallOpen[2];// HALL 管脚状态
extern uint8_t sy8805_st_bChgerror[2];// usb输入时，过压或欠压标志
extern uint8_t sy8805_st_bBoosterr[2];// bat欠压无法升压5V标志

extern uint8_t sy8805_st_bVOL_Loadon[2];// VOL 负载存在状态
extern uint8_t sy8805_st_bVOR_Loadon[2];// VOR 负载存在状态
extern uint8_t sy8805_st_bVOL_LoadIn[2];// VOL 负载插入状态
extern uint8_t sy8805_st_bVOR_LoadIn[2];// VOR 负载插入状态
extern uint8_t sy8805_st_bVOL_Ioff[2];// VOL 轻载状态
extern uint8_t sy8805_st_bVOR_Ioff[2];// VOR 轻载状态

/// @brief IIC有关
extern uint8_t IIC_Comm_cnt;
extern uint8_t *IIC_Send_p;
extern uint8_t IIC_Send_length;
extern uint8_t u8TransferMode;
extern uint8_t u8State;
extern uint8_t u8Senddata[];
extern uint8_t u8Senddata2[];



#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */

/************************ (C) COPYRIGHT CW *****END OF FILE****/
