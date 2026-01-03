
#include "user_sy8805.h"





uint8_t IIC_Writedata[2]= {0x00};
uint8_t IIC_Readdata;

#if 1
uint8_t sy8805_fault_sta0[2];   	// Address: offset (0x10)
uint8_t sy8805_fault_sta1[2];   	// Address: offset (0x11)	
uint8_t sy8805_fault_sta2[2];   	// Address: offset (0x12)
uint8_t sy8805_chip_sta[2];     	// Address: offset (0x13)
uint8_t sy8805_vox_sta[2];      	// Address: offset (0x14)
uint8_t sy8805_vdpm_vdd_chgen[2];	// Address: offset (0x20)
uint8_t sy8805_vfloat[2];       	// Address: offset (0x21)
uint8_t sy8805_icc[2];     		// Address: offset (0x22)
uint8_t sy8805_itc_iterm[2];    	// Address: offset (0x23)
uint8_t sy8805_vpmid[2];    		// Address: offset (0x25)
uint8_t sy8805_i2c_wdt[2];    	// Address: offset (0x26)	
uint8_t sy8805_bst_comm_en[2];   	// Address: offset (0x27)	
uint8_t sy8805_xsen[2];    		// Address: offset (0x31)
uint8_t sy8805_rst_wakeup[2];    	// Address: offset (0x35)
uint8_t sy8805_vox_conf[2];     	// Address: offset (0x37)
uint8_t sy8805_led[2];   			// Address: offset (0x39)
uint8_t sy8805_irq_en0[2];   		// Address: offset (0x40)
uint8_t sy8805_irq_en1[2];   		// Address: offset (0x41)
uint8_t sy8805_i2c_cmd[2];   		// Address: offset (0x4f)
uint8_t sy8805_wdt_rst[2];   		// Address: offset (0x5a)
uint8_t sy8805_i2c_devid[2];   	// Address: offset (0x5b)
uint8_t sy8805_user_ram[2];   	// Address: offset (0x5c)
#endif

uint8_t sy8805_st_bVbusUVL[2];// VBUS输入欠压信号<4.5V
uint8_t sy8805_st_bVbusOVP[2];// VBUS输入过压信号>6V
uint8_t sy8805_st_bBoostUV[2];// boostUV 异常(vbat欠压)

uint8_t sy8805_st_bVOL_OCP[2];// VOL 过流保护
uint8_t sy8805_st_bVOR_OCP[2];// VOR 过流保护
// uint8_t sy8805_st_bPMID_OCP_SHP[2];// PMID 过流保护、短路保护
// uint8_t sy8805_st_bCHIP_OTP[2];// 过热异常指示
// uint8_t sy8805_st_bVDPM[2];// VDPM 状态指示
uint8_t sy8805_st_bChipStat[2];// 系统状态指示
// uint8_t sy8805_st_bINIT_OK[2];// 芯片初始化完成状态
// uint8_t sy8805_st_bKeyPress[2];// KEY 管脚状态
uint8_t sy8805_st_bHallOpen[2];// HALL 管脚状态
uint8_t sy8805_st_bChgerror[2];// usb输入时，过压或欠压标志
uint8_t sy8805_st_bBoosterr[2];// bat欠压无法升压5V标志

uint8_t sy8805_st_bVOL_Loadon[2];// VOL 负载存在状态
uint8_t sy8805_st_bVOR_Loadon[2];// VOR 负载存在状态
uint8_t sy8805_st_bVOL_LoadIn[2];// VOL 负载插入状态
uint8_t sy8805_st_bVOR_LoadIn[2];// VOR 负载插入状态
uint8_t sy8805_st_bVOL_Ioff[2];// VOL 轻载状态
uint8_t sy8805_st_bVOR_Ioff[2];// VOR 轻载状态

static uint8_t icp_bspshort_cnt;	// pogopin短路计时器
//static uint8_t icp_bspshort_time;	// pogopin短路测试时间
static uint8_t icp_chgerr_cnt;	// 充电盒充电错误（欠压或过压）

static uint8_t icp_Bbspshort_cnt;	// 背夹pogopin短路计时器

//static uint8_t vbus_in_cnt;
static uint8_t vbus_out_cnt;

static uint8_t icp_boosterr_cnt;	// vbat欠压无法升压5V的标志计数器



extern I2C_ErrorDef I2C_MasterSendDataToSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
extern I2C_ErrorDef I2C_MasterRecDataFromSlave(I2C_TypeDef* I2Cx,uint8_t u8SlaveAddr, uint8_t* pu8Data, uint32_t u32Len);
uint8_t ICP_Read(uint8_t reg)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    uint8_t read_Ret = 0;
    IIC_Readdata = reg; //寄存器地址
    IIC_Send_p = &IIC_Readdata;
    IIC_Send_length = 1;
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Re:%d-%d\n",send_ret,IIC_Readdata);
    return 0;
}

void ICP_Write(uint8_t reg, uint8_t wbuf)
{
    uint8_t send_ret = 0;
    uint32_t Send_Time = 0;
    IIC_Send_length = 2;     // 发送的数据长度
    IIC_Writedata[0] = reg;//寄存器地址
    IIC_Writedata[1] = wbuf;//写入数值
    IIC_Send_p = &IIC_Writedata[0];
    send_ret = I2C_MasterSendDataToSlave(CW_I2C1,I2C_SLAVEADDRESS,IIC_Send_p,IIC_Send_length);
    printf("Wr:%d\n",send_ret);
}







