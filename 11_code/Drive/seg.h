#ifndef __SEG_H__
#define __SEG_H__
//Addr (4 ~ 7) corresponding (LED, BUZZ/RElay, 位选, 段选 )
P0_Out(unsigned char Data,unsigned char Addr);

//显示代码转换 Seg_Char—显示字符，Seg_Code—显示代码
void Seg_Tran(unsigned char *seg_char,unsigned char *Seg_Code);

//数码管显示
void Seg_Disp(unsigned char Seg_Code , unsigned char Seg_Pos);


#endif