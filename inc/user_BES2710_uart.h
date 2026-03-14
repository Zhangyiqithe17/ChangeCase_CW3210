
#include "main.h"

void Set_BES2710_Sleep(void);
void Task_BES2710_Reset(void);
void BES2710_Write_Byte(uint8_t *wdata,uint8_t length);
void BES2710_Send_Command(uint8_t cmd,uint8_t state);
void BES2710_Receive_Command(void);
void Add_Data_to_Buff(uint8_t data,uint8_t *Buff,uint8_t *Buff_addr);
void Clear_All_Data_in_Buff(uint8_t size,uint8_t *Buff,uint8_t *Buff_addr);
void Clear_Head_Data_in_Buff(uint8_t size,uint8_t *Buff);
void Clear_Head_Datas_in_Buff(uint8_t size,uint8_t *Buff,uint8_t cnt);