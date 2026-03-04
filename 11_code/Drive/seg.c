#include <STC15F2K60S2.H>
//Addr (4 ~ 7) corresponding (LED, BUZZ/RElay, 位选, 段选 )
P0_Out(unsigned char Data,unsigned char Addr)
{
	P0 = Data;					
	P2 |= Addr << 5;  //置位
	P2 &= 0x1f; 			//复位
}

//显示代码转换 Seg_Char—显示字符，Seg_Code—显示代码
void Seg_Tran(unsigned char *seg_char,unsigned char *Seg_Code)
{
	unsigned char temp,i=0,j=0;
	for(i; i < 8 ;i++,j++)
	{
		switch(seg_char[j])
		{//低电平点亮[dp, g, f, e, d, c, b, a]
			case '0': temp = 0xc0; break;        	// 1 1 0 0 0 0 0 0
      case '1': temp = 0xf9; break;        	// 1 1 1 1 1 0 0 1
      case '2': temp = 0xa4; break;
      case '3': temp = 0xb0; break;
      case '4': temp = 0x99; break;
      case '5': temp = 0x92; break;
      case '6': temp = 0x82; break;
      case '7': temp = 0xf8; break;
      case '8': temp = 0x80; break;
      case '9': temp = 0x90; break;
      case 'A': temp = 0x88; break;
      case 'B': temp = 0x83; break;
      case 'C': temp = 0xc6; break;
      case 'D': temp = 0xA1; break;
      case 'E': temp = 0x86; break;
      case 'F': temp = 0x8E; break;
      case 'H': temp = 0x89; break;
      case 'L': temp = 0xC7; break;
      case 'N': temp = 0xC8; break;
      case 'P': temp = 0x8c; break;
      case 'U': temp = 0xC1; break;
      case '-': temp = 0xbf; break;
      case ' ': temp = 0xff; break;
      case '^': temp = 0xfe; break;         // 1 1 1 1 1 1 1 0
      case '_': temp = 0xf7; break;         // 1 1 1 1 0 1 1 1
	    default: temp = 0xff;
		}
		
		if(seg_char[j+1] == '.')//点亮小数点
		{
			temp &= 0x7f;
			j++;
		}
		
		Seg_Code[i] = temp;
	}
}

//数码管显示
void Seg_Disp(unsigned char Seg_Code , unsigned char Seg_Pos)
{
	P0_Out(0xff,7);//消影
	P0_Out(1 << Seg_Pos,6);				//位选 corresponding SCH_V40 U8
	P0_Out(Seg_Code,7);							//段选
}