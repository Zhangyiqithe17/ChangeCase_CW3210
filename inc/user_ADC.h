#ifndef USER_ADC_Def_H__
#define USER_ADC_Def_H__

#include "system_cw32l010.h"
#include "interrupts_cw32l010.h"
#include "cw32l010_systick.h"
#include "cw32l010_atim.h"
#include "cw32l010_gpio.h"
#include "cw32l010_adc.h"
#include "main.h"

//#define SGL_ONE_MODE_EN           /*!< 单输入通道单次采样模式 */
#define SGL_MORE_MODE_EN            /*!< 单输入通道多次采样模式 */
//#define SGL_CONTINUOUS_MODE_EN    /*!< 单输入通道连续采样模式 */

#define ADC_RETRIEVE_POLLING        0
#define ADC_RETRIEVE_INTERRUPTION   1

#define ADC_RETRIEVE_MODE           ADC_RETRIEVE_INTERRUPTION

#ifndef ADC_RETRIEVE_MODE
#define ADC_RETRIEVE_MODE ADC_RETRIEVE_POLLING
#endif



extern void ADC_VDD_Configuartion(void);
extern void ADC_VDD_Detection(void);
extern uint16_t Get_ADC_Value(void);
extern float Get_MCU_VDD(void);
extern void ADC_Init_Configuartion(void);
void ADC_TEMP_Detection(uint16_t* valueAdc);
#endif