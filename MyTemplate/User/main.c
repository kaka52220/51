#include <STC15F2K60S2.H>
#include "Def.h"
#include "hc573.h"
#include "LQ12864.h"
#include "intrins.h"
#include "Key.h"
#include "Seg.h"
#include "DS18B20.h"
#include "LED.h"
#include "PCF8591.h"
#define L1  P00
#define L2  P01
#define L3  P02
#define L4  P03
uchar Key_Val,Key_Down,Key_Up,Key_Old;
uchar Flag=0,Model=0;
uchar Seg_Pos=1;
uchar Seg_Buf[] = {0,16,16,16,16,16,16,16,16};//第一位无效
uchar Seg_Buf_point[] = {0,0,0,0,0,0,0,0,0};//第一位无效
unsigned int seg_slow=0,key_slow=0,temp;
unsigned long x_Show,x;
uchar Time =50,Value = 25;
void Delay500ms(void)	//@12.000MHz
{
	unsigned char data i, j, k;

	_nop_();
	i = 4;
	j = 205;
	k = 187;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}

//定时器初始化
void Timer0_Init(void)		//1毫秒@12.000MHz
{
	//AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式
	TMOD |= 0x01;
	TL0 = 0x18;				//设置定时初始值
	TH0 = 0xFC;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
	ET0 = 1;//打开
	EA = 1;//开始计时
}
void Key_Prc(void)
{
	if(key_slow) return;
		key_slow = 1;
		Key_Val = Key_Read();
		Key_Down = Key_Val & (Key_Val ^ Key_Old);
		Key_Up	= ~Key_Val & (Key_Val ^ Key_Old); 
		Key_Old = Key_Val;
	switch(Key_Down)
	{
		case 4:	Flag = (Flag +1) % 3;break;
		case 5:	Model = (Model +1) % 2;break;
	}
	if(Flag == 1 && Key_Down == 8) { Value--;}
	if(Flag == 1 && Key_Down == 9) { Value++;}
}

void diaplay(void)
{
	if(Flag == 0)
	{	
		temp= Read_Temp();
		Seg_Buf[1] = 12;
		Seg_Buf[2] = 16;
		Seg_Buf[3] = 16;
		Seg_Buf[4] = 16;
		Seg_Buf[5] = temp/1000%10 ;
		Seg_Buf[6] = temp/100%10 ;
		Seg_Buf_point[6] = 1;
		Seg_Buf[7] = temp/10%10 ;
		Seg_Buf[8] = temp/1%10 ;
	}
	if(Flag == 1)
	{	
		Seg_Buf[1] = 17;
		Seg_Buf[2] = 16;
		Seg_Buf[3] = 16;
		Seg_Buf[4] = 16;
		Seg_Buf[5] = 16;
		Seg_Buf[6] = 16 ;
		Seg_Buf_point[6] =0;
		Seg_Buf[7] = Value/10%10 ;
		Seg_Buf[8] = Value/1%10 ;
	}
	if(Flag == 2)
	{
		temp= Read_Temp();
			if(Model == 0)//模式1 
		{    
			if ((temp/1000%10)*10+temp/100%10 < Value)		x = 0 ; 
			else 
		x = 255; 
		PCF8591_Write(x);
		}  	
	if(Model == 1)//模式2
		{	
			if ((temp/1000%10)*10+temp/100%10 <= 20)				x = 51 ;		
			else if ((temp/1000%10)*10+temp/100%10 >= 40)	 x = 204; 
			else 
				x = (unsigned long)(153.0/20*(float)temp/100-102);
			PCF8591_Write(x);
		}
		x_Show = (x*500)/255;
		Seg_Buf[1] = 10;
		Seg_Buf[2] = 16;
		Seg_Buf[3] = 16;
		Seg_Buf[4] = 16;
		Seg_Buf[5] = 16;
		Seg_Buf[6] =x_Show/100%10;
		Seg_Buf_point[6] =1;
		Seg_Buf[7] = x_Show/10%10 ;
		Seg_Buf[8] = x_Show/1%10 ;
	}
}
void seg_proc(void)
{
	if(seg_slow) return;
		seg_slow = 1;
	diaplay();
}
void Sys_Init(void)
{
	hc573(0);
	P0 = 0xff;
	hc573(4);
	hc573(0);
}
void LED()
{
	Sys_Init();
	if(Flag==0) 
	{
		hc573(0);
		L2 = 0;
		hc573(4);
		hc573(0);
	}
	else 
	{
		hc573(0);
		L2 = 1;
		hc573(4);
		hc573(0);
	}
	if(Flag == 1)
	{
		hc573(0);
		L3 = 0;
		hc573(4);
		hc573(0);
	}
	else 
	{
		hc573(0);
		L3 = 1;
		hc573(4);
		hc573(0);
	}
	if(Flag == 2)
	{
		hc573(0);
		L4 = 0;
		hc573(4);
		hc573(0);
	}
	else 
	{
		hc573(0);
		L4 = 1;
		hc573(4);
		hc573(0);
	}
	if(Model == 0)
	{
		hc573(0);
		L1 = 0;
		hc573(4);
		hc573(0);
	}
	else
	{
		hc573(0);
		L1 = 1;
		hc573(4);
		hc573(0);
	}
}
void Timer0Server() interrupt 1
{
	TL0 = 0x18;				//设置定时初始值
	TH0 = 0xFC;				//设置定时初始值
	if(++key_slow ==5 ) key_slow=0;//键盘减速
	if(++Seg_Pos ==9 ) Seg_Pos=1;//显示1~5共5位数
	if(++seg_slow == 300 ) seg_slow=0;//数码管减速
	Nixie(Seg_Pos,Seg_Buf[Seg_Pos],Seg_Buf_point[Seg_Pos]);
	LED();
}
void main()
{
	Sys_Init();
	Timer0_Init();
	temp= Read_Temp();
	Delay500ms();
//	hc573(4);
//	P0 = 0xff;
//	hc573(0);
	//PCF8591_Write(102);	
	while(1)
	{
			Key_Prc();
			seg_proc();
		//	LED();
	
		}	
}