/***************************************************************************************
* Copyright (C) 2025 Ã×´×µç×Ó¹¤×÷ÊÒ
*
* °æ±¾         £ºV4T
* ×÷Õß         £ºÃ×´×µç×Ó¹¤×÷ÊÒ
* ÃèÊö         £º¸Ã°æ±¾ÎªV2°æ±¾µÄ¸Ä½ø°æ£¬Õë¶Ô4TÆ½Ì¨×öÁË×¨ÏîÓÅ»¯£¬ĞŞ¸´ÁË´ËÇ°°æ±¾µÄÈô¸ÉBug
*
* °æÈ¨¹éÃ×´×µç×Ó¹¤×÷ÊÒËùÓĞ£¬²¢±£ÁôËùÓĞÈ¨Á¦¡£
* Î´¾­Ã÷È·ÊéÃæĞí¿É£¬ÈÎºÎ¸öÈË»ò»ú¹¹²»µÃÉÃ×ÔÓÃÓÚÉÌÒµÓÃÍ¾¡£
***********************************************************************************************/

/* Í·ÎÄ¼şÉùÃ÷Çø */
#include <STC15F2K60S2.H>//µ¥Æ111111111111111111¬»ú¼Ä´æÆ÷×¨ÓÃÍ·ÎÄ¼ş
#include <Init.h>//³õÊ¼»¯µ×²ãÇı¶¯×¨ÓÃÍ·ÎÄ¼ş
#include <Led.h>//Ledµ×²ãÇı¶¯×¨ÓÃÍ·ÎÄ¼ş
#include <Key.h>//°´¼üµ×²ãÇı¶¯×¨ÓÃÍ·ÎÄ¼ş
#include <Seg.h>//ÊıÂë¹Üµ×²ãÇı¶¯×¨ÓÃÍ·ÎÄ¼ş
#include <Uart.h>//´®¿Úµ×²ãÇı¶¯×¨ÓÃÍ·ÎÄ¼ş
#include <string.h>
#include <LCD1602.h>
#include <ds18b20.h>
/* ±äÁ¿ÉùÃ÷Çø */
unsigned char Key_Val,Key_Down,Key_Old,Key_Up;//°´¼ü×¨ÓÃ±äÁ¿
unsigned char Key_Slow_Down;//°´¼ü¼õËÙ×¨ÓÃ±äÁ¿
unsigned char Seg_Buf[8] = {10,10,10,10,10,10,10,10};//ÊıÂë¹ÜÏÔÊ¾Êı¾İ´æ·ÅÊı×é
unsigned char Seg_Pos;//ÊıÂë¹ÜÉ¨Ãè×¨ÓÃ±äÁ¿
idata unsigned int Seg_Slow_Down;//ÊıÂë¹Ü¼õËÙ×¨ÓÃ±äÁ¿
idata unsigned char ucLed[8] = {0,0,0,0,0,0,0,0};//LedÏÔÊ¾Êı¾İ´æ·ÅÊı×é
idata unsigned char Uart_Recv[10];//´®¿Ú½ÓÊÕÊı¾İ´¢´æÊı×é Ä¬ÈÏ10¸ö×Ö½Ú Èô½ÓÊÕÊı¾İ½Ï³¤ ¿É¸ü¸Ä×î´ó×Ö½ÚÊı
idata unsigned char Uart_Recv_Index;//´®¿Ú½ÓÊÕÊı×éÖ¸Õë
unsigned int temp;
/* ´®¿ÚÊı¾İ */
idata unsigned char Uart_Recv_Tick;     // ´®¿Ú½ÓÊÕÊ±¼ä±êÖ¾
idata unsigned char Uart_Rx_Flag;
/* ¼üÅÌ´¦Àíº¯Êı */
void Key_Proc()
{
    if(Key_Slow_Down<10) return;
    Key_Slow_Down = 0;//¼üÅÌ¼õËÙ³ÌĞò

    Key_Val = Key_Read();//ÊµÊ±¶ÁÈ¡¼üÂëÖµ
    Key_Down = Key_Val & (Key_Old ^ Key_Val);//²¶×½°´¼üÏÂ½µÑØ
    Key_Up = ~Key_Val & (Key_Old ^ Key_Val);//²¶×½°´¼üÉÏ½µÑØ
    Key_Old = Key_Val;//¸¨ÖúÉ¨Ãè±äÁ¿

}



/* ÆäËûÏÔÊ¾º¯Êı */
void Led_Proc()
{

}

/* ´®¿Ú´¦Àíº¯Êı */
void Uart_Proc()
{
    if (Uart_Recv_Index == 0) return; // ÎŞÊı¾İ£¬Ö±½Ó·µ»Ø
    if (Uart_Recv_Tick >= 10)
    { // Èô½ÓÊÕ³¬Ê±£¬¶ÔÊı¾İ¶ÁÈ¡£¬Çå¿Õ»º´æÇø
        Uart_Rx_Flag = 0;
        Uart_Recv_Tick = 0;

        memset(Uart_Recv, 0, Uart_Recv_Index); // Çå¿Õ½ÓÊÕÊı¾İ
        Uart_Recv_Index = 0;
    }
}

/* ¶¨Ê±Æ÷0ÖĞ¶Ï³õÊ¼»¯º¯Êı */
void Timer0Init(void)		//1ºÁÃë@12.000MHz
{
    AUXR &= 0x7F;		//¶¨Ê±Æ÷Ê±ÖÓ12TÄ£Ê½
    TMOD &= 0xF0;		//ÉèÖÃ¶¨Ê±Æ÷Ä£Ê½
    TL0 = 0x18;		//ÉèÖÃ¶¨Ê±³õÊ¼Öµ
    TH0 = 0xFC;		//ÉèÖÃ¶¨Ê±³õÊ¼Öµ
    TF0 = 0;		//Çå³ıTF0±êÖ¾
    TR0 = 1;		//¶¨Ê±Æ÷0¿ªÊ¼¼ÆÊ±
    ET0 = 1;    //¶¨Ê±Æ÷ÖĞ¶Ï0´ò¿ª
    EA = 1;     //×ÜÖĞ¶Ï´ò¿ª
}

/* ¶¨Ê±Æ÷0ÖĞ¶Ï·şÎñº¯Êı */
void Timer0Server() interrupt 1
{  
    Key_Slow_Down ++;
    Seg_Slow_Down ++;

    if(++Seg_Pos == 8) Seg_Pos = 0;//ÊıÂë¹ÜÏÔÊ¾×¨ÓÃ
     // ÊıÂë¹ÜÏÔÊ¾´¦Àí
    if (Seg_Buf[Seg_Pos] > 20)
        Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos] - ',', 1); // ´øĞ¡Êıµã
    else
        Seg_Disp(Seg_Pos, Seg_Buf[Seg_Pos], 0); // ÎŞĞ¡Êıµã
    
    Led_Disp(ucLed); 
    
    if(Uart_Rx_Flag == 1)
        Uart_Recv_Tick ++;
}

/* ´®¿Ú1ÖĞ¶Ï·şÎñº¯Êı */
void Uart1Server() interrupt 4
{
    if(RI == 1) //´®¿Ú½ÓÊÕÊı¾İ
    {
        Uart_Rx_Flag = 1;
        Uart_Recv_Tick = 0;
        Uart_Recv[Uart_Recv_Index] = SBUF;
        Uart_Recv_Index++;
        RI = 0;
        if(Uart_Recv_Index>10)
        {
            Uart_Recv_Index = 0;
            memset(Uart_Recv,0,10);
        }
    }
}

/* Main */
//void main()
//{
////    System_Init();
////    Uart_Init();
////    Timer0Init();
//		P2 = 0x0F;
//    while (1)
//    {
////        Key_Proc();
////        Seg_Proc();
////        Led_Proc();
////        Uart_Proc();
//    }
//}
//#include <stc15.h>
//#include <intrins.h>
///*
//num´Ó4µ½7,·Ö±ğ¶ÔÓ¦
//4£ºLEDµÆ
//5£º·äÃùÆ÷¡¢¼ÌµçÆ÷¡¢µç»ú
//6£ºÊıÂë¹Ü¶ÎÑ¡
//7£ºÊıÂë¹ÜÎ»Ñ¡
//*/
//void selectHC573(unsigned char num)  
//{
//	switch(num)
//	{
//		case 4:
//			P2=(P2 & 0x1f) | 0x80;
//			break;
//		case 5:
//			P2=(P2 & 0x1f) | 0xa0;
//			break;
//		case 6:
//			P2=(P2 & 0x1f) | 0xc0;
//			break;
//		case 7:
//			P2=(P2 & 0x1f) | 0xe0;
//			break;
//		case 0:
//			P2=(P2 & 0x1f) | 0x00;
//			break;
//	}
//}
//void system_Init()  // ÒòÎªµ¥Æ¬»úÉÏµçÊ±IO¿Ú×´Ì¬²»ÎÈ¶¨£¬¿ÉÄÜ»áµ¼ÖÂ·äÃùÆ÷Ãù½Ğ£¨ºÜ³³£©
//{
//	selectHC573(5);
//	P0=0x00;
//}
//void L1()
//{
//    selectHC573(4);
//    P0=0xfe;
//}
//void main(){
//	system_Init();
//    L1();
//	while(1)
//	{
//	}
//}
unsigned char seg_dula[] = {0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,0x83,0xC6,0xA1,0x86,0x8E};
unsigned char seg_wela[] = {0x01,0x02,0x04,0x08,0x10,0x20,0x40,0x80};

void Seg_Disp(unsigned char wela,dula,point)
{
	unsigned char temp;
	
	P0 = 0xff;// ·À¸ÉÈÅ
	
	// µÚÒ»´Î²Ù×÷P2Ëø´æÆ÷ - ´ò¿ª¶ÎÑ¡Ëø´æÆ÷
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	temp = temp | 0xe0;  // Óë0xe0½øĞĞ»ò²Ù×÷
	P2 = temp;           // Ğ´ÈëP2
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	P2 = temp;           // Ğ´ÈëP2£¬¹Ø±ÕËø´æÆ÷

	
	
	P0 = seg_wela[wela];
	
	// µÚ¶ş´Î²Ù×÷P2Ëø´æÆ÷ - ´ò¿ªÎ»Ñ¡Ëø´æÆ÷
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	temp = temp | 0xc0;  // Óë0xc0½øĞĞ»ò²Ù×÷
	P2 = temp;           // Ğ´ÈëP2
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	P2 = temp;           // Ğ´ÈëP2£¬¹Ø±ÕËø´æÆ÷
	
	P0 = seg_dula[dula];
	if(point) P0 &= 0x7f;
	
	// µÚÈı´Î²Ù×÷P2Ëø´æÆ÷ - ÔÙ´Î´ò¿ª¶ÎÑ¡Ëø´æÆ÷
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	temp = temp | 0xe0;  // Óë0xe0½øĞĞ»ò²Ù×÷
	P2 = temp;           // Ğ´ÈëP2
	temp = P2 & 0x1f;    // ±£ÁôP2µÄµÍ5Î»
	P2 = temp;           // Ğ´ÈëP2£¬¹Ø±ÕËø´æÆ÷
}
/* ĞÅÏ¢´¦Àíº¯Êı */
void Seg_Proc()
{
    if(Seg_Slow_Down<500) return;
    Seg_Slow_Down = 0;//ÊıÂë¹Ü¼õËÙ³ÌĞò

}
void delay_s(unsigned char t)
{
	while(t--);
}
void hc573(unsigned char Location)
{
		switch (Location)
		{
		case 0: P2 = (P2 & 0x1f) | 0x00;break; //¹Ø±Õ
		case 6: P2 = (P2 & 0x1f) | 0xc0;break; //Î»Ñ¡
		case 7: P2 = (P2 & 0x1f) | 0xe0;break; //¶ÎÑ¡
		}
}
void Nixie(unsigned char place,DuanMa,point)
{
	hc573(0);
	P0 = 0x01 << (place -1);
	hc573(6);
	hc573(0);
	
	P0 = seg_dula[DuanMa];
	if(point) P0 = P0 &0x7f;
	hc573(7);
	delay_s(200);	
	P0 = 0xff;
	hc573(0);
}
sbit K1 = P4^4;
sbit K2 = P4^2;
sbit K3 = P3^3;
sbit K4 = P3^2;
unsigned char model=0,flag_S4=0,cs=5;
void display()
{
	Nixie(2,flag_S4,0);Nixie(3,model,0);	Nixie(4,cs,0);
	if(flag_S4==0)
	{	
		temp= Read_Temp();
		Nixie(1,12,0);
		Nixie(5,temp%10000/1000,0);
		Nixie(6,(temp%1000)/100,1);
		Nixie(7,(temp%100/10),0);
		Nixie(8,temp%10,0);
	}
}
	
unsigned char Key_Scan()
{
	K1=0;K2=K3=K4=1;
	if(K3==0||K4==0)
	{
		delay_s(100);
		if(K3==0)//S4°´ÏÂ
		{
			flag_S4=(flag_S4+1)%3; 
			while(K3 == 0) 
			{
				
				display();
				
		//		Nixie(4,flag_S4,0);lik9op0-=[;',/.
			}
			return;
		}
		if(K4==0)//S5°´ÏÂ
		{
			model = (model+1)%2;; 
			while(K4 == 0) 
			{
				display();
//				Nixie(5,model,0);
			}
			return;
		}
	}
	K2=0;K1=K3=K4=1;
	if(K3==0||K4==0)
	{
		delay_s(100);
		if(K3==0&&flag_S4==1)//S8°´ÏÂ
		{
			cs--;
			while(K3 == 0) 
			{
//			Nixie(8,cs,0);
				display();
			}
			return;
		}
		if(K4==0&&flag_S4==1)//S9°´ÏÂ
		{
			cs++;
			while(K4 == 0) 
			{
//				Nixie(8,cs,0);
				display();
			}
			return;
		}
	}
}


void main(void)
{
	unsigned int temp;
	System_Init();	
	 
	temp=Read_Temp();
	Delay_OneWire(150000);
	Delay_OneWire(600000);
	while(1){
	 temp= Read_Temp();
//	Nixie(4,flag_S4,0);Nixie(5,model,0);	Nixie(8,cs,0);	Nixie(8,cs,0);
		display();
		Key_Scan();
	}
}