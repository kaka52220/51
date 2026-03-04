#include <STC15F2K60S2.H>
#include "Def.h"
#include "hc573.h"
//-------流水灯(内置函数库实现----------//
// _crol_ 左移 
// _cror_ 右移
//函数后接延时函数实现流水灯
#include <intrins.h>
void RunningLed(void)
{
		static uchar temp = 0xfe;
		temp = _crol_(temp,1);
		hc573(4);
		P0 = temp;
		hc573(0);	
}
