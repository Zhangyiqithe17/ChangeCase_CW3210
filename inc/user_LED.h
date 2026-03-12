#ifndef DisplayLed_Def_H__
#define DisplayLed_Def_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "main.h"

#define RED     0
#define GREEN   1
#define BLUE    2

#define LED_BLACK   0
#define LED_RED     1
#define LED_GREEN   2
#define LED_BLUE    3
#define LED_ORANGE  4
#define LED_WHITE   5
#define LED_BREATH  6

#define DISPLAY_STEP        50
#define DISPLAY_1_SEC       (1000/DISPLAY_STEP)
#define DISPLAY_3_SEC       (3000/DISPLAY_STEP)
#define DISPLAY_5_SEC       (5000/DISPLAY_STEP)
#define DISPLAY_10_SEC      (10000/DISPLAY_STEP) //200

void Task_Display_Led(void);
void Set_LEDs(uint8_t Color);
void Task_Reflash_LED(void);
void Task_Breath_LED(void);
uint8_t Get_Priority(uint8_t Display_status);
#endif

