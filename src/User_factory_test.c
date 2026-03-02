/******************************************************************************
;  *   	@MCU				 : MC51F7424A1ZG
;  *   	@Create Date         : 2024.11.25
;  *   	@Author/Corporation  : Jack/WLT
;  *   	@Copyright           : 2024 Worldelite Corporation,All Rights Reserved.
;  *----------------------Abstract Description---------------------------------
;  *			          工厂测试程序                              		
******************************************************************************/

#include "main.h"
// #include <stdio.h>
#include <math.h>
#if 1 //def ENABLE_FACTORY_TEST
uint8_t factory_flag;
uint8_t UART_interval;
// uint8_t UART_Fac_rxlen;
uint16_t uart_testmode_timeout;

uint8_t Find_Fac_rxbuff_tpara(void)
{
    uint8_t addr = 0;
    while(UART_Fac_rxbuff[addr]){
        if(strncmp(&UART_Fac_rxbuff[addr],"=",1) != 0)
            addr++;
        else
            break;
    }
    return addr+1;
}
void at_cmd_exit_test_mode(void)
{
	uint8_t i;
	
	// 退出产测程序，跑正常程序，但是不退出电量管理状态
	SY8805_BOOST_VOLR_DI();
    uart_testmode = 0;    // 退出产测程序，跑正常程序
    factory_flag = 0;    // 清产测模式标志  
    //EEPROM_Store(); // clear factory_flag  
    for(i=0;i<RX_LEN;i++)
		UART_Fac_rxbuff[i]=0;
	UART_interval = 0;
	// UART_Fac_rxlen = 0;
    Fac_rxbuff_num = 0;
    // printf("AT+Fac-EX\n"); 
    my_printf("\nOK\n");
}

void at_cmd_udpate_exec(void)
{
    if(factory_flag == 0)
    {
		factory_flag = 1;
        // printf("AT+Fac-EN\n");
        my_printf("\nOK\n");
    }
	//Factory_TimeOut = 0;
    //EEPROM_Store(); // store factory_flag
}

/************************************************
AT+LED-0_1	para: LED0 = 1
AT+LED-0_0	para: LED0 = 0
AT+LED-1_1	para: LED1 = 1
AT+LED-1_0	para: LED1 = 0
 .........
AT+LED-9_1  para: LED0 = 1,LED1 = 1,LED2 = 1,LED3 = 1
AT+LED-9_0  para: LED0 = 0,LED1 = 0,LED2 = 0,LED3 = 0
*************************************************/
static void at_cmd_led_set(void)
{
	// uint8_t ledn = UART_Fac_rxbuff[7];
    uint8_t i,j,p;
    i = j = p = Find_Fac_rxbuff_tpara();
    // uint8_t j = Find_Fac_rxbuff_tpara();
    // uint8_t p = i;
    uint8_t c = 0;
    static uint8_t ledR = 0;
    static uint8_t ledG = 0;
    static uint8_t ledB = 0;
    uint8_t x = 0;
	// if(ledn == '1')
	// {     		
	//     if(ledonoff == '1') {
    //         Set_LEDs(LED_WHITE);  
    //         Task_Reflash_LED();
	// 		// printf("AT+L-1\n");
    //         my_printf("\nLED=1\n");
	//     }
    //     else 
    //     {
    //         Set_LEDs(LED_BLACK); 
    //         Task_Reflash_LED();
	// 		// printf("AT+L-0\n");	
    //         my_printf("\nLED=0\n");
    //     }
    // }
    // while(UART_Fac_rxbuff[i] != "," && UART_Fac_rxbuff[i] != ''){
    
    // my_printf("%s",UART_Fac_rxbuff);
    // if(UART_Fac_rxbuff[i] == "C"){
    if(strncmp(&UART_Fac_rxbuff[i],"C",1) == 0){
        //0x20~0x2F这几个寄存器是只写不读的
        my_printf("\n+MLED=%d,%d,%d\n",ledR,ledG,ledB);
        printf("\n+MLED=%d,%d,%d\n",ledR,ledG,ledB);
        return;
    }
    while((strncmp(&UART_Fac_rxbuff[i],",",1) != 0) /* && i<30*/){//0相同
        i++;
    }
    // my_printf("ttt\n");
    ledR = 0;
    ledG = 0;
    ledB = 0;
    p = i;//i==","
    i -= 1;
    for(;i>=j;i--){
        ledR += (UART_Fac_rxbuff[i] - '0') * pow(10, c);
        c++;
    }
    // my_printf("\nR=%d,%d,%d\n",ledR,i,p);
    i = j = p+1;
    c = 0;
    
////////////////////////
    // while(UART_Fac_rxbuff[i] != "," && UART_Fac_rxbuff[i] != ''){
    while((strncmp(&UART_Fac_rxbuff[i],",",1) != 0) /*&& i<30*/ ){//0相同
        i++;
    }
    p = i;
    i -= 1;
    for(;i>=j;i--){
        ledG += (UART_Fac_rxbuff[i] - '0') * pow(10, c);
        c++;
    }
    // my_printf("\nG=%d,%d,%d\n",ledG,i,p);
    i = j = p+1;
    c = 0;
/////////////////////////
    // while(UART_Fac_rxbuff[i] != "," && UART_Fac_rxbuff[i] != ''){
    while((strncmp(&UART_Fac_rxbuff[i],",",1) != 0)  /*&& i<30*/){//0相同
        i++;
    }
    p = i;
    i -= 1;
    for(;i>=j;i--){
        ledB += (UART_Fac_rxbuff[i] - '0') * pow(10, c);
        c++;
    }
    // my_printf("\nB=%d,%d,%d\n",ledB,i,p);
    // i = p+1;
    // c = 0;


    LED_Reg20_Red = LED_Reg23_Red = LED_Reg26_Red = ledR;
    LED_Reg21_Green = LED_Reg24_Green = LED_Reg27_Green = ledG;
    LED_Reg22_Blue = LED_Reg25_Blue = LED_Reg28_Blue = ledB;
    ICP_Write(LED_DRIVER_ADDR,0x20,LED_Reg20_Red);
    ICP_Write(LED_DRIVER_ADDR,0x21,LED_Reg21_Green);
    ICP_Write(LED_DRIVER_ADDR,0x22,LED_Reg22_Blue);

    ICP_Write(LED_DRIVER_ADDR,0x23,LED_Reg23_Red);
    ICP_Write(LED_DRIVER_ADDR,0x24,LED_Reg24_Green);
    ICP_Write(LED_DRIVER_ADDR,0x25,LED_Reg25_Blue);

    ICP_Write(LED_DRIVER_ADDR,0x26,LED_Reg26_Red);
    ICP_Write(LED_DRIVER_ADDR,0x27,LED_Reg27_Green);
    ICP_Write(LED_DRIVER_ADDR,0x28,LED_Reg28_Blue);
    // Task_Reflash_LED();
    my_printf("\n+MLED=%d,%d,%d\n",ledR,ledG,ledB);
    printf("\n+MLED=%d,%d,%d\n",ledR,ledG,ledB);
}

/************************************************
AT+Hall-1	para: Hall_open
AT+Hall-0	para: Hall_close
*************************************************/
static void at_cmd_hall_get(void)
{
	//read hall pin voltage
	//reply command : AT+Hall-1 or AT+Hall-0
	#if 0
	if(HALL_PIN)
    #else
    if(sy8805_st_bHallOpen)
    #endif
    {
        my_printf("\n+MHall=1\n");
        printf("\n+MHall=1\n");
	    // printf("AT+H-1\n");
    }
        
    else{
        my_printf("\n+MHall=0\n");
        printf("\n+MHall=0\n");
        // printf("AT+H-0\n");
    }
        
}

/************************************************
AT+Charge-0	para: 关闭USB对充电盒充电
AT+Charge-1	para: 使能USB对充电盒0.9C充电
AT+Charge-2	para: 使能USB对充电盒0.5C充电
AT+Charge-3	para: 使能USB对充电盒0.1C充电（***不测试)
AT+Charge-4	para: 读充电NTC电阻值
AT+Charge-5	para: 读USB NTC ADC值和CC1,CC2 ADC值
AT+Charge-6	para: 读充电盒电量
AT+Charge-7	para: 进入充电管理模式（只充电到60%~80%)
AT+Charge-8	para: 读电池ID
AT+Charge-9	para: 打开USB输入的MOS
AT+Charge-A	para: 关闭USB输入的MOS
*************************************************/
static void at_cmd_charge_set(void)
{
    // uint8_t x;
    // x = Find_Fac_rxbuff_tpara();
    uint8_t tpara = UART_Fac_rxbuff[Find_Fac_rxbuff_tpara()];
	Ntc_Protectf = 0;
	if(tpara == '0')
	{
		// printf("AT+Chg-OF\n");
        my_printf("\nChg-OF\n");
        chargetype = CASE_CLOSE_CHARGE;         
        SY8805_Case_Charge_Setting();   
#ifdef ENABLE_CASE_BATTERY_PERCENT_CONTROL
        if(uart_enterchargemode)
        {
            // 退出电量管理状态，同时退出产测程序，跑正常程序
            //uart_testmode = 0;    // 退出产测程序，跑正常程序
            //factory_flag = 0;    // 清产测模式标志
            //USBstatus.status=0;
            uart_enterchargemode=0; 
            uart_stopchargemode=0;  
            EEPROM_Store(); // clear uart_enterchargemode
        }
#endif
	}
	else if(tpara == '1')
	{	            
		// printf("AT+Chg-CH\n"); 
        my_printf("\nChg-CH\n");
        // NTC_PWR_PIN=1;
        chargetype = CASE_FULL_CHARGE;
        SY8805_Case_Charge_Setting(); 
	}
    else if(tpara == '2')
    {
        // printf("AT+Chg-HA\n");
        my_printf("\nChg-HA\n");
        chargetype = CASE_HALF_CHARGE;  
        SY8805_Case_Charge_Setting(); 
    }
#if 0
    else if(tpara == '3')
    {
        printf("AT+Chg-MI\n");  
        ICP1108_Case_Charge_Setting(CASE_MIN_CHARGE); 
    }
#endif

    // else if(tpara == '4') 
    // {        
    //     Get_NTC_Value();       
    //     printf("AT+Chg-%ld\n",Ntc_Res_Value);
    // }
    else if(tpara == '6')//读充电盒电量
    { 
        uint8_t chgbak;
        if(SY8805_Vin_Charging())
        {
            chgbak = chargetype;
            chargetype = CASE_CLOSE_CHARGE;
            SY8805_Case_Charge_Setting();
            // delay1ms(1500);
            SysTickDelay(100);
        }
        USBstatus = 0;
        // Get_Battery_EarPrecent(1);
        Get_Battery_Percent();
        // printf("AT+Chg-%d&%d\n",(int)BatteryPrecent,(int)BatteryValue);
        my_printf("\n+MCharge=%d,%d\n", (int)BatteryPrecent,(int)BatteryValue);
        printf("\n+MCharge=%d,%d\n", (int)BatteryPrecent,(int)BatteryValue);
        if(SY8805_Vin_Charging())
        {         
            chargetype = chgbak;
            SY8805_Case_Charge_Setting(); 
        }
    }
#ifdef ENABLE_CASE_BATTERY_PERCENT_CONTROL
    // else if(tpara == '6')//读充电盒电量
    // { 
    //     uint8_t chgbak;
    //     if(SY8805_Vin_Charging())
    //     {
    //         chgbak = chargetype;
    //         chargetype = CASE_CLOSE_CHARGE;
    //         SY8805_Case_Charge_Setting();
    //         delay1ms(1500);
    //     }
    //     USBstatus.status = 0;
    //     ////BatteryDispLevel = Get_Battery_level();
    //     //printf("%d\n",(int)BatteryVoltage); 
    //     //BatteryEarPrecentcnt=199;
    //     Get_Battery_EarPrecent(1);
    //     //printf("%d\n",(int)BatteryValue);
    //     printf("AT+Chg-%d&%d\n",(int)BatteryEarPrecent,(int)BatteryValue);
    //     if(SY8805_Vin_Charging())
    //     {         
    //         chargetype = chgbak;
    //         SY8805_Case_Charge_Setting(); 
    //     }
    // }
    else if(tpara == '7')//进入电量管理模式
    {       
        // printf("AT+Chg-EN\n");
        my_printf("\nChg-EN\n");
        if(SY8805_Vin_Charging())
        {
            chargetype = CASE_CLOSE_CHARGE;
        	SY8805_Case_Charge_Setting();
        	delay1ms(1500);
        }
        // 先关闭充电读一次电量等级
        USBstatus.status = 0;
        ////BatteryDispLevel = Get_Battery_level();
        //printf("%d-%d\n",(int)BatteryPrecent,(int)BatteryDispLevel); 
        //BatteryEarPrecentcnt=199;
        Get_Battery_EarPrecent(1);
        //printf("%d\n",(int)BatteryValue);
        // 打开1C充电，进入充电管理模式
         chargetype = CASE_FULL_CHARGE;
        SY8805_Case_Charge_Setting();
//        BatteryOffsetPrecent = CASE_FULLCHG_OFFSET;
//        USBstatus.status = 1;
        uart_enterchargemode=1;      
        uart_stopchargemode=0;
        EEPROM_Store(); // store uart_enterchargemode      
    }
	else if(tpara == '8')	//查询电量管理模式
	{
		// printf("AT+Chg-%d\n",(int)uart_enterchargemode);
        my_printf("\nChg=%d\n",(int)uart_enterchargemode);
	}
#endif
#if 0
	else if(tpara == '9')	//开短路
	{
		CH_SW_OUT_H;
		printf("AT+Chg-MOSON\n");
	}
	else if(tpara == 'A')//关短路
	{
		CH_SW_OUT_L;
		printf("AT+Chg-MOSOF\n");
	}
#endif
    
}
/************************************************
AT+Out5V-0	para: 使能充电盒对耳机充电
AT+Out5V-1	para: 关闭充电盒对耳机充电
AT+Out5V-2	para: 过流保护测试
AT+Out5V-3	para: 耳机截止电流测试
AT+Out5V-4	para: 读放电NTC电阻值
AT+Out5V-5	para: 耳机入盒检测
AT+Out5V-6	para: 耳机命令检测（不使用）
*************************************************/
static void at_cmd_Out5V_set(void)
{
    // int val1 = 0,val2 = 0;
#if 1    
    uint8_t tpara = UART_Fac_rxbuff[Find_Fac_rxbuff_tpara()];
	if(tpara == '0')
	{
		// printf("AT+5V-OF\n");
        my_printf("\n+MOut5V=0,1\n");
        printf("\n+MOut5V=0,1\n");
        SY8805_BOOST_VOLR_DI();
	}
	else if(tpara == '1')
	{
		// printf("AT+5V-ON\n");
        my_printf("\n+MOut5V=1,1\n");
        printf("\n+MOut5V=1,1\n");
        SY8805_BOOST_VOL_EN(0);
        SY8805_BOOST_VOR_EN(0);
	}
    else if(tpara == '2')	// 过流保护测试
	{          
        // printf("AT+5V-%d&%d\n",(int)(sy8805_st_bVOL_OCP), (int)(sy8805_st_bVOR_OCP));
        my_printf("\n+MOut5V=2,%b,%b\n", (int)sy8805_st_bVOL_OCP,(int)sy8805_st_bVOR_OCP);
        printf("\n+MOut5V=2,%b,%b\n", (int)sy8805_st_bVOL_OCP,(int)sy8805_st_bVOR_OCP);
    }
    else if(tpara == '3')
	{
	    // 截止电流测试	 
	    #if 1   
        // printf("AT+5V-%d&%d\n",(int)(sy8805_st_bVOL_Ioff), (int)(sy8805_st_bVOR_Ioff)); 
        my_printf("\n+MOut5V=3,%b,%b\n", (int)sy8805_st_bVOL_Ioff,(int)sy8805_st_bVOL_Ioff);
        printf("\n+MOut5V=3,%b,%b\n", (int)sy8805_st_bVOL_Ioff,(int)sy8805_st_bVOL_Ioff);
        #else
        printf("AT+Out5V-%d&%d\n",(int)(1), (int)(1));
        #endif
    }
    // else if(tpara == '4')
	// {
	//     Get_NTC_Value();   
    //     printf("AT+Out5V-%ld\n",Ntc_Res_Value);  
        // my_printf("\n5V4=%d\n",(int)Ntc_Res_Value);              
    // }
    else if(tpara == '5')
	{	    
        my_printf("\n+MOut5V=5,%b,%b\n",(int)(sy8805_st_bVOL_Loadon), (int)(sy8805_st_bVOR_Loadon));
        printf("\n+MOut5V=5,%b,%b\n",(int)(sy8805_st_bVOL_Loadon), (int)(sy8805_st_bVOR_Loadon));
        // printf("AT+5V-%d&%d\n",(int)(sy8805_st_bVOL_Loadon), (int)(sy8805_st_bVOR_Loadon));
    }   
	
	//else
	//	printf("AT+Out5V-ER\n");
#endif
}

//uint8_t xdata tempbuf[18];
/************************************************
AT+CASE-0_UUIDpara      para: 写UUID
AT+CASE-1               para: 读UUID
AT+CASE-2_SNpara        para：写SN
AT+CASE-3               para：读SN
AT+CASE-4               para：读充电盒版本号
AT+CASE-5               para：退出产测模式
*************************************************/
static void at_cmd_case_set(void)
{
    uint8_t tpara = UART_Fac_rxbuff[Find_Fac_rxbuff_tpara()];
    uint8_t i;
#if 0
    if(tpara == '0')
	{	  	   
        for(i=0;i<17;i++)
        {
            EEPROM_buff[EEPROM_UUID1_ADDR+i] = UART_Fac_rxbuff[10+i];
        }
		EEPROM_buff[EEPROM_UUID1_ADDR+i] = 0;
        EEPROM_Page_Erase();				    
		EEPROM_Write_Buff(EEPROM_buff, EEPROM_DATLEN_MAX);
        printf("AT+UUID-OK\n");
    }
    else if(tpara == '1')
	{
	    EEPROM_Read_Buff(EEPROM_buff, EEPROM_DATLEN_MAX);
		//for(i=0;i<17;i++)
        //{
        //    tempbuf[i] = EEPROM_buff[EEPROM_UUID1_ADDR+i];
        //}   
        //tempbuf[17]=0;
	    //printf("AT+UUID-%s\n", (char *)tempbuf);	
	    printf("AT+UUID-%s\n", (char *)&EEPROM_buff[EEPROM_UUID1_ADDR]);
    }
    else if(tpara == '2')
	{	    	    
        for(i=0;i<16;i++)
        {
            EEPROM_buff[EEPROM_SN_ADDR+i] = UART_Fac_rxbuff[10+i];
        }       
		EEPROM_buff[EEPROM_SN_ADDR+i] = 0;
        EEPROM_Page_Erase();				    
		EEPROM_Write_Buff(EEPROM_buff, EEPROM_DATLEN_MAX);
        printf("AT+SN-OK\n");
    }
    else if(tpara == '3')
	{
	    EEPROM_Read_Buff(EEPROM_buff, EEPROM_DATLEN_MAX);
		//for(i=0;i<16;i++)
        //{
        //    tempbuf[i] = EEPROM_buff[EEPROM_SN_ADDR+i];
        //}   
        //tempbuf[16]=0;
	    //printf("AT+SN-%s\n", (char *)tempbuf);
	    printf("AT+SN-%s\n", (char *)&EEPROM_buff[EEPROM_SN_ADDR]);
    }
    else if(tpara == '4')
#else
	if(tpara == '4')
#endif
	{
	    // printf(FAC_VERSION);
        my_printf("\n+MCASE=4,%d.%d.%d\n",YEAR_VERSION_CHAR,WEEK_VERSION_CHAR,OUTPUT_VERSION_CHAR);
        printf("\n+MCASE=4,%d.%d.%d\n",YEAR_VERSION_CHAR,WEEK_VERSION_CHAR,OUTPUT_VERSION_CHAR);
    }
    else if(tpara == '5')
    {
    	at_cmd_exit_test_mode();      
    }
}

/************************************************
AT+Power-0	para: 充电盒立马进入低功耗休眠
AT+Power-1	para: 充电盒立马进入船运模式
*************************************************/
static void at_cmd_Power_set(void)
{	
	// if(UART_Fac_rxbuff[9] == '0')
	{
		// printf("AT+POF\n");
        my_printf("\nOK\n");
		//SleepTimer = 0;
        Batterypoweroff = 1;
		//BatterypoweroffDelay = 0;
        Task_Sleep_Process();
	}
//	else if(UART_Fac_rxbuff[9] == '1')
//	{
//		printf("AT+Power-SHIP\n");
//        Batterypoweroff = 1;
//		//BatterypoweroffDelay = 0;
//        Task_Sleep_Process();
//	}
	//else
	//	printf("AT+Power-ER\n");
}
static void at_cmd_key_set(void)
{
    uint8_t key_state1,key_state2;
    key_state1 = !PAIR_KEY_PRESS();
    key_state2 = !RECOR_KEY_PRESS();
    // printf("AT+K-%d-%d\n",(int)key_state1,(int)key_state2);
    my_printf("\n+MKEY=%b,%b\n",(int)key_state1,(int)key_state2);
    printf("\n+MKEY=%b,%b\n",(int)key_state1,(int)key_state2);
}
#if defined(ENABLE_FAC_TRANSLAT)
void at_cmd_translate(void)
{
    // if(strncmp(&UART_Fac_rxbuff[0],"AT+Trans",8)==0)
    Fac_translate_flag = Find_Fac_rxbuff_tpara();
    my_printf("\nOK\n");
    printf("\nOK\n");
    // if(Fac_translate_flag == 0)//进入透传
    // {
    //     Fac_translate_flag = 1;
    //     // printf("\nTransin-%d-%d\n",Trans_rxbuff_num,Trans_rxwait_flag);
    //     my_printf("\nOK\n");
    // }else{//退出透传
    //     Fac_translate_flag = 0;
    //     // printf("\nTransout-%d-%d\n",Trans_rxbuff_num,Trans_rxwait_flag);
    //     my_printf("\nOK\n");
    // }
}
#endif
#define COM_SATRT_ADDR  4
void at_cmd_exec(void)
{   
    uint8_t i;
    if(strncmp(&UART_Fac_rxbuff[0],"AT+M",4))
    {
        //printf("ERROR\r\n");
		return;
    }

    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"Charge=",7)==0)   // AT+Charge-X
    {     
        at_cmd_charge_set();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"Out5V=",6)==0)   // AT+Out5V-X
    {  
        at_cmd_Out5V_set();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"LED=",4)==0)   // AT+LED-X_X
    {    
        at_cmd_led_set();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"Power=",6)==0)   // AT+Power-X
    {
        at_cmd_Power_set();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"Hall?",5)==0)   // AT+Hall?
    {
        at_cmd_hall_get();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"CASE=",5)==0)   // AT+CASE-X
    {
        at_cmd_case_set();
    }
    else 
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"KEY?",4)==0)   // AT+KEY-X
    {
        at_cmd_key_set();
    }
#if defined(ENABLE_FAC_TRANSLAT)
    else
    if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"Trans=",6)==0)
    {
        at_cmd_translate();
    }
#endif
    else if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"FacExt",6)==0){//FacExt
        uart_testmode = 0;
        for(i=0;i<RX_LEN;i++){
            UART_Fac_rxbuff[i] = 0;
        }
        Fac_rxbuff_num = 0;
        Fac_translate_flag = 0;
        my_printf("\nOK\n");
        printf("\nOK\n");
    }
    else if(strncmp(&UART_Fac_rxbuff[COM_SATRT_ADDR],"FacIn",5)==0){
        my_printf("\nOK\n");
        printf("\nOK\n");
    }
    for(i=0;i<RX_LEN;i++)
        UART_Fac_rxbuff[i]=0;
    Fac_rxbuff_num=0;
}

void at_cmd_main_loop(void)
{
	uint8_t i;
	
	if(ATIM_5ms_f)
	{
		ATIM_5ms_f = 0;
		if(Fac_rxbuff_num > 0)
    	{
    		UART_interval++;
    		//5ms check 一次，连续10ms没有收到新数据，进入命令解析
    		if(UART_interval >= 2)
    		{	
    			at_cmd_exec();       			
    			//memset(UART_Fac_rxbuff,0,RX_LEN);	
    			UART_interval = 0;
    			// UART_Fac_rxlen = 0;	                
    		}
    	}
    	else
        {   
    		UART_interval = 0;
        }
	}  
	if(factory_flag)
    {   
	    if(ATIM_20ms_f)
	    {
	        ATIM_20ms_f = 0;             
	        SY8805_IQR_Handle(); 
			if(uart_testmode_timeout)
				uart_testmode_timeout--;
			else
				at_cmd_exit_test_mode();
	    }     
		#if 0
		if(flag_1000ms)
	    {
	        flag_1000ms = 0; 
	        printf("Factory test...\n");
	    }
		#endif
	}
}

#endif

/**************************** end of file *********************************************/
