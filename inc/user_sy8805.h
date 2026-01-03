#ifndef USER_SY8805_H__
#define USER_SY8805_H__

#include "cw32l010_i2c.h"
#include "interrupts_cw32l010.h"
#include "key.h"
#include "user_I2C.h"
#include "main.h"

uint8_t ICP_Read(uint8_t reg);
void ICP_Write(uint8_t reg, uint8_t wbuf);

#endif


