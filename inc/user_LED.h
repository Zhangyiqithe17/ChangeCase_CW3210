#ifndef DisplayLed_Def_H__
#define DisplayLed_Def_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "main.h"


void Task_Display_Led(void);
void Set_LEDs(uint8_t LED1,uint8_t LED2,uint8_t LED3);
#endif

