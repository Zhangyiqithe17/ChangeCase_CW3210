/******************************************************************************
;  *   	@MCU				 : MC51F003A4
;  *   	@Create Date         : 2020.12.21
;  *   	@Author/Corporation  : Jack/WLT
;  *   	@Copyright           : 2020 Worldelite Corporation,All Rights Reserved.
;  *----------------------Abstract Description---------------------------------
;  *			          ����                              		
******************************************************************************/

#ifndef FACTORY_TEST_H__
#define FACTORY_TEST_H__
#include "main.h"
#include "user_LED.h"
#include "user_my_printf.h"
#if 1//def ENABLE_FACTORY_TEST

extern void at_cmd_exit_test_mode(void);
extern void at_cmd_udpate_exec(void);
extern void at_cmd_exec(void);
extern void at_cmd_main_loop(void);

#endif  /*end of ENABLE_FACTORY_TEST*/
#endif

/**************************** end of file *********************************************/

