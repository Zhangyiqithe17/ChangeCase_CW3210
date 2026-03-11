/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    interrupts.c
  * @brief   Interrupt Service Routines.
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2021 CW.
  * All rights reserved.</center></h2>
  *
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "../inc/interrupts_cw32l010.h"
// #include "cw32l010_atim.h"
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
/* USER CODE END Includes */


/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN TD */
/* USER CODE END TD */


/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* USER CODE END PD */


/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */


/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN PV */
/* USER CODE END PV */


/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
/* USER CODE END PFP */


/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
/* USER CODE END 0 */

/* External variables --------------------------------------------------------*/
/* USER CODE BEGIN EV */
/* USER CODE END EV */

extern volatile uint8_t gFlagIrq;
extern uint16_t gCntEoc;

uint8_t rx_buff_num;
uint8_t Fac_rxbuff_num;
uint8_t BT_rxbuff_num;
uint8_t Trans_rxwait_flag;//置1表示正在等上位机发送完数据
uint8_t LED_f;
uint8_t ep_return_buff[20];
uint8_t bt_return_buff[20];//2710主动发送，或返回的指令
uint8_t CH_IQR_Wakeup_f;
uint8_t uart_testmode;
char UART_Fac_rxbuff[RX_MAX_LEN];
// const uint8_t TEST_ENTER_BUFF[12]={0x41,0x54,0x2B,0x46,0x61,0x63,0x74,0x6F,0x72,0x79,0x2D,0x3F};
const uint8_t TEST_ENTER_BUFF[12]="AT+Factory-?";
static char Recv_buff;
uint8_t uart_fa_f;
uint8_t Fac_translate_buff[RX_MAX_LEN];//接收的上位机的指令，以及返回耳机回复给上位机
//true：接收过0x36，等上位机发送数据
uint8_t Trans_rxbuff_num;
//true：主循环中透传发码
uint8_t Fac_translate_flag;

uint8_t FACTORY_RX_END;
// uint8_t Fac_Send_Cmd;

// extern uint8_t *IIC_Send_p;
// extern uint8_t IIC_Send_length;
/******************************************************************************/
/*           Cortex-M0P Processor Interruption and Exception Handlers          */
/******************************************************************************/
/**
  * @brief This function handles Non maskable interrupt.
  */
void NMI_Handler(void)
{
    /* USER CODE BEGIN NonMaskableInt_IRQn */

    /* USER CODE END NonMaskableInt_IRQn */
}

/**
  * @brief This function handles Hard fault interrupt.
  */
void HardFault_Handler(void)
{
    /* USER CODE BEGIN HardFault_IRQn */

    /* USER CODE END HardFault_IRQn */
    while (1)
    {
        /* USER CODE BEGIN W1_HardFault_IRQn */

        /* USER CODE END W1_HardFault_IRQn */
    }
}


/**
  * @brief This function handles System service call via SWI instruction.
  */
void SVC_Handler(void)
{
    /* USER CODE BEGIN SVCall_IRQn */

    /* USER CODE END SVCall_IRQn */
}


/**
  * @brief This function handles Pendable request for system service.
  */
void PendSV_Handler(void)
{
    /* USER CODE BEGIN PendSV_IRQn */

    /* USER CODE END PendSV_IRQn */
}


/******************************************************************************/
/* CW030 Peripheral Interrupt Handlers                                        */
/* Add here the Interrupt Handlers for the used peripherals.                  */
/* For the available peripheral interrupt handler names,                      */
/* please refer to the startup file (startup_ps030.s).                        */
/******************************************************************************/

/**
 * @brief This funcation handles WDT
 */
void WDT_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles LVD
 */
void LVD_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles RTC
 */
void RTC_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles FLASHRAM
 */
void FLASHRAM_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles SYSCTRL
 */
void SYSCTRL_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles GPIOA
 */
void GPIOA_IRQHandler(void)
{
    /* USER CODE BEGIN */
// #if (KEY1_PIN == PA07)
//     if (CW_GPIOA->ISR_f.PIN7)
//     {
//         GPIOA_INTFLAG_CLR(bv7);
//         CH_IQR_Wakeup_f = true;
//     }
// #elif (KEY1_PIN == PA04)
//     if (CW_GPIOA->ISR_f.PIN4)
//     {
//         GPIOA_INTFLAG_CLR(bv4);
//         CH_IQR_Wakeup_f = 2;
//     }
// #endif

#if (PAIR_KEY_PIN == PA08)
    if (CW_GPIOA->ISR_f.PIN8)
    {
        GPIOA_INTFLAG_CLR(bv8);
        CH_IQR_Wakeup_f = true;
    }
#elif (PAIR_KEY_PIN == PA02)
    if (CW_GPIOA->ISR_f.PIN2)
    {
        GPIOA_INTFLAG_CLR(bv2);
        CH_IQR_Wakeup_f = 1;
    }
#endif


    /* USER CODE END */
}

/**
 * @brief This funcation handles GPIOB
 */
void GPIOB_IRQHandler(void)
{
    /* USER CODE BEGIN */
    if (CW_GPIOB->ISR_f.PIN2)
    {
        GPIOB_INTFLAG_CLR(bv2);
        CH_IQR_Wakeup_f = 3;
    }
#if 0//(COMM_RX2_PIN == PB06)
    if(CW_GPIOB->ISR_f.PIN6)
    {
        GPIOB_INTFLAG_CLR(bv6);
        CH_IQR_Wakeup_f = 4;
    }
#endif
    // if (CW_GPIOB->ISR_f.PIN6)
    // {
    //     GPIOB_INTFLAG_CLR(bv6);
    // }
    /* USER CODE END */
}


/**
 * @brief This funcation handles ADC
 */
void ADC_IRQHandler(void)
{
    /* USER CODE BEGIN */
    gFlagIrq = CW_ADC->ISR;
    CW_ADC->ICR = 0x00;
    /* USER CODE END */
}

/**
 * @brief This funcation handles ATIM
 */
void ATIM_IRQHandler(void)
{
    /* USER CODE BEGIN */
    ATIM_IRQHandlerCallBack();
    /* USER CODE END */
}

/**
 * @brief This funcation handles VC1
 */
void VC1_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles VC2
 */
void VC2_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles GTIM1
 */
void GTIM1_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles LPTIM
 */
void LPTIM_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles BTIM1
 */
void BTIM1_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles BTIM2
 */
void BTIM2_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles BTIM3
 */
void BTIM3_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles I2C1
 */
void I2C1_IRQHandler(void)
{
    /* USER CODE BEGIN */
    // I2C1_IRQHandlerCallback(&u8Senddata2[0],16);//
    // I2C1_IRQHandlerCallback(IIC_Send_p,IIC_Send_length);
    /* USER CODE END */
}

/**
 * @brief This funcation handles SPI1
 */
void SPI1_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/**
 * @brief This funcation handles UART1
 */
void UART1_IRQHandler(void)
{
    /* USER CODE BEGIN */
    uint8_t i = 0;
	if(UART_GetITStatus(CW_UART1, UART_IT_RC) != RESET){
        Recv_buff = UART_ReceiveData_8bit(CW_UART1);
        //产测AT指令
#if defined(ENABLE_FACTORY_TEST)
        if(Fac_rxbuff_num > RX_MAX_LEN)
            Fac_rxbuff_num = 0;
        //////////////////////////////////////////////////////////
        if(uart_testmode)
        {
            UART_interval = 0;
        }
        if(Fac_rxbuff_num == 0)
        {
            // if(Recv_buff == 'A')
            if(strncmp(&Recv_buff,"A",1)==0)
            {   
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff;               
                Fac_rxbuff_num++;
            }

        }   
        else if(Fac_rxbuff_num == 1)
        {
            // if(Recv_buff == "T")
            if(strncmp(&Recv_buff,"T",1)==0)
            {
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff; 
                Fac_rxbuff_num++;
            }
            else
            {
                Fac_rxbuff_num=0;
            }
        }
        else if(Fac_rxbuff_num == 2)
        {
            // if(Recv_buff == "+")
            if(strncmp(&Recv_buff,"+",1)==0)
            {
                UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff; 
                Fac_rxbuff_num++;
            }
            else
            {
                Fac_rxbuff_num=0;
            }
        }
        else //if(Fac_rxbuff_num < RX_MAX_LEN)
        {
            UART_Fac_rxbuff[Fac_rxbuff_num] = Recv_buff;
            Fac_rxbuff_num++;	
            if(uart_testmode == 0){
                if(strncmp(&UART_Fac_rxbuff[0],"AT+MFacIn",9)==0){
                    uart_testmode = 1;
                    uart_testmode_timeout = 45000;//设置15分钟超时
                    for(i=0;i<RX_MAX_LEN;i++){
                        UART_Fac_rxbuff[i] = 0;
                    }
                    Fac_rxbuff_num = 0;
                }
                
            }else{//uart_testmode == 1
                // if(strncmp(&UART_Fac_rxbuff[0],"AT+MFacExt",10)==0){
                //     uart_testmode = 0;
                //     for(i=0;i<RX_MAX_LEN;i++){
                //         UART_Fac_rxbuff[i] = 0;
                //     }
                //     Fac_rxbuff_num = 0;
                //     Fac_translate_flag = 0;
                // }                    
            }  
                                
        }
// #if 1//产测透传    接收上位机指令     
#if defined(ENABLE_FAC_TRANSLAT)   
        if(FACTORY_RX_END == 0 && Fac_translate_flag){//主循环发送完毕之后
            Fac_translate_buff[Trans_rxbuff_num] = Recv_buff;
            Trans_rxbuff_num++;
            if(Trans_rxwait_flag==0 && (Recv_buff==0x36 || Recv_buff==0x34 || Recv_buff==0x35)){
                Trans_rxwait_flag = true;
            }else if(Trans_rxwait_flag){
                if(Trans_rxbuff_num > 3){
                    if(Trans_rxbuff_num >= (5+Fac_translate_buff[2]))
                    {
                        FACTORY_RX_END=1;
                        Trans_rxwait_flag = 0;//结束上位机指令接收
                    }
                }                  
            }else{//!=0x36  && Trans_rxwait_flag==0
                Trans_rxbuff_num = 0;
            }
        }
#endif
/////////与蓝牙模块2710通讯
        if(BT_rxbuff_num > RX_LEN)
            BT_rxbuff_num = 0;
        bt_return_buff[BT_rxbuff_num] =  Recv_buff;
        if(Recv_buff == 0x47)
            uart_fa_f = 1;
        switch(BT_rxbuff_num){
            case 0:
                if(bt_return_buff[BT_rxbuff_num] == 0x73){//MCU发送后等2710回复
                    BT_rxbuff_num++;
                    BT_COMM_St = 1;
                }else if(bt_return_buff[BT_rxbuff_num] == 0x47){//2710主动发送给MCU
                    BT_rxbuff_num++;
                    // BT_COMM_St = 2;
                }else{
                    BT_rxbuff_num = 0;
                    BT_COMM_St = 0;
                }
                break;
            case 1://cmd
                switch(bt_return_buff[BT_rxbuff_num]){
                    case BT_CMD_KEY_STATE://按键
                        BT_rxbuff_num++;
                        break;
                    case BT_CMD_WAKEUP://唤醒帧
                        BT_COMM_St = 2;
                        BT_rxbuff_num++;
                        break;
                    case BT_CMD_PAIR_STATE://配对
                        BT_COMM_St = 2;
                        BT_rxbuff_num++;
                        break;
                    case BT_CMD_RECORD_STATE://录制
                        BT_COMM_St = 2;
                        BT_rxbuff_num++;
                        break;
                    case BT_CMD_TRANS_STATE://翻译
                        BT_COMM_St = 2;
                        BT_rxbuff_num++;
                        break;
                    case BT_CMD_PWR_STATE://开机//关机
                        BT_COMM_St = 2;
                        BT_rxbuff_num++;
                        break;
                    default:
                        if(bt_return_buff[BT_rxbuff_num] != 0x47){
                            BT_COMM_St = 0;
                            BT_rxbuff_num = 0;
                        }else{

                        }
                        
                        break;
                }
                break;
            default:
                BT_rxbuff_num++;
                if(bt_return_buff[2] > 11)
                    bt_return_buff[2] = 11;
#if 0
                if(BT_rxbuff_num == (bt_return_buff[2] + 5)){
                    UART1_rx_crc = (bt_return_buff[BT_rxbuff_num-1]<<8)|bt_return_buff[BT_rxbuff_num-2];
                    BT_rxbuff_num = 0;
                }
#elif 0
                // if(BT_rxbuff_num == (bt_return_buff[2] + 5)){      
                //     if(bt_return_buff[BT_rxbuff_num] == 0x73){//MCU发送后等2710回复
                //         if(BT_COMM_St == 2)//先2后1
                //             BT_COMM_St = 4;
                //     }else if(bt_return_buff[BT_rxbuff_num] == 0x47){//2710主动发送给MCU
                //         if(BT_COMM_St == 1)//先1后2
                //             BT_COMM_St = 3;
                //     }else{
                //         BT_rxbuff_num = 0;
                //     }
                                             
                // }
                // else if(BT_rxbuff_num >= (bt_return_buff[2] + 5 + 5 + bt_return_buff[bt_return_buff[2] + 5 + 2])){
                //     BT_rxbuff_num = 0;
                // }

                if(BT_rxbuff_num == (bt_return_buff[2] + 5)){      
                    
                                             
                }else if(BT_rxbuff_num == (bt_return_buff[2] + 6)){
                    if(bt_return_buff[BT_rxbuff_num] == 0x73){//MCU发送后等2710回复
                        if(BT_COMM_St == 2)//先2后1
                            BT_COMM_St = 4;
                    }else if(bt_return_buff[BT_rxbuff_num] == 0x47){//2710主动发送给MCU
                        if(BT_COMM_St == 1)//先1后2
                            BT_COMM_St = 3;
                    }else{
                        BT_rxbuff_num = 0;
                    }
                }
                else if(BT_rxbuff_num >= (bt_return_buff[2] + 5 + 5 + bt_return_buff[bt_return_buff[2] + 5 + 2])){
                    BT_rxbuff_num = 0;
                }
#elif 1 
                if(BT_rxbuff_num > 20)
                    BT_rxbuff_num = 0;
#endif
                break;
        }
    
////////
        //////////////////////////////////////////////////////////
#endif
    UART_ClearITPendingBit(CW_UART1, UART_IT_RC);
    }
    /* USER CODE END */
}

/**
 * @brief This funcation handles UART2
 */
void UART2_IRQHandler(void)
{
    /* USER CODE BEGIN */    
    uint8_t i = 0;
#if 1
    if (UART_GetITStatus(CW_UART2, UART_IT_RC) != RESET)
    {
        if(rx_buff_num > RX_MAX_LEN)
            rx_buff_num = 0;

        if(UART0_rx_succ == 0){
            ep_return_buff[rx_buff_num]= UART_ReceiveData_8bit(CW_UART2);  
            if(rx_buff_num == 0){
                if(ep_return_buff[0] == 0x43 || ep_return_buff[0] == 0x53 || ep_return_buff[0] == 0x63)
                {  
                    rx_buff_num++;
                }else{
                    rx_buff_num = 0;
                }
            }else if(rx_buff_num == 1){
                if(ep_return_buff[1]==UART0_rx_cmd)
                {
                    rx_buff_num++;
                }
                else
                {
                    rx_buff_num=0;
                }
            }else if(rx_buff_num < 20){
                rx_buff_num++;
                if(ep_return_buff[2]>11)
                    ep_return_buff[2]=11;
                if(rx_buff_num>=(ep_return_buff[2]+5))
                {                
                    UART0_rx_crc = (ep_return_buff[rx_buff_num-1]<<8)|ep_return_buff[rx_buff_num-2];
                    rx_buff_num = 0;
                    UART0_rx_succ = 1;               
                } 
            }
        }
        
        
        UART_ClearITPendingBit(CW_UART2, UART_IT_RC);
    }
#endif
    /* USER CODE END */
}


/**
 * @brief This funcation handles FAULT
 */
void CLKFAULT_IRQHandler(void)
{
    /* USER CODE BEGIN */

    /* USER CODE END */
}

/************************ (C) COPYRIGHT CW *****END OF FILE****/
