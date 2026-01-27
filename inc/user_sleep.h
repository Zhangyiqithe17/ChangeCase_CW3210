#ifndef SLEEP_Def_H__
#define SLEEP_Def_H__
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
#include "cw32l010_sysctrl.h"
#include "user_gpio.h"

void Task_Sleep_Process(void);
void Gpio_Sleep_config(void);
//void Task_Sleep_Process(u8 temp);


#endif



