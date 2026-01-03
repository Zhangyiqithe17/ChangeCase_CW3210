#ifndef USER_SY8805_APP_H__
#define USER_SY8805_APP_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "user_I2C.h"
#include "main.h"
#include "user_sy8805.h"
#include "cw32l010_systick.h"

#define CASE_CLOSE_CHARGE   0   // 充电盒不充电
#define CASE_MIN_CHARGE     CASE_CLOSE_CHARGE   // 充电盒最小电流充电
// #define CASE_Trickle_CHARGE 2   // 充电盒涓流充电
#define CASE_HALF_CHARGE    1   // 充电盒半电流充电
// #define CASE_FULLSUB_CHARGE 4   // 充电盒全流-0.125C电流充电
#define CASE_FULL_CHARGE    2   // 充电盒全电流充电

//=================================================
//=================================================
//extern uint16_t SY8805_GetSenseADC( xSen_TYPE Sen_Sel);

void SY8805_VOL_DI(void);   
void SY8805_BOOST_VOL_EN(uint8_t boost_timer_en);
void SY8805_BOOST_VOL_DI(void);

void SY8805_VOR_DI(void); 
void SY8805_BOOST_VOR_EN(uint8_t boost_timer_en);
void SY8805_BOOST_VOR_DI(void);

void SY8805_BOOST_VOLR_EN(void);
void SY8805_BOOST_VOLR_DI(void);  

uint8_t SY8805_Vin_Charging(void);
uint8_t SY8805_Vin_Chargefull(void);

void SY8805_IQR_Handle(void);
void SY8805_Case_Charge_Setting(void);

extern uint8_t Is_L_Charging(void);
extern uint8_t Is_R_Charging(void);

#endif
