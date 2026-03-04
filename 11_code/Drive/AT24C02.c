/*	#   I2C代码片段说明
	1. 	本文件夹中提供的驱动代码供参赛选手完成程序设计参考。
	2. 	参赛选手可以自行编写相关代码或以该代码为基础，根据所选单片机类型、运行速度和试题
		中对单片机时钟频率的要求，进行代码调试和修改。
*/
#include <STC15F2K60S2.H>
#include <intrins.H>
#include "AT24C02.h"
#define DELAY_TIME	10
sbit scl = P2^0;
sbit sda = P2^1;
//
static void I2C_Delay(unsigned char n)
{
    do
    {
        _nop_();_nop_();_nop_();_nop_();_nop_();
        _nop_();_nop_();_nop_();_nop_();_nop_();
        _nop_();_nop_();_nop_();_nop_();_nop_();		
    }
    while(n--);      	
}

//
void I2CStart(void)
{
    sda = 1;
    scl = 1;
	I2C_Delay(DELAY_TIME);
    sda = 0;
	I2C_Delay(DELAY_TIME);
    scl = 0;    
}

//
void I2CStop(void)
{
    sda = 0;
    scl = 1;
	I2C_Delay(DELAY_TIME);
    sda = 1;
	I2C_Delay(DELAY_TIME);
}

//
void I2CSendByte(unsigned char byt)
{
    unsigned char i;
	
    for(i=0; i<8; i++){
        scl = 0;
		I2C_Delay(DELAY_TIME);
        if(byt & 0x80){
            sda = 1;
        }
        else{
            sda = 0;
        }
		I2C_Delay(DELAY_TIME);
        scl = 1;
        byt <<= 1;
		I2C_Delay(DELAY_TIME);
    }
	
    scl = 0;  
}

//
unsigned char I2CReceiveByte(void)
{
	unsigned char da;
	unsigned char i;
	for(i=0;i<8;i++){   
		scl = 1;
		I2C_Delay(DELAY_TIME);
		da <<= 1;
		if(sda) 
			da |= 0x01;
		scl = 0;
		I2C_Delay(DELAY_TIME);
	}
	return da;    
}

//
unsigned char I2CWaitAck(void)
{
	unsigned char ackbit;
	
    scl = 1;
	I2C_Delay(DELAY_TIME);
    ackbit = sda; 
    scl = 0;
	I2C_Delay(DELAY_TIME);
	
	return ackbit;
}

//
void I2CSendAck(unsigned char ackbit)
{
    scl = 0;
    sda = ackbit; 
	I2C_Delay(DELAY_TIME);
    scl = 1;
	I2C_Delay(DELAY_TIME);
    scl = 0; 
	sda = 1;
	I2C_Delay(DELAY_TIME);
}
#ifdef AT24C02
/**
    *  @brief 在AT24C02指定地址写入一个字节
    *  @param	Place 指定写入地址
		*  @param	Word 指定写入的数据
    *  @retval 
    */ 
void EEPROM_W(unsigned char Place, unsigned char Word)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(Place);
	I2CWaitAck();
	I2CSendByte(Word);
	I2CWaitAck();
	I2CStop();
}
/**
    *  @brief 在AT24C02指定地址读出一个字节.注意在写入一个字节后不能立刻读出,需要twr(约5ms)时间让EEPROM内部写入数据,详见 P7 specification 
    *  @param	Place 指定读出地址
    *  @retval unsigned char 指定地址读出的字节
    */ 
unsigned char EEPROM_R(unsigned char Place)
{
	unsigned char temp;
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(Place);
	I2CWaitAck();
	I2CStart();
	I2CSendByte(0xa1);
	I2CWaitAck();
	temp = I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	return temp;
}
#endif

#ifdef PCF8591
/**
    *  @brief single-ended AD 
    *  @param	AINChannel  AIN0 0; AIN1 1; AIN2 2; AIN3 3;
    *  @retval Adc_Value 
    */ 
unsigned char PCF_AD(unsigned char AINChannel)
{
	unsigned char Adc_Value;
	I2CStart();
	I2CSendByte(0x90);  //地址; fixed part 1001 programmable; part 000; W 0
	I2CWaitAck();
	I2CSendByte(AINChannel + 0x00);  // control Byte;0x40为允许DAC,0x00为不允许DAC; P6 specification;
	I2CWaitAck();
	
	I2CStart();
	I2CSendByte(0x91);  // 地址 R 
	I2CWaitAck();
	Adc_Value = I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	return Adc_Value;
}
#endif