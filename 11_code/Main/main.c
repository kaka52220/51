#include <STC15F2K60S2.H>
#include <stdio.h>
#include "seg.h"
#include "AT24C02.h"
// 数据乱动,跟预设的不一样时可能是  数据类型错误
void Seg_Proc(void);

void T1_Init(void)                  	// 1毫秒@12.000MHz
{
  AUXR &= 0xBF;                     	// 定时器时钟12T模式
  TMOD &= 0x0F;                     	// 设置定时器模式
  TL1 = 0x18;                       	// 设置定时初值（24）
  TH1 = 0xFC;                       	// 设置定时初值（252）
  TF1 = 0;                          	// 清除TF1标志
  TR1 = 1;                           	// 定时器1开始计时
  ET1 = 1;                           	// 允许T1中断
  EA  = 1;                           	// 允许系统中断
}

       unsigned int  uiTms;         	// 毫秒值
       unsigned int  uiSec;         	// 秒值
unsigned int  uiSeg_Dly;     	// 显示刷新延时
unsigned char ucSeg_Dly;     	// 显示移位延时
unsigned char ucKey_Dly;     	// 按键刷新延时 
unsigned int  uiData_Dly;    	// 数据采集延时
void T1_Proc(void) interrupt 3
{
  if (++uiTms == 1000)              	// 1s时间到
  {
    uiTms = 0;
    uiSec++;
  }
  uiSeg_Dly++;
  ucSeg_Dly++;
  ucKey_Dly++;
  uiData_Dly++;
}
void Delay6ms(void)	//@12.000MHz
{
	unsigned char data i, j;

	i = 71;
	j = 6;
	do
	{
		while (--j);
	} while (--i);
}



unsigned char AD;
unsigned int b=123;
int main(void)
{
	T1_Init();
//	EEPROM_W(1,123);
//	Delay6ms();
//	Word = EEPROM_R(1);
	//
	while(1)
	{
		AD = PCF_AD(3);
		Seg_Proc();
	}
}

unsigned char Seg_Char[12];    	// 显示字符
unsigned char Seg_Code[8];      	// 显示代码 
unsigned char ucSeg_Pos;
void Seg_Proc(void)
{
	if(uiSeg_Dly > 300)
		{
		uiSeg_Dly = 0;
		//state =++state&7;
		sprintf(Seg_Char,"%u",(unsigned int)AD);
		Seg_Tran(Seg_Char,Seg_Code);
		}
	if(ucSeg_Dly >= 2)
	{
		ucSeg_Dly = 0;
		Seg_Disp(Seg_Code[ucSeg_Pos], ucSeg_Pos);
    ucSeg_Pos = ++ucSeg_Pos & 7;  	// 数码管循环显示
	}
}