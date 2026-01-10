
#include "user_gpio.h"


/**
 * @brief 配置RCC
 *
 */
void RCC_Configuration(void)
{
    //SYSCLK = HSI = 8MHz = HCLK = PCLK
    // SYSCTRL_HSI_Enable(SYSCTRL_HSIOSC_DIV6);

    //外设时钟使能
    SYSCTRL_AHBPeriphClk_Enable(DEBUG_UART_GPIO_CLK, ENABLE);
    DEBUG_UART_APBClkENx(DEBUG_UART_CLK, ENABLE);
    
}  

uint8_t Pin_to_Pin(uint8_t pin)
{
    return 0x1<<(pin/2);
}

GPIO_TypeDef* Pin_to_Port(uint8_t pin)
{
    // if(pin%2 == 0)
    //     return CW_GPIOA;
    // else    
    //     return CW_GPIOB;
    return ((pin%2)?CW_GPIOB:CW_GPIOA);
}

/**
 * @brief 配置LED
 *
 */
void LED_Configuration(uint8_t LED_Pins)
{
    ////// LED引脚初始化
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pins = Pin_to_Pin(LED_Pins);
    GPIO_Init(Pin_to_Port(LED_Pins), &GPIO_InitStructure);
} 

/**
 * @brief 配置KEY
 *
 */
void KEY_Configuration(uint8_t KEY_Pins)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    ////// KEY引脚初始化
    GPIO_InitStructure.IT = GPIO_IT_FALLING;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.Pins = Pin_to_Pin(KEY_Pins);
    GPIO_Init(Pin_to_Port(KEY_Pins), &GPIO_InitStructure);
} 
/**
 * @brief 配置UART
 *
 */
void Gpio_icp_uart_config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    ////1、UART1的通信引脚配置---PA03，开漏输出
    //TX1
    GPIO_WritePin(COMM_UART_TX1_GPIO_PORT, COMM_UART_TX1_GPIO_PIN,GPIO_Pin_SET);    // 设置TXD的默认电平为高，空闲
    GPIO_InitStructure.Pins = COMM_UART_TX1_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;//开漏输出
    GPIO_Init(COMM_UART_TX1_GPIO_PORT, &GPIO_InitStructure);
     //UART TX RX 复用
    // PA03_AFx_UART2TXD();//COMM_TX1_DISABLE()
}

/**
 * @brief 配置IIC
 *
 */
void IIC_Configuration(uint8_t IICx)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    if(IICx == IIC1){
        // PA05_AFx_I2C1SDA();
        IIC1_SDA_AFx;
        // PA06_AFx_I2C1SCL();
        IIC1_SCL_AFx;
        // GPIO_InitStructure.Pins = I2C1_SCL_GPIO_PIN | I2C1_SDA_GPIO_PIN;
        GPIO_InitStructure.Pins = Pin_to_Pin(IIC1_SDA_PIN) | Pin_to_Pin(IIC1_SCL_PIN);
        GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
        // GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
        GPIO_Init(Pin_to_Port(IIC1_SDA_PIN), &GPIO_InitStructure);
    }
    
} 

/**
 * @brief 配置GPIO
 *
 */
void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    ///////uart初始化
    GPIO_InitStructure.Pins = DEBUG_UART_TX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(DEBUG_UART_TX_GPIO_PORT, &GPIO_InitStructure);

    GPIO_InitStructure.Pins = DEBUG_UART_RX_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_Init(DEBUG_UART_RX_GPIO_PORT, &GPIO_InitStructure);

    //UART TX RX 复用
    DEBUG_UART_AFTX;
    DEBUG_UART_AFRX;

#if 0
    ////1、UART1的通信引脚配置---PA06，开漏输出
    GPIO_WritePin(CW_GPIOA, GPIO_PIN_6,GPIO_Pin_SET);    // 设置TXD的默认电平为高，空闲
    GPIO_InitStructure.Pins = GPIO_PIN_6;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;//开漏输出
    GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
     //UART TX RX 复用
    PA06_AFx_UART1TXD();
#else
    Gpio_icp_uart_config();
#endif
    // //PB02 LED2引脚初始化
    // GPIO_InitStructure.IT = GPIO_IT_NONE;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStructure.Pins = GPIO_PIN_2;
    // GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    LED_Configuration(PB02);

    //////PB03 LED1引脚初始化
    // GPIO_InitStructure.IT = GPIO_IT_NONE;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_InitStructure.Pins = GPIO_PIN_3;
    // GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    LED_Configuration(PB03);

    // ///////PB04 S1按键引脚初始化
    // GPIO_InitStructure.IT = GPIO_IT_FALLING;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.Pins = GPIO_PIN_4;
    // GPIO_Init(CW_GPIOB, &GPIO_InitStructure);
    KEY_Configuration(PB04);

    ///////PA06 S2按键引脚初始化
    // GPIO_InitStructure.IT = GPIO_IT_FALLING;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    // GPIO_InitStructure.Pins = GPIO_PIN_6;
    // GPIO_Init(CW_GPIOA, &GPIO_InitStructure);
    // KEY_Configuration(PA06);

    ///IIC初始化
    // PA05_AFx_I2C1SDA();
	// PA06_AFx_I2C1SCL();
    // GPIO_InitStructure.Pins = I2C1_SCL_GPIO_PIN | I2C1_SDA_GPIO_PIN;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;
    // GPIO_Init(I2C1_SCL_GPIO_PORT, &GPIO_InitStructure);
    IIC_Configuration(IIC1);
    
}

/**
 * @brief 配置UART
 *
 */
void UART_Configuration(void)
{
    UART_InitTypeDef UART_InitStructure = {0};

    UART_InitStructure.UART_BaudRate = DEBUG_UART_BaudRate;
    UART_InitStructure.UART_Over = UART_Over_16;
    UART_InitStructure.UART_Source = UART_Source_PCLK;
    UART_InitStructure.UART_UclkFreq = DEBUG_UART_UclkFreq;
    UART_InitStructure.UART_StartBit = UART_StartBit_FE;
    UART_InitStructure.UART_StopBits = UART_StopBits_1;
    UART_InitStructure.UART_Parity = UART_Parity_No ;
    UART_InitStructure.UART_HardwareFlowControl = UART_HardwareFlowControl_None;
    UART_InitStructure.UART_Mode = UART_Mode_Rx | UART_Mode_Tx;
    UART_Init(DEBUG_UARTx, &UART_InitStructure);
    DEBUG_UARTx->CR1_f.SIGNAL = 1;//配置为单线半双工模式

    // if(DEBUG_UARTx != COMM_TX1_UARTx)
    {
        UART_InitStructure.UART_BaudRate = COMM_UART_BaudRate;
        UART_InitStructure.UART_UclkFreq = COMM_UART_UclkFreq;
        UART_Init(COMM_TX1_UARTx, &UART_InitStructure);
        COMM_TX1_UARTx->CR1_f.SIGNAL = 1;//配置为单线半双工模式
    }
    
}

/**
 * @brief 配置NVIC
 * 中断使能
 */
void NVIC_Configuration(void)
{
    __disable_irq();
    //优先级，无优先级分组
    // NVIC_SetPriority(DEBUG_UART_IRQ, 0);
    //UARTx中断使能
    NVIC_EnableIRQ(DEBUG_UART_IRQ);
#if (COMM_TX1_UART_IRQ != DEBUG_UART_IRQ)
    NVIC_EnableIRQ(COMM_TX1_UART_IRQ);
#endif

#if (COMM_TX2_UART_IRQ != DEBUG_UART_IRQ)
    NVIC_EnableIRQ(COMM_TX2_UART_IRQ);
#endif
    //////ATIMER中断使能
    // __disable_irq();
    NVIC_SetPriority(ATIMER_IRQ, 1);
    NVIC_EnableIRQ(ATIMER_IRQ);
    // __enable_irq();
    //////

    //IIC中断使能
#if 0
    NVIC_EnableIRQ(I2C1_IRQn);
#endif
    __enable_irq();
}