#ifndef USER_GPIO_H__
#define USER_GPIO_H__

#include "main.h"
#include "cw32l010_gpio.h"
#include "cw32l010.h"
#include "cw32l010_sysctrl.h"
#include "core_cm0plus.h"                       /*!< ARM Cortex-M0+ processor and core peripherals */
///////////////////////////////////////////
#define PA00    0
#define PB00    1 ///2=0

#define PA01    2
#define PB01    3 ///2=1

#define PA02    4
#define PB02    5 ///2=2

#define PA03    6
#define PB03    7 ///2=3

#define PA04    8
#define PB04    9 ///2=4

#define PA05    10
#define PB05    11 ///2=5

#define PA06    12
#define PB06    13 ///2=6

#define PA07    14
#define PB07    15 ///2=7

#define PA08    16
// #define PB08    17 ///2=8
///////////////////////////////////////////

/////key pin////
// #define KEY1_PIN         PA07
// #define PAIR_KEY_PIN         PA08
#define KEY1_PIN         PA04
#define PAIR_KEY_PIN         PA02
////////////////

/////LED pin////
#define RSTN_PIN        PB04
#define LED_ON_PIN      PA04
////////////////

/////uart pin////
// #define DEBUG_TX_PIN    PB05
#define DEBUG_TX_PIN    PA03
#define DEBUG_RX_PIN    PB06
#define COMM_TX1_PIN    PA03
// #define COMM_TX1_PIN    PB01
// #define COMM_RX1_PIN    PB00

// #define FAC_UARTx       DEBUG_UARTx
#define FAC_UARTx       CW_UART1


#define DIRECTION_TX    1
#define DIRECTION_RX    2
#define DIRECTION_TRX   3

#define UART_SINGLE     1//单线半双工
#define UART_DOUBLE     2//异步全双工
// #define COMM_TX2_PIN    PB05
// #define COMM_RX2_PIN    PB06
#define COMM_TX2_PIN    PB01//2710通讯口
#define COMM_RX2_PIN    PB00

////////////////

////////BT_ON PIN////////
#define BT_ON_PIN       PA01//高电平唤醒BES2710
#define BT_RST_PIN      PA00//
////////////////

/////////ADC///////////
#define XSEN_PIN    PB03

/////////IRQ///////////
#define IRQ_PIN     PB02

//////////NTC////////////
// #define NTC_PIN     PB01
// #define NTC_POWER_PIN   PB00       
#define NTC_PIN     PB05
#define NTC_POWER_PIN   PB06 

/////IIC pin////
#define IIC1            1
#define IIC2            2
//SDA: PA00 PA05 PA07 PB00 PB05
//和sy8805通讯
#define IIC1_SDA_PIN    PA05  

//SCL: PA01 PA06 PA08 PB01 PB06
//和sy8805通讯
#define IIC1_SCL_PIN    PA06     

////////////////
#define HW_RST_PIN      PB07

///////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define IS_UART1_PIN(PINn)          ((PINn == PA00) || (PINn == PA01) || (PINn == PA05) || (PINn == PA06) || \
                                     (PINn == PA07) || (PINn == PA08) || (PINn == PB00) || (PINn == PB01) )
#define IS_UART2_PIN(PINn)          ((PINn == PA03) || (PINn == PA04) || (PINn == PB02) || (PINn == PB03) || \
                                     (PINn == PB04) || (PINn == PB05) || (PINn == PB06) )

// #define PIN_TO_PIN(PINn)            (0x1<<(pin/2))
// #define PIN_TO_PORT(PINn)           ((pin%2)?CW_GPIOB:CW_GPIOA)
                                  
/////uart init////

////////////////
#define  ATIMER_IRQ                     ATIM_IRQn 
//UARTx ///////////////////////打印log/////////////////////////////////////
// #define  DEBUG_UARTx                   CW_UART2
// #define  DEBUG_UART_CLK                SYSCTRL_APB1_PERIPH_UART2
#define  DEBUG_UART_APBClkENx          SYSCTRL_APBPeriphClk_Enable1
#define  DEBUG_UART_BaudRate           38400
#define  DEBUG_UART_UclkFreq           8000000
                

/////DEBUG TX
#if (DEBUG_TX_PIN%2 == 0)//A    
#define DEBUG_UART_TX_GPIO_PORT         CW_GPIOA
#elif(DEBUG_TX_PIN < 14)//B
#define DEBUG_UART_TX_GPIO_PORT         CW_GPIOB
#else
#error("DEBUG TX GPIOB define err")
#endif
#if (DEBUG_TX_PIN/2 == 0)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_0
#elif (DEBUG_TX_PIN/2 == 1)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_1
#elif (DEBUG_TX_PIN/2 == 2)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_2
#elif (DEBUG_TX_PIN/2 == 3)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_3
#elif (DEBUG_TX_PIN/2 == 4)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_4
#elif (DEBUG_TX_PIN/2 == 5)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_5
#elif (DEBUG_TX_PIN/2 == 6)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_6
#elif (DEBUG_TX_PIN/2 == 7)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_7
#elif (DEBUG_TX_PIN/2 == 8)
#define DEBUG_UART_TX_GPIO_PIN          GPIO_PIN_8
#else
#error("DEBUG TX pin define err")
#endif

/////DEBUG RX
#if (DEBUG_RX_PIN%2 == 0)//A    
#define DEBUG_UART_RX_GPIO_PORT         CW_GPIOA
#elif(DEBUG_RX_PIN < 14)//B
#define DEBUG_UART_RX_GPIO_PORT         CW_GPIOB
#else
#error("DEBUG RX GPIOB define err")
#endif
#if (DEBUG_RX_PIN/2 == 0)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_0
#elif (DEBUG_RX_PIN/2 == 1)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_1
#elif (DEBUG_RX_PIN/2 == 2)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_2
#elif (DEBUG_RX_PIN/2 == 3)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_3
#elif (DEBUG_RX_PIN/2 == 4)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_4
#elif (DEBUG_RX_PIN/2 == 5)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_5
#elif (DEBUG_RX_PIN/2 == 6)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_6
#elif (DEBUG_RX_PIN/2 == 7)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_7
#elif (DEBUG_RX_PIN/2 == 8)
#define DEBUG_UART_RX_GPIO_PIN          GPIO_PIN_8
#else
#error("DEBUG RX pin define err")
#endif

//GPIO AF
/////////////////////TX

// #if ((DEBUG_UART_TX_GPIO_PORT == CW_GPIOA))
#if (DEBUG_TX_PIN%2 == 0)//A

#if (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_1) 
#define DEBUG_UARTx                     CW_UART1
#define DEBUG_TX_ENABLE                 PA01_AFx_UART1TXD()
#define DEBUG_TX_DISABLE                PA01_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_3)
#define DEBUG_UARTx                     CW_UART2
#define DEBUG_TX_ENABLE                 PA03_AFx_UART2TXD()
#define DEBUG_TX_DISABLE                PA03_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_6)
#define DEBUG_UARTx                     CW_UART1
#define DEBUG_TX_ENABLE                 PA06_AFx_UART1TXD()
#define DEBUG_TX_DISABLE                PA06_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_8)
#define DEBUG_UARTx                     CW_UART1
#define DEBUG_TX_ENABLE                 PA08_AFx_UART1TXD()
#define DEBUG_TX_DISABLE                PA08_AFx_GPIO()
#else
#error("DEBUG TX pin define err GPIOA")
#endif

// #elif ((DEBUG_UART_TX_GPIO_PORT == CW_GPIOB))
#else//B
#if (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_1)
#define DEBUG_UARTx                     CW_UART1
#define DEBUG_TX_ENABLE                 PB01_AFx_UART1TXD()
#define DEBUG_TX_DISABLE                PB01_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_2)
#define DEBUG_UARTx                     CW_UART2
#define DEBUG_TX_ENABLE                 PB02_AFx_UART2TXD()
#define DEBUG_TX_DISABLE                PB02_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_4)
#define DEBUG_UARTx                     CW_UART2
#define DEBUG_TX_ENABLE                 PB04_AFx_UART2TXD()
#define DEBUG_TX_DISABLE                PB04_AFx_GPIO()
#elif (DEBUG_UART_TX_GPIO_PIN == GPIO_PIN_5)
#define DEBUG_UARTx                     CW_UART2
#define DEBUG_TX_ENABLE                 PB05_AFx_UART2TXD()
#define DEBUG_TX_DISABLE                PB05_AFx_GPIO()
#else
#error("DEBUG TX pin define err GPIOB")
#endif

#endif


/////////////////////RX

// #if ((DEBUG_UART_RX_GPIO_PORT == CW_GPIOA))
#if (DEBUG_RX_PIN%2 == 0)//A
#if ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_0) /*&& (DEBUG_UARTx == CW_UART1)*/) 
#define DEBUG_RX_ENABLE                 PA00_AFx_UART1RXD()
#elif ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_4) /*&& (DEBUG_UARTx == CW_UART2)*/)
#define DEBUG_RX_ENABLE                 PA04_AFx_UART2RXD()
#elif ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_5) /*&& (DEBUG_UARTx == CW_UART1)*/)
#define DEBUG_RX_ENABLE                 PA05_AFx_UART1RXD()
#elif ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_7) /*&& (DEBUG_UARTx == CW_UART1)*/)
#define DEBUG_RX_ENABLE                 PA07_AFx_UART1RXD()
#else
#error("DEBUG RX pin define err GPIOA or UARTx")
#endif

// #elif ((DEBUG_UART_RX_GPIO_PORT == CW_GPIOB))
#else
#if ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_0) /*&& (DEBUG_UARTx == CW_UART1)*/)
#define DEBUG_RX_ENABLE                 PB00_AFx_UART1RXD()
#elif ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_3) /*&& (DEBUG_UARTx == CW_UART2)*/)
#define DEBUG_RX_ENABLE                 PB03_AFx_UART2RXD()
#elif ((DEBUG_UART_RX_GPIO_PIN == GPIO_PIN_6) /*&& (DEBUG_UARTx == CW_UART2)*/)
#define DEBUG_RX_ENABLE                 PB06_AFx_UART2RXD()
#else
#error("DEBUG TX pin define err GPIOB or UARTx")
#endif

#endif

//中断

// #if     (DEBUG_UARTx == CW_UART1)
#if (IS_UART1_PIN(DEBUG_TX_PIN))
#define  DEBUG_UART_IRQ                UART1_IRQn
// #elif   (DEBUG_UARTx == CW_UART2)
#elif (IS_UART2_PIN(DEBUG_TX_PIN))
#define  DEBUG_UART_IRQ                UART2_IRQn
#endif

// #if     (DEBUG_UARTx == CW_UART1)
#if (IS_UART1_PIN(DEBUG_TX_PIN))
#define  DEBUG_UART_CLK                SYSCTRL_APB1_PERIPH_UART1
// #elif   (DEBUG_UARTx == CW_UART2)
#elif (IS_UART2_PIN(DEBUG_TX_PIN))
#define  DEBUG_UART_CLK                SYSCTRL_APB1_PERIPH_UART2
#endif



// #if     (DEBUG_UART_TX_GPIO_PORT == CW_GPIOA)
#if (DEBUG_TX_PIN%2 == 0)//A
#define DEBUG_UART_GPIO_CLK             (SYSCTRL_AHB_PERIPH_GPIOA)
// #elif   (DEBUG_UART_TX_GPIO_PORT == CW_GPIOB)
#else//B
#define DEBUG_UART_GPIO_CLK             (SYSCTRL_AHB_PERIPH_GPIOB)
#endif

//COMM ///////////////////////和耳机通讯/////////////////////////////////////
#define COMM_UART_APBClkENx          	SYSCTRL_APBPeriphClk_Enable1
#define COMM_UART_BaudRate           	38400//自定义
#define COMM_UART_UclkFreq           	8000000
// #define COMM_UART_TX1_GPIO_PORT			CW_GPIOB//自定义
// #define COMM_UART_TX1_GPIO_PIN        	GPIO_PIN_5//自定义

// #define COMM_UART_TX2_GPIO_PORT			CW_GPIOB//自定义
// #define COMM_UART_TX2_GPIO_PIN        	GPIO_PIN_6//自定义

/////COMMTX1
#if (COMM_TX1_PIN%2 == 0)//A    
#define COMM_UART_TX1_GPIO_PORT         CW_GPIOA
#elif(COMM_TX1_PIN < 14)//B
#define COMM_UART_TX1_GPIO_PORT         CW_GPIOB
#else
#error("COM TX1 GPIOB define err")
#endif

#if (COMM_TX1_PIN/2 == 0)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_0
#elif (COMM_TX1_PIN/2 == 1)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_1
#elif (COMM_TX1_PIN/2 == 2)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_2
#elif (COMM_TX1_PIN/2 == 3)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_3
#elif (COMM_TX1_PIN/2 == 4)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_4
#elif (COMM_TX1_PIN/2 == 5)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_5
#elif (COMM_TX1_PIN/2 == 6)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_6
#elif (COMM_TX1_PIN/2 == 7)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_7
#elif (COMM_TX1_PIN/2 == 8)
#define COMM_UART_TX1_GPIO_PIN          GPIO_PIN_8
#else
#error("COM TX1  pin define err")
#endif

/////COMMTX2
#if (COMM_TX2_PIN%2 == 0)//A    
#define COMM_UART_TX2_GPIO_PORT         CW_GPIOA
#elif(COMM_TX2_PIN < 14)//B
#define COMM_UART_TX2_GPIO_PORT         CW_GPIOB
#else
#error("COM TX2 GPIOB define err")
#endif

#if (COMM_TX2_PIN/2 == 0)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_0
#elif (COMM_TX2_PIN/2 == 1)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_1
#elif (COMM_TX2_PIN/2 == 2)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_2
#elif (COMM_TX2_PIN/2 == 3)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_3
#elif (COMM_TX2_PIN/2 == 4)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_4
#elif (COMM_TX2_PIN/2 == 5)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_5
#elif (COMM_TX2_PIN/2 == 6)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_6
#elif (COMM_TX2_PIN/2 == 7)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_7
#elif (COMM_TX2_PIN/2 == 8)
#define COMM_UART_TX2_GPIO_PIN          GPIO_PIN_8
#else
#error("COM TX2 pin define err")
#endif



// #if ((COMM_UART_TX1_GPIO_PORT == CW_GPIOB) && (COMM_UART_TX2_GPIO_PORT == CW_GPIOB))
 #if ((COMM_TX1_PIN%2) && (COMM_TX1_PIN%2))
#define COMM_UART_GPIO_CLK           	(SYSCTRL_AHB_PERIPH_GPIOB)
#else
#define COMM_UART_GPIO_CLK           	(SYSCTRL_AHB_PERIPH_GPIOA)
#endif

//GPIO AF
/////////////////////TX1
// #if ((COMM_UART_TX1_GPIO_PORT == CW_GPIOA))
#if (COMM_TX1_PIN%2 == 0)//A
#if (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_1) 
#define COMM_TX1_UARTx                  CW_UART1
#define COMM_TX1_ENABLE              PA01_AFx_UART1TXD()//使能uart功能
#define COMM_TX1_DISABLE                PA01_AFx_GPIO()//关闭使能，作为普通io口
#define COMM_TX1_SETLOW                 PA01_SETLOW()
#define COMM_TX1_SETHIGH                PA01_SETHIGH()

#elif (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_3)
#define COMM_TX1_UARTx                  CW_UART2
#define COMM_TX1_ENABLE              PA03_AFx_UART2TXD()
#define COMM_TX1_DISABLE                PA03_AFx_GPIO()
#define COMM_TX1_SETLOW                 PA03_SETLOW()
#define COMM_TX1_SETHIGH                PA03_SETHIGH()

#elif (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_6)
#define COMM_TX1_UARTx                  CW_UART1
#define COMM_TX1_ENABLE              PA06_AFx_UART1TXD()
#define COMM_TX1_DISABLE                PA06_AFx_GPIO()
#define COMM_TX1_SETLOW                 PA06_SETLOW()
#define COMM_TX1_SETHIGH                PA06_SETHIGH()

#elif ((COMM_UART_TX1_GPIO_PIN == GPIO_PIN_8))
#define COMM_TX1_UARTx                  CW_UART1
#define COMM_TX1_ENABLE              PA08_AFx_UART1TXD()
#define COMM_TX1_DISABLE                PA08_AFx_GPIO()
#define COMM_TX1_SETLOW                 PA08_SETLOW()
#define COMM_TX1_SETHIGH                PA08_SETHIGH()

#else
#error("Comm TX1 pin define err")
#endif

// #elif ((COMM_UART_TX1_GPIO_PORT == CW_GPIOB))
#else//B
#if (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_1)
#define COMM_TX1_UARTx                  CW_UART1
#define COMM_TX1_ENABLE              PB01_AFx_UART1TXD()
#define COMM_TX1_DISABLE                PB01_AFx_GPIO()
#define COMM_TX1_SETLOW                 PB01_SETLOW()
#define COMM_TX1_SETHIGH                PB01_SETHIGH()

#elif (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_2)
#define COMM_TX1_UARTx                  CW_UART2
#define COMM_TX1_ENABLE              PB02_AFx_UART2TXD()
#define COMM_TX1_DISABLE                PB02_AFx_GPIO()
#define COMM_TX1_SETLOW                 PB02_SETLOW()
#define COMM_TX1_SETHIGH                PB02_SETHIGH()

#elif (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_4)
#define COMM_TX1_UARTx                  CW_UART2
#define COMM_TX1_ENABLE              PB04_AFx_UART2TXD()
#define COMM_TX1_DISABLE                PB04_AFx_GPIO()
#define COMM_TX1_SETLOW                 PB04_SETLOW()
#define COMM_TX1_SETHIGH                PB04_SETHIGH()

#elif (COMM_UART_TX1_GPIO_PIN == GPIO_PIN_5)
#define COMM_TX1_UARTx                  CW_UART2
#define COMM_TX1_ENABLE              PB05_AFx_UART2TXD()
#define COMM_TX1_DISABLE                PB05_AFx_GPIO()
#define COMM_TX1_SETLOW                 PB05_SETLOW()
#define COMM_TX1_SETHIGH                PB05_SETHIGH()
#else
#error("Comm TX1 pin define err")
#endif


#endif
/////////////////////TX2
// #if ((COMM_UART_TX2_GPIO_PORT == CW_GPIOA))
#if (COMM_TX2_PIN%2 == 0)//A
#if (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_1) 
#define COMM_TX2_UARTx                  CW_UART1
#define COMM_TX2_ENABLE                 PA01_AFx_UART1TXD()
#define COMM_TX2_DISABLE                PA01_AFx_GPIO()
#define COMM_TX2_SETLOW                 PA01_SETLOW()
#define COMM_TX2_SETHIGH                PA01_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_3)
#define COMM_TX2_UARTx                  CW_UART2
#define COMM_TX2_ENABLE                 PA03_AFx_UART2TXD()
#define COMM_TX2_DISABLE                PA03_AFx_GPIO()
#define COMM_TX2_SETLOW                 PA03_SETLOW()
#define COMM_TX2_SETHIGH                PA03_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_6)
#define COMM_TX2_UARTx                  CW_UART1
#define COMM_TX2_ENABLE                 PA06_AFx_UART1TXD()
#define COMM_TX2_DISABLE                PA06_AFx_GPIO()
#define COMM_TX2_SETLOW                 PA06_SETLOW()
#define COMM_TX2_SETHIGH                PA06_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_8)
#define COMM_TX2_UARTx                  CW_UART1
#define COMM_TX2_ENABLE                 PA08_AFx_UART1TXD()
#define COMM_TX2_DISABLE                PA08_AFx_GPIO()
#define COMM_TX2_SETLOW                 PA08_SETLOW()
#define COMM_TX2_SETHIGH                PA08_SETHIGH()
#else
#error("Comm TX2 pin define err")
#endif

// #elif ((COMM_UART_TX2_GPIO_PORT == CW_GPIOB))
#else //B
#if (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_1)
#define COMM_TX2_UARTx                  CW_UART1
#define COMM_TX2_ENABLE                 PB01_AFx_UART1TXD()
#define COMM_TX2_DISABLE                PB01_AFx_GPIO()
#define COMM_TX2_SETLOW                 PB01_SETLOW()
#define COMM_TX2_SETHIGH                PB01_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_2)
#define COMM_TX2_UARTx                  CW_UART2
#define COMM_TX2_ENABLE                 PB02_AFx_UART2TXD()
#define COMM_TX2_DISABLE                PB02_AFx_GPIO()
#define COMM_TX2_SETLOW                 PB02_SETLOW()
#define COMM_TX2_SETHIGH                PB02_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_4)
#define COMM_TX2_UARTx                  CW_UART2
#define COMM_TX2_ENABLE                 PB04_AFx_UART2TXD()
#define COMM_TX2_DISABLE                PB04_AFx_GPIO()
#define COMM_TX2_SETLOW                 PB04_SETLOW()
#define COMM_TX2_SETHIGH                PB04_SETHIGH()

#elif (COMM_UART_TX2_GPIO_PIN == GPIO_PIN_5)
#define COMM_TX2_UARTx                  CW_UART2
#define COMM_TX2_ENABLE                 PB05_AFx_UART2TXD()
#define COMM_TX2_DISABLE                PB05_AFx_GPIO()
#define COMM_TX2_SETLOW                 PB05_SETLOW()
#define COMM_TX2_SETHIGH                PB05_SETHIGH()
#else
#error("Comm TX2 pin define err")
#endif

#endif


/////////////////////RX2
// #if ((COMM_UART_TX2_GPIO_PORT == CW_GPIOA))
#if (COMM_RX2_PIN%2 == 0)//A

#if (COMM_RX2_PIN == PA00) 
#define COMM_RX2_UARTx                  CW_UART1
#define COMM_RX2_ENABLE                 PA00_AFx_UART1RXD()
#define COMM_RX2_DISABLE                PA00_AFx_GPIO()
#define COMM_RX2_SETLOW                 PA00_SETLOW()
#define COMM_RX2_SETHIGH                PA00_SETHIGH()

#elif (COMM_RX2_PIN == PA04)
#define COMM_RX2_UARTx                  CW_UART2
#define COMM_RX2_ENABLE                 PA04_AFx_UART2RXD()
#define COMM_RX2_DISABLE                PA04_AFx_GPIO()
#define COMM_RX2_SETLOW                 PA04_SETLOW()
#define COMM_RX2_SETHIGH                PA04_SETHIGH()

#elif (COMM_RX2_PIN == PA05)
#define COMM_RX2_UARTx                  CW_UART1
#define COMM_RX2_ENABLE                 PA05_AFx_UART1RXD()
#define COMM_RX2_DISABLE                PA05_AFx_GPIO()
#define COMM_RX2_SETLOW                 PA05_SETLOW()
#define COMM_RX2_SETHIGH                PA05_SETHIGH()

#elif (COMM_RX2_PIN == PA07)
#define COMM_RX2_UARTx                  CW_UART1
#define COMM_RX2_ENABLE                 PA07_AFx_UART1RXD()
#define COMM_RX2_DISABLE                PA07_AFx_GPIO()
#define COMM_RX2_SETLOW                 PA07_SETLOW()
#define COMM_RX2_SETHIGH                PA07_SETHIGH()

#else
#error("Comm TX2 pin define err")
#endif

// #elif ((COMM_UART_TX2_GPIO_PORT == CW_GPIOB))
#else //B
#if (COMM_RX2_PIN == PB00) 
#define COMM_RX2_UARTx                  CW_UART1
#define COMM_RX2_ENABLE                 PB00_AFx_UART1RXD()
#define COMM_RX2_DISABLE                PB00_AFx_GPIO()
#define COMM_RX2_SETLOW                 PB00_SETLOW()
#define COMM_RX2_SETHIGH                PB00_SETHIGH()

#elif (COMM_RX2_PIN == PB03)
#define COMM_RX2_UARTx                  CW_UART2
#define COMM_RX2_ENABLE                 PB03_AFx_UART2RXD()
#define COMM_RX2_DISABLE                PB03_AFx_GPIO()
#define COMM_RX2_SETLOW                 PB03_SETLOW()
#define COMM_RX2_SETHIGH                PB03_SETHIGH()

#elif (COMM_RX2_PIN == PB06)
#define COMM_RX2_UARTx                  CW_UART2
#define COMM_RX2_ENABLE                 PB06_AFx_UART2RXD()
#define COMM_RX2_DISABLE                PB06_AFx_GPIO()
#define COMM_RX2_SETLOW                 PB06_SETLOW()
#define COMM_RX2_SETHIGH                PB06_SETHIGH()

#else
#error("Comm TX2 pin define err")
#endif

#endif
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// #if (COMM_TX1_UARTx == CW_UART1)
#if (IS_UART1_PIN(COMM_TX1_PIN))
#define COMM_TX1_UART_CLK					SYSCTRL_APB1_PERIPH_UART1
// #elif(COMM_TX1_UARTx == CW_UART2)
#elif(IS_UART2_PIN(COMM_TX1_PIN))
#define COMM_TX1_UART_CLK					SYSCTRL_APB1_PERIPH_UART2
#endif

// #if (COMM_TX2_UARTx == CW_UART1)
#if (IS_UART1_PIN(COMM_TX2_PIN))
#define COMM_TX2_UART_CLK					SYSCTRL_APB1_PERIPH_UART1
// #elif(COMM_TX2_UARTx == CW_UART2)
#elif(IS_UART2_PIN(COMM_TX2_PIN))
#define COMM_TX2_UART_CLK					SYSCTRL_APB1_PERIPH_UART2
#endif

//中断
// #if (COMM_TX1_UARTx == CW_UART1)
#if (IS_UART1_PIN(COMM_TX1_PIN))
#define  COMM_TX1_UART_IRQ                UART1_IRQn
// #elif (COMM_TX1_UARTx == CW_UART2)
#elif (IS_UART2_PIN(COMM_TX1_PIN))
#define  COMM_TX1_UART_IRQ                UART2_IRQn
#endif

// #if (COMM_TX2_UARTx == CW_UART1)
#if (IS_UART1_PIN(COMM_TX2_PIN))
#define  COMM_TX2_UART_IRQ                UART1_IRQn
// #elif (COMM_TX2_UARTx == CW_UART2)
#elif (IS_UART2_PIN(COMM_TX2_PIN))
#define  COMM_TX2_UART_IRQ                UART2_IRQn
#endif
//////////////////////////////////////////////////////////////////////////

///IIC1 SDA
#if (IIC1_SDA_PIN == PA00)
#define IIC1_SDA_AFx                 PA00_AFx_I2C1SDA()
#elif (IIC1_SDA_PIN == PA05)
#define IIC1_SDA_AFx                 PA05_AFx_I2C1SDA()
#elif (IIC1_SDA_PIN == PA07)
#define IIC1_SDA_AFx                 PA07_AFx_I2C1SDA()
#elif (IIC1_SDA_PIN == PB00)
#define IIC1_SDA_AFx                 PB00_AFx_I2C1SDA()
#elif (IIC1_SDA_PIN == PB05)
#define IIC1_SDA_AFx                 PB05_AFx_I2C1SDA()
#else
#error("IIC1 SDA Pin err")
#endif

///IIC1 SCL
#if (IIC1_SCL_PIN == PA01)
#define IIC1_SCL_AFx                PA01_AFx_I2C1SCL()
#elif (IIC1_SCL_PIN == PA06)
#define IIC1_SCL_AFx                PA06_AFx_I2C1SCL()
#elif (IIC1_SCL_PIN == PA08)
#define IIC1_SCL_AFx                PA08_AFx_I2C1SCL()
#elif (IIC1_SCL_PIN == PB01)
#define IIC1_SCL_AFx                PB01_AFx_I2C1SCL()
#elif (IIC1_SCL_PIN == PB06)
#define IIC1_SCL_AFx                PB06_AFx_I2C1SCL()
#else
#error("IIC1 SCL Pin err")
#endif
///////////////////////////////////////////////////////////////////////////


/////////////////////////////////////////
#if (PAIR_KEY_PIN == PA08)
#define PAIR_KEY_PRESS()                  (PA08_GETVALUE() == FALSE)
#define PAIR_KEY_RELEASE()                (PA08_GETVALUE() == TRUE)
#elif (PAIR_KEY_PIN == PA02)
#define PAIR_KEY_PRESS()                  (PA02_GETVALUE() == FALSE)
#define PAIR_KEY_RELEASE()                (PA02_GETVALUE() == TRUE)
#endif


// #if  (KEY1_PIN == PA07)
// #define RECOR_KEY_PRESS()                  (PA07_GETVALUE() == FALSE)
// #define RECOR_KEY_RELEASE()                (PA07_GETVALUE() == TRUE)
// #elif (KEY1_PIN == PA04)
// #define RECOR_KEY_PRESS()                  (PA04_GETVALUE() == FALSE)
// #define RECOR_KEY_RELEASE()                (PA04_GETVALUE() == TRUE)
// #endif

#if (BT_RST_PIN == PA00)
#define BT_RST_PIN_SET_SIGH             (PA00_SETHIGH())
#define BT_RST_PIN_SET_LOW              (PA00_SETLOW())
#endif

#if  (BT_ON_PIN == PA01)
#define BT_ON_SET_HIGH                  (PA01_SETHIGH())
#define BT_OFF_SET_LOW                  (PA01_SETLOW())
#endif

uint8_t Pin_to_Pin(uint8_t pin);
GPIO_TypeDef* Pin_to_Port(uint8_t pin);
void Gpio_icp_uart_config(void);
void RCC_Configuration(void);
void ATIM_Configuration(void);
void LED_IIC_Set(void);
void GPIO_Configuration(void);
void UART_Configuration(void);
// void UART2_mode_Set(uint8_t direction,uint8_t mode);
void UART_mode_Set(UART_TypeDef* UARTx,uint8_t direction,uint8_t mode);
void NVIC_Configuration(void);
#endif
