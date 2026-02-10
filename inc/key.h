#ifndef Key_Def_H__
#define Key_Def_H__

#include "system_cw32l010.h"
#include "interrupts_cw32l010.h"
#include "cw32l010_systick.h"
#include "cw32l010_atim.h"
#include "cw32l010_gpio.h"
#include "user_I2C.h"
#include "user_sy8805.h"
#include "main.h"
#include "cw32l010_uart.h"
#include "user_icp_uart.h"
#if 1

//全局宏
// *20ms
#define KEY_DEBOUNCE				3
#define KEY_LONG_PRESS				100		// 2sec
#define KEY_ULTRA_LONG_PRESS 		250		// 5sec
#define KEY_ULTRA_LONG_LONG_PRESS 	500	    // 10sec

#define NO_KEY						0
#define SHORT_KEY					1
#define	LONG_KEY					2
#define ULTRA_LONG_KEY				3
#define ULTRA_LONG_LONG_KEY			4

#define  KEY_CLICK_INTERVAL     	20	// 连续键的间隔时间*20ms
#define  DOUBLECLICK_KEY        	5
#define  THREECLICK_KEY         	6
#define  FOURCLICK_KEY          	7
#define  FIVECLICK_KEY          	8
#define  SIXCLICK_KEY           	9
#define  SEVENCLICK_KEY         	10

#define  LONG_RELEASEKEY        	11
#define  ULTRALONG_RELEASEKEY   	12
#define  ULTRALONGLONG_RELEASEKEY   13

#define  MUTIL_KEY_VALUE        18

//全局变量
// extern unsigned  int KeyCounter = 0;
// extern uint8_t KeyValue = 0;
// extern uint8_t eKey_Click_Count = 0;
// extern uint8_t eKey_Release_Count = 0;
// extern uint8_t eKey_Last_Value = 0;

void Key_Scan(void);
extern void Task_Key_Process(void);

#endif

#endif


