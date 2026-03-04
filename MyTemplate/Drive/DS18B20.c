#include <STC15F2K60S2.H>
sbit DQ = P1^4;
void Delay_OneWire(unsigned int t) {
  unsigned char i;
  while (t--) {
    //for (i = 0; i < 12; i++);
  }
}
unsigned char One_WireInit(void)
{
	unsigned char AckBit;
	DQ = 1;
	DQ = 0;
	Delay_OneWire(500);
	DQ = 1;
	Delay_OneWire(70);
	AckBit = DQ;
	Delay_OneWire(500);
	return AckBit;
}
void One_WireWriteByte(unsigned char Byte)
{
	unsigned char i;

	for(i = 0 ; i < 8; i++)
	{	
		DQ = 0;
		Delay_OneWire(10);
		DQ = Byte & (0x01 << i);
		Delay_OneWire(50);	
		DQ = 1;
		Delay_OneWire(2);
	}

}
unsigned char One_WireReadByte(void)
{
	unsigned char i;
	unsigned char Byte = 0x00;
	for(i = 0 ;i < 8; i++)
	{	
		DQ = 0;
		Delay_OneWire(2);
		DQ = 1;
		Delay_OneWire(3);
		if(DQ){Byte |=  (0x01 << i);}
		Delay_OneWire(60);
	}
	return Byte;
}
unsigned int Read_Temp()
{
	unsigned int temp;
	unsigned char LSB,MSB;
	One_WireInit();
	One_WireWriteByte(0xcc);
	One_WireWriteByte(0x44);
	One_WireInit();
	One_WireWriteByte(0xcc);
	One_WireWriteByte(0xbe);
	LSB = One_WireReadByte();
	MSB = One_WireReadByte();
	One_WireInit();
	temp=MSB;
	temp = (temp<<8)|LSB;
	temp = temp*0.0625*100;
	return temp;
}