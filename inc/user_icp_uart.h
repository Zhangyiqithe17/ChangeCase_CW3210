#ifndef USER_ICP_UART_H__
#define USER_ICP_UART_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "user_I2C.h"
#include "main.h"
#include "user_sy8805.h"
#include "cw32l010_systick.h"
#include "cw32l010.h"
#include "cw32l010_gpio.h"
#include "user_detection.h"
#include "cw32l010_uart.h"

#define ONEWIRE_CMD_FREEMAN		        0x91
#define ONEWIRE_CMD_SHIP_MODE	        0x7e
#define ONEWIRE_CMD_DUT_MODE	        0x6e
#define ONEWIRE_CMD_SET_BT_PAIRING      0x95
#define ONEWIRE_CMD_FAC_RESET	        0xf8
#define ONEWIRE_CMD_SINGLEWIREUPDATE	0x49
// #define ONEWIRE_CMD_BT_STATE			0xe2
#define ONEWIRE_CMD_BT_STATE			0xe6

#define ONEWIRE_CMD_GET_TWS_R_ADDR		0x71
#define ONEWIRE_CMD_ENTER_TWS_R_PAIR	0xf1
#define ONEWIRE_CMD_GET_TWS_L_ADDR		0x71
#define ONEWIRE_CMD_ENTER_TWS_L_PAIR	0xf1
#define ONEWIRE_CMD_OPEN                0xfc
#define ONEWIRE_CMD_CLOSE               0xfd
#define ONEWIRE_CMD_POWEROFF			0x3c

#define ONEWIRE_CMD_CASE_INFO           0xE0    // 送充电盒信息给耳机
#define ONEWIRE_CMD_GET_NTC_FLAG		0x7a	// 查询耳机NTC保护标志
// #define ONEWIRE_CMD_RECORDING			0xe6	// 录音

#define ONEWIRE_CMD_RECORD_KEYEVENT			0xe8 //向2710发送按键事件
#define ONEWIRE_CMD_RAIR_KEYEVENT			0xe7

#define ONEWIRE_CMD_FAC_CMD				0x11	// pc command

#define BT_CMD_KEY_STATE		0xe8//按键
#define BT_CMD_PAIR_STATE		0xe9//配对
#define BT_CMD_WAKEUP			0xea//唤醒帧
#define BT_CMD_PWR_STATE		0xeb//开机//关机
#define BT_CMD_RECORD_STATE		0xec//录制
#define BT_CMD_TRANS_STATE		0xed//翻译
#define BT_CMD_MAX				0xed

#define CMD_GET_LR_ADDR          0
#define CMD_SEND_LR_ADDR         8

#define CMD_SEND_L_OPEN          3
#define CMD_SEND_R_OPEN          4
#define CMD_SEND_LR_OPEN         7

#define CMD_SEND_L_CLOSE         5
#define CMD_SEND_R_CLOSE         6
#define CMD_SEND_LR_CLOSE        11

#define CMD_SEND_L_GET_NTC_FLAG      9
#define CMD_SEND_R_GET_NTC_FLAG      10
#define CMD_SEND_LR_GET_NTC_FLAG     19

#define CMD_SEND_L_PWROFF        12
#define CMD_SEND_R_PWROFF        13
#define CMD_SEND_LR_PWROFF       25

#define CMD_SEND_L_CASEINFO        14
#define CMD_SEND_R_CASEINFO        15
#define CMD_SEND_LR_CASEINFO       29

#define CMD_SEND_L_SINGLEWIREUPDATE        16
#define CMD_SEND_R_SINGLEWIREUPDATE        17
#define CMD_SEND_LR_SINGLEWIREUPDATE       33

#define CMD_SEND_L_SET_BT_PAIRING        20
#define CMD_SEND_R_SET_BT_PAIRING        21
#define CMD_SEND_LR_SET_BT_PAIRING       41

#define CMD_SEND_L_FAC_RESET        22
#define CMD_SEND_R_FAC_RESET        23
#define CMD_SEND_LR_FAC_RESET       45

#define CMD_SEND_L_RECORDING        26
#define CMD_SEND_R_RECORDING        27
#define CMD_SEND_LR_RECORDING       53

#define COM_SEND_L_BT_STATE			30
#define COM_SEND_R_BT_STATE			31
#define COM_SEND_LR_BT_STATE		(COM_SEND_L_BT_STATE+COM_SEND_R_BT_STATE)

#define CMD_SEND_L_FAC_CMD        	50
#define CMD_SEND_R_FAC_CMD       	51
#define CMD_SEND_LR_FAC_CMD       	(CMD_SEND_L_FAC_CMD + CMD_SEND_R_FAC_CMD)

#define CMD_SEND_BES2710_KEY		100

typedef enum en_chx_sel
{	
    OnlyCh1    	= 1, ///芯片1通道L
    OnlyCh2    	= 2, ///芯片1通道R
	Ch1AndCh2  	= 3, ///芯片1通道L and R  
	
	OnlyCh3		= 4, ///芯片2通道L
	// OnlyCh4		= 5, ///芯片2通道R
	// Ch3AndCh4  	= 6, ///芯片2通道L and R 
}en_chx_sel_t; 

// #define SY8805_COML_TX_OUT_MODE 	(COMM_TX1_ENABLE)
#define SY8805_COML_OUT_L			(COMM_TX1_SETLOW)// //PA03_SETLOW()
// #define SY8805_COMR_TX_OUT_MODE		(COMM_TX2_ENABLE)
// #define SY8805_COMR_OUT_L			(PB02_SETLOW())

#define SY8805_COML_RX_IN_MODE		(COMM_TX1_ENABLE)
#define SY8805_COMR_RX_IN_MODE		(COMM_TX2_ENABLE)


//=================================================
//=================================================
uint8_t Send_SY5501_Private_Command(en_chx_sel_t chx_sel, uint8_t sy5501_cmd);
void ICP_Backup_Status(uint8_t chn, uint8_t backup, uint8_t bcmden);
void ICP_UART_Receiver(uint8_t rbuf);
void ICP_UART_Command(uint8_t cmd_type);
void ICP_UART_ReCommand_Rst(void);
void ICP_UART_ReCommand(void);
void ICP_UART_LoopCommand(uint8_t cmd_type,uint8_t loopcnt);
uint16_t cmd_checksum(const uint8_t * buffer, uint16_t size);

void Set_BES2710_Sleep(void);
void Task_BES2710_Reset(void);
void BES2710_Send_Command(uint8_t cmd,uint8_t state);
void BES2710_Write_Byte(uint8_t *wdata,uint8_t length);
// void BES2710_Write_Byte(char *wdata,uint8_t length);
void Send_BES_ResetCommand(uint8_t swLR);

void BES2710_Receive_Command(void);
#endif