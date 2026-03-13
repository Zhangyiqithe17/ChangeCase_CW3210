#ifndef USER_ADC_Def_H__
#define USER_ADC_Def_H__

#include "system_cw32l010.h"
#include "interrupts_cw32l010.h"
#include "cw32l010_systick.h"
#include "cw32l010_atim.h"
#include "cw32l010_gpio.h"
#include "cw32l010_adc.h"
#include "main.h"
#include "user_sy8805.h"

//#define SGL_ONE_MODE_EN           /*!< 单输入通道单次采样模式 */
#define SGL_MORE_MODE_EN            /*!< 单输入通道多次采样模式 */
//#define SGL_CONTINUOUS_MODE_EN    /*!< 单输入通道连续采样模式 */

#define ADC_RETRIEVE_POLLING        0
#define ADC_RETRIEVE_INTERRUPTION   1

#define ADC_RETRIEVE_MODE           ADC_RETRIEVE_INTERRUPTION

#ifndef ADC_RETRIEVE_MODE
#define ADC_RETRIEVE_MODE ADC_RETRIEVE_POLLING
#endif

//全局宏
// 请选择电池类型
//#define CASE_BAT4_45V_ENABLE                     // 使能4.45V电池
#define CASE_BAT4_4V_ENABLE                     // 使能4.40V电池
//#define CASE_BAT4_35V_ENABLE                    // 使能4.35V电池
// #define CASE_BAT4_20V_ENABLE                    // 使能4.20V电池

//------------
/*电池分配新级别：

原20%-100%重新调整电压值分配成10%-100%，新10%以下可以给耳机充电，1个灯慢闪；
原10%以下当作0%，不能给耳机充电，但是可以识别耳机出入仓，可以使耳机关机，不亮灯；
原0%以下关机不变。
*/
//#define CASE_BATTERY_NEW_LEVEL_ENABLE                  
//------------
//#define THREE_LED_ENABLE                    // 3颗LED灯
//#define FOUR_LED_ENABLE						// 4颗LED灯

// 以下是电池电压ADC值和电压值设置
#define V3P1V_BATTERY_ADC	2048// 电池3.1V
#define V3P2V_BATTERY_ADC	2104// 电池3.1V
#define LOW_BATTERY_ADC		2104// 电池3.2V  
/*	3.2V ADC	4.20V ADC
1# 	  2104		  2766
2#	  		  
3#	  
4#   
5#    
6#    
平均	        
*/
#define LOW_BATTERY_VOL			3200	// mV
#define PWROFF_BATTERY_VOL		3200	// mV
//#define V3_3V_BATTERY_ADC	2253
//#define V3_4V_BATTERY_ADC	2321
//#define V3_5V_BATTERY_ADC	2390
//#define V3_6V_BATTERY_ADC 2458
#if defined(CASE_BAT4_45V_ENABLE)
//#define FULL_BATTERY_ADC	1807//1783//  // 4.45V
//#define FULL_BATTERY_ADC	1783//  // 4.45V
#define FULL_BATTERY_ADC	1795//  // 4.45V
#define FULL_BATTERY_VOL 		4450	// mV
#elif defined(CASE_BAT4_4V_ENABLE) 
#define FULL_BATTERY_ADC	1785  // 4.40V
#define FULL_BATTERY_VOL 		4400	// mV
#elif defined(CASE_BAT4_35V_ENABLE)
#define FULL_BATTERY_ADC	1765  // 4.35V
#define FULL_BATTERY_VOL 		4350	// mV
#else
#define FULL_BATTERY_ADC	2766  // 4.2V
#define FULL_BATTERY_VOL 		4200	// mV
#endif

// 以下是不同类型电池的设置
#if 0//defined(CASE_BAT4_45V_ENABLE)

#define BAT_LEVEL0_PER	3	// <=2% // <=3.40V 1个灯闪烁/不亮灯(新UI)
//#define BAT_LEVEL0_PER	4	// <=3% // <=3.50V 1个灯闪烁/不亮灯(新UI)
//#define BAT_LEVEL0_PER	10	// 10% // <=3.60V 1个灯闪烁/不亮灯(新UI)

#define USBIN_BAT_LEVEL0    BAT_LEVEL0_PER  
#define USBIN_BAT_LEVEL1    34  // 34%  // <=3.74V 1个灯常亮，一个灯闪
#define USBIN_BAT_LEVEL2    67  // 67%  // <=3.99V 2个灯常亮，一个灯闪
								 		// <=4.45V 3个灯常亮
							
#define USBOUT_BAT_LEVEL0    BAT_LEVEL0_PER 
#define USBOUT_BAT_LEVEL1    34 // 34%  // <=3.74V 1个灯常亮
#define USBOUT_BAT_LEVEL2    67 // 67%  // <=3.99V 2个灯常亮
 								 		// <=4.45V 3个灯常亮

#define FULL_VIRTUAL_VOL1 200	// 全流，虚高180mV
#define HALF_VIRTUAL_VOL1 100	// 0.5C电流，虚高90mV

#elif defined(CASE_BAT4_4V_ENABLE) 
#define USBIN_BAT_LEVEL0    	30  // 30%  // 
#define USBIN_BAT_LEVEL1    	99  // 99%  // 

#define USBOUT_BAT_LEVEL0    	10 // 10%  // 
#define USBOUT_BAT_LEVEL1    	30 // 30%  // 

#define FULL_VIRTUAL_VOL1 140	// 全流，虚高180mV
#define HALF_VIRTUAL_VOL1 70	// 0.5C电流，虚高90mV
#elif defined(CASE_BAT4_35V_ENABLE) 

#elif defined(CASE_BAT4_20V_ENABLE) 

#define USBIN_BAT_LEVEL0    	30  // 30%  // 
#define USBIN_BAT_LEVEL1    	99  // 99%  // 

#define USBOUT_BAT_LEVEL0    	10 // 10%  // 
#define USBOUT_BAT_LEVEL1    	30 // 30%  // 

#define FULL_VIRTUAL_VOL1 140	// 全流，虚高180mV
#define HALF_VIRTUAL_VOL1 70	// 0.5C电流，虚高90mV

#endif

#define BAT_LEVEL0    	0 	
#define BAT_LEVEL1      1
#define BAT_LEVEL2      2
#define BAT_LEVEL3      3
#define BAT_LEVEL4      4	

// extern void ADC_VDD_Configuartion(void);
#define VOLTAB_MAX 	99

#define BATTERY_COUNTER_MAX         80 // 12sec
#define BATTERY_PRECENT_COUNTER_MAX	40	// 6sec
#define BATTERY_PRECENT_COUNTER_MAX2	400	// 60sec
// #define BATTERY_FULL_COUNTER_MAX    30  // 4.5sec
#define BATTERY_FULL_COUNTER_MAX    5  //300ms
#define BATTERY_IDLE_COUNTER_MAX    20  // 3sec
#define BATTERY_LOW_COUNTER_MAX     20 // 3sec
// 避免：低电耳机入盒，前五秒会给耳机充电，电压有可能会被拉低到0%，检测时间太短会误判低电关机
#define BATTERY_PWROFF_COUNTER_MAX  40	// 6sec // 
#define BATTERY_VERYLOW_COUNTER_MAX 40 // 6sec
#define NTC_15DU_COUNTER_MAX        20  // 3sec
#define NTC_PROTECT_COUNTER_MAX     20  // 3sec
#define NTC_NORMAL_COUNTER_MAX      20  // 3sec
#define NTC_PROTECT_COUNTER_MAX2    40  // 6sec
#define NTC_NORMAL_COUNTER_MAX2     20  // 3sec

#define NTC_THAN41_COUNTDOWN		400	// 60 sec	

extern void ADC_VDD_Detection(void);
extern uint16_t Get_ADC_Value(void);
extern float Get_MCU_VDD(void);
extern void ADC_Init_Configuartion(void);
void ADC_TEMP_Detection(uint16_t* valueAdc);
void Get_Battery_Percent(void);
uint16_t ADC_Get_Value(uint8_t CH);
uint16_t ADC_Get_NTC_ADC(void);//捕获CH1
uint16_t ADC_Get_FlagStatus(uint8_t CH_num);
extern void Task_Read_AD(void);
#endif