#include <REGX52.H>
#include <REGX52.H>

#include <onewire.H>
#include <iic.H>
#define uchar unsigned char
#define uint unsigned int
sbit K1 = P4^4;
sbit K2 = P4^2;
sbit K3 = P3^3;
sbit K4 = P3^2;
sbit L1 = P0^0;
sbit L2 = P0^1;
sbit L3 = P0^2;
sbit L4 = P0^3;

code uchar Seg_Table[] ={0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xc6,0xa1,0x86,0x8e,0x8c}; //10A 11b 12c 13d 14e  15f 
code uchar Seg_Table_dot[] ={0x40,0x79,0x24,0x30,0x19,0x12,0x02,0x78,0x00,0x10,0x08,0x03,0x46,0x21,0x06,0x0e}; //10A 11b 12c 13d 14e  15f 

uchar flag_S4,key_up=1,cs=25,dat,model;
uint temp,dac;

//==================函数声明区=======================================
void hc573(uchar channel);
void Init_system();
void delay_s(uchar t);
void delay_l(uchar xms);
void Nixie(uchar loc,num);
void Nixie_dot(uchar loc,num);
void display();
void LED();
//===================================================================
void hc573(uchar channel)
{
	switch(channel)
	{
		case 4: P2 = (P2 & 0x1f) | 0x80; break; //LED
		case 5: P2 = (P2 & 0x1f) | 0xa0; break; //蜂鸣器
		case 6: P2 = (P2 & 0x1f) | 0xc0; break; //数码管位选
		case 7: P2 = (P2 & 0x1f) | 0xe0; break; //数码管段选
		case 0: P2 = (P2 & 0x1f) | 0x00; break;
	}
}
void delay_s(uchar t)
{
	while(t--);
}
void delay_l(uchar xms)
{
	unsigned char i, j;
	i = 12;
	j = 169;
	for(;xms>0;xms--)
	{
		do
		{
			while (--j);
		} while (--i);
	}
}




void Nixie(uchar loc,num)
{
	hc573(0);
	P0 = 0x01<<(loc-1);
	hc573(6);
	hc573(0);
	
	P0 = Seg_Table[num];
	hc573(7);
	delay_s(500);
	P0 = 0xff;
	hc573(0);
	
}
void Nixie_dot(uchar loc,num)
{
	hc573(0);
	P0 = 0x01<<(loc-1);
	hc573(6);
	hc573(0);
	P0 = Seg_Table_dot[num];
	hc573(7);
	delay_s(500);
	P0 = 0xff;
	hc573(0);
}
void Init_system()
{
	hc573(0);
	P0 = 0x00;
	hc573(5);
	hc573(0);
	P0 = 0xff;
	hc573(4);
	hc573(0);
}

void display()
{
	if(flag_S4 == 0)
	{
		Nixie(1,12);
		Nixie(5,temp%10000/1000);
		Nixie_dot(6,(temp%1000)/100);
		Nixie(7,(temp%100/10));
		Nixie(8,temp%10);
	}
	if(flag_S4 == 1)
	{
		Nixie(1,16);
		Nixie(7,cs/10);
		Nixie(8,cs%10);
	}
	if(flag_S4 == 2)
	{
		if(model == 0)
		{
			if(temp%10000/1000*10+(temp%1000)/100> cs)
			{
				dat = 255;
				Nixie_dot(6,5);
				Nixie(7,0);
				Nixie(8,0);
			}
			else 
			{
				dat=0;
				Nixie_dot(6,0);
				Nixie(7,0);
				Nixie(8,0);
			}
			Write_PCF(dat);
			Nixie(1,10);
		}
		
		if(model == 1)
		{
			if(temp%10000/1000*10+(temp%1000)/100<20) dac = 100;
			if((temp%10000/1000*10+(temp%1000)/100>=20)&&(temp%10000/1000*10+(temp%1000)/100<=40)) 
				dac = 0.15*(temp%10000/1000*1000+(temp%1000)/100*100+temp%100/10*10+temp%10) - 200;
			if(temp%10000/1000*10+(temp%1000)/100>40) dac = 400;
			dat = dac * 51;
			Write_PCF(dat);
			Nixie(1,10);
			Nixie_dot(6,dac/100);
			Nixie(7,dac / 10 %10);
			Nixie(8,dac % 10);
		}
	}
}
void LED()
{
	if(flag_S4==0) 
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
	if(flag_S4 == 1)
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
	if(flag_S4 == 2)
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
	if(model == 0)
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

void main()
{
	Init_system();
	temp=Read_Temp();
	delay_l(85);
	while(1)
	{
		temp=Read_Temp();
		display();
		Key_Scan();
		LED();
	}
}