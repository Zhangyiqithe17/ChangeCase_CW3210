
#include "user_gpio.h"

void ATIM_Configuration(void)
{
    /////////////////////////////////////////////////////////////////////////////////////
    ATIM_InitTypeDef ATIM_InitStruct = {DISABLE,0};

    ATIM_InitStruct.BufferState = ENABLE;               //使能缓存寄存器    
    ATIM_InitStruct.CounterAlignedMode = ATIM_COUNT_ALIGN_MODE_EDGE;    //边沿对齐
    ATIM_InitStruct.CounterDirection = ATIM_COUNTING_UP;        //向上计数；
    ATIM_InitStruct.CounterOPMode = ATIM_OP_MODE_REPETITIVE;    //连续运行模式   
    ATIM_InitStruct.Prescaler = 80-1;    // 80分频
    // ATIM_InitStruct.ReloadValue = 9999;                 // 重载周期9999+1
    ATIM_InitStruct.ReloadValue = 100-1;
    ATIM_InitStruct.RepetitionCounter = 0;              // 重复周期0

    ATIM_Init(&ATIM_InitStruct);
    ATIM_ITConfig(ATIM_IT_UIE, ENABLE);             // 有重复计数器溢出产生进入中断
   
    ATIM_Cmd(ENABLE);

    ////////////////////////////////////////////////////////////////////////////////////////////////////////////
}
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

    SYSCTRL_AHBPeriphClk_Enable(SYSCTRL_AHB_PERIPH_GPIOB, ENABLE);
    DEBUG_UART_APBClkENx(SYSCTRL_APB1_PERIPH_UART1, ENABLE);
    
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
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    GPIO_InitStructure.Pins = Pin_to_Pin(KEY_Pins);
    GPIO_Init(Pin_to_Port(KEY_Pins), &GPIO_InitStructure);
} 
/**
 * @brief 配置BT_ON
 *
 */
void BT_PIN_Configuration(void)
{
    //BT_ON_PIN
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.Pins = Pin_to_Pin(BT_ON_PIN) | Pin_to_Pin(BT_RST_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;//推挽输出
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_Init(Pin_to_Port(BT_ON_PIN), &GPIO_InitStructure);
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
    // GPIO_WritePin(COMM_UART_TX1_GPIO_PORT, COMM_UART_TX1_GPIO_PIN,GPIO_Pin_SET);    // 设置TXD的默认电平为高，空闲
    GPIO_WritePin(Pin_to_Port(DEBUG_TX_PIN), Pin_to_Pin(DEBUG_TX_PIN),GPIO_Pin_SET);    // 设置TXD的默认电平为高，空闲
    GPIO_InitStructure.Pins = Pin_to_Pin(DEBUG_TX_PIN);//COMM_UART_TX1_GPIO_PIN;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;//开漏输出
    // GPIO_Init(COMM_UART_TX1_GPIO_PORT, &GPIO_InitStructure);
    GPIO_Init(Pin_to_Port(DEBUG_TX_PIN), &GPIO_InitStructure);
     //UART TX RX 复用
    // PA03_AFx_UART2TXD();//COMM_TX1_DISABLE
    COMM_TX1_ENABLE;

    // GPIO_WritePin(Pin_to_Port(COMM_TX2_PIN), Pin_to_Pin(COMM_TX2_PIN),GPIO_Pin_SET);    // 设置TXD的默认电平为高，空闲
    // GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);//COMM_UART_TX1_GPIO_PIN;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_OD;//开漏输出
    // // GPIO_Init(COMM_UART_TX1_GPIO_PORT, &GPIO_InitStructure);
    // GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);
    //  //UART TX RX 复用
    // // PA03_AFx_UART2TXD();//COMM_TX1_DISABLE
    // COMM_TX2_ENABLE;
    // COMM_RX2_ENABLE;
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
 * @brief 配置LED驱动
 *
 */
void LED_IIC_Set(void)
{
    uint8_t LED_IIC_ADDR = 0xB6;
    GPIO_InitTypeDef GPIO_InitStructure = {0};
    GPIO_InitStructure.IT = GPIO_IT_NONE;
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pins = Pin_to_Pin(RSTN_PIN);
    GPIO_Init(Pin_to_Port(RSTN_PIN), &GPIO_InitStructure);

    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStructure.Pins = Pin_to_Pin(LED_ON_PIN);
    GPIO_Init(Pin_to_Port(LED_ON_PIN), &GPIO_InitStructure);

    SysTickDelay(1);
    PB04_SETHIGH();//RSTN拉高
    PA04_SETHIGH();//LED_ON拉高
    SysTickDelay(50);
    ICP_Write(LED_IIC_ADDR,0x11,0x93);
#if 1 //配置为LED模式
    ICP_Write(LED_IIC_ADDR,0x12,0x00);
    ICP_Write(LED_IIC_ADDR,0x13,0x00);
#endif
}

/**
 * @brief 配置GPIO
 *
 */
void GPIO_Configuration(void)
{
    GPIO_InitTypeDef GPIO_InitStructure = {0};

    ///////uart初始化
    // GPIO_InitStructure.Pins = DEBUG_UART_TX_GPIO_PIN;
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_Init(DEBUG_UART_TX_GPIO_PORT, &GPIO_InitStructure);
    Gpio_icp_uart_config();
    // GPIO_InitStructure.Pins = DEBUG_UART_RX_GPIO_PIN;
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;
    // GPIO_Init(DEBUG_UART_RX_GPIO_PORT, &GPIO_InitStructure);
    
    
    //UART TX RX 复用
    DEBUG_TX_ENABLE;
    // DEBUG_RX_ENABLE;

    //PB05 PB06 BES2710
    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);
    // GPIO_InitStructure.Mode = GPIO_MODE_INPUT_PULLUP;//GPIO_MODE_OUTPUT_PP
    GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);
    // GPIO_InitStructure.Pins = Pin_to_Pin(COMM_TX2_PIN);//COMM_TX2_PIN
    // GPIO_InitStructure.Mode = GPIO_MODE_OUTPUT_PP;
    // GPIO_Init(Pin_to_Port(COMM_TX2_PIN), &GPIO_InitStructure);

    GPIO_InitStructure.Pins = Pin_to_Pin(COMM_RX2_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_Init(Pin_to_Port(COMM_RX2_PIN), &GPIO_InitStructure);
    // COMM_TX2_DISABLE;
    // COMM_RX2_DISABLE;
    COMM_TX2_ENABLE;
    COMM_RX2_ENABLE;

#if (COMM_TX2_PIN != PB05)
    GPIO_InitStructure.Pins = Pin_to_Pin(PB05) | Pin_to_Pin(PB06);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_Init(Pin_to_Port(PB05), &GPIO_InitStructure);
#endif

    ///IRQ PB02
    GPIO_InitStructure.Pins = Pin_to_Pin(IRQ_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_InitStructure.IT = GPIO_IT_FALLING;//GPIO_IT_NONE;//GPIO_IT_FALLING 
    GPIO_Init(Pin_to_Port(IRQ_PIN), &GPIO_InitStructure);

    //HW_RST_PIN
    GPIO_InitStructure.Pins = Pin_to_Pin(HW_RST_PIN);
    GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    GPIO_Init(Pin_to_Port(HW_RST_PIN), &GPIO_InitStructure);
    GPIO_GPIO2RST();

    // if(KEY1_PIN == PA04){
    //     GPIO_InitStructure.Pins = Pin_to_Pin(PA07) | Pin_to_Pin(PA08);
    //     GPIO_InitStructure.Mode = GPIO_MODE_INPUT;
    //     // GPIO_InitStructure.IT = GPIO_IT_NONE;
    //     GPIO_Init(Pin_to_Port(PA07), &GPIO_InitStructure);
    // }    
    
    // KEY_Configuration(KEY1_PIN);
    KEY_Configuration(PAIR_KEY_PIN);
    BT_PIN_Configuration();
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
    
}

void UART_mode_Set(UART_TypeDef* UARTx,uint8_t direction,uint8_t mode)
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
    UART_InitStructure.UART_Mode = direction;
    UART_Init(UARTx, &UART_InitStructure);
    if(mode == UART_SINGLE)
        UARTx->CR1_f.SIGNAL = 1;
        // DEBUG_UARTx->CR1_f.SYNC = 1;
    else if(mode == UART_DOUBLE){
        UARTx->CR1_f.SIGNAL = 0;
        UARTx->CR1_f.SYNC = 0;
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
// #if (COMM_TX1_UART_IRQ != DEBUG_UART_IRQ)
//     NVIC_EnableIRQ(COMM_TX1_UART_IRQ);
// #endif

// #if (COMM_TX2_UART_IRQ != DEBUG_UART_IRQ)
//     NVIC_EnableIRQ(COMM_TX2_UART_IRQ);
// #endif
    NVIC_EnableIRQ(UART1_IRQn);
    //////ATIMER中断使能
    // __disable_irq();
    NVIC_SetPriority(ATIMER_IRQ, 1);
    NVIC_EnableIRQ(ATIMER_IRQ);
    NVIC_EnableIRQ(GPIOA_IRQn);
    NVIC_SetPriority(GPIOA_IRQn, 0);
    NVIC_EnableIRQ(GPIOB_IRQn);
    // __enable_irq();
    //////

    //IIC中断使能
#if 0
    NVIC_EnableIRQ(I2C1_IRQn);
#endif
    __enable_irq();
}