#ifndef USER_DETECTION_H__
#define USER_DETECTION_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "user_I2C.h"
#include "main.h"
#include "user_sy8805.h"
#include "user_sy8805_app.h"
#include "cw32l010_systick.h"
#include "user_icp_uart.h"

#define DETECTION_DEBOUNCE		6


#define USB_PLUGIN				1
#define USB_PLUGOUT				0
#define EARPHONE_IN				1
#define EARPHONE_OUT		 	0
#define DETECT_HIGH				1
#define DETECT_LOW				0

#if 0
//*20ms
#define DELAY_CASEINFO_COMMAND      50      // 入盒1秒后发送充电盒信息命令给耳机
#define DELAY_CASEINFO_COMMAND2     1       // 马上发
#define DELAY_CASEINFO_COMMAND3     150     // 3秒后发送充电盒信息命令给耳机
#define DELAY_PAIR_COMMAND          500     // 入盒10秒送读地址命令（等待发完充电盒信息命令）
#define DELAY_PAIR_COMMAND2         100//1       // 马上发
#define DELAY_RESET_COMMAND         500     // 延时10秒
#define DELAY_OPEN_COMMAND          1//150  // 1  //7
#define DELAY_CLOSE_COMMAND			1//150	// 1  //7
#define DELAY_CLOSE_COMMAND1        50     //
#define DELAY_CLOSE_COMMAND2        50     // 给耳机硬件复位完后重新给耳机送关盖指令
#define DELAY_PWROFF_COMMAND        750     // 延时15秒
#define DELAY_PWROFF_COMMAND2       250     // 延时5秒
#define EAR_TWS_WAIT_TIME			150		// 耳机TWS组队中，下一个命令需要等待3秒

#define EAR_FULL_TIME_LID_OPEN		25		// 500ms开盖，耳机满电时间
#define EAR_FULL_TIME_LID_CLOSE		200		// 4000ms关盖，耳机满电时间
#define EAR_FULL_TIME_BAT_LOW		25		// 500ms开盖，耳机停止充电时间
#define EAR_OUT_DET_TIME			5		// 100ms
#define EAR_IN_DET_TIME				5		// 100ms

#define LID_DET_TIME				5		// 100ms，开关盖防抖时间
#else
//*50ms
#define DELAY_CASEINFO_COMMAND      20      // 入盒1秒后发送充电盒信息命令给耳机
#define DELAY_CASEINFO_COMMAND2     24      // 马上发
#define DELAY_CASEINFO_COMMAND3     60     	// 3秒后发送充电盒信息命令给耳机
#define DELAY_PAIR_COMMAND          200     // 入盒10秒送读地址命令（等待发完充电盒信息命令）
#define DELAY_PAIR_COMMAND2         40//1   // 马上发
#define DELAY_RESET_COMMAND         200     // 延时10秒
#define DELAY_OPEN_COMMAND          2//60  // 1  //7
#define DELAY_CLOSE_COMMAND			2//60	// 1  //7
#define DELAY_CLOSE_COMMAND1        20     //
#define DELAY_CLOSE_COMMAND2        60//80     // 给耳机硬件复位完后重新给耳机送关盖指令
#define DELAY_PWROFF_COMMAND        300     // 延时15秒
#define DELAY_PWROFF_COMMAND2       200     // 延时10秒
#define DELAY_PWROFF_COMMAND3       240     // 延时12秒
#define DELAY_PWROFF_COMMAND4		40
#define EAR_TWS_WAIT_TIME			60		// 耳机TWS组队中，下一个命令需要等待3秒

#define EAR_FULL_TIME_LID_OPEN		10		// 500ms开盖，耳机满电时间
#define EAR_FULL_TIME_LID_CLOSE		80 //10		// 4000ms关盖，耳机满电时间
#define EAR_FULL_TIME_BAT_LOW		10		// 500ms开盖，耳机停止充电时间
#define EAR_OUT_DET_TIME			3		// 150ms
#define EAR_IN_DET_TIME				3		// 150ms
// 开关盖防抖时间一定要比耳机入仓检测防抖时间长，否则插外电复位后，不会跑开关盖流程
#define LID_DET_TIME				4		// 200ms，开关盖防抖时间
#endif

#define CLOSE_STATUS    0
#define OPEN_STATUS     1

void LED_USBCharge_Display(void);

extern void Task_USB_Scan(void);
extern void Earphone_lid_open_close_Display(void);
extern void Earphone_inout_case_Display(void);
extern void Task_Hall_Scan(void);
extern void Earphone_In_Deal(uint8_t LR_SW, uint8_t bchg_timer_rst);
extern void Earphone_Out_Deal(uint8_t EP_n);
extern void Earphone_Stop_Charge(uint8_t lrsw, uint8_t boost_timer_di);
extern void Earphone_In_And_Out_Detection(void);
extern void Send_Caseinfo_to_Earphone(void);


#endif
