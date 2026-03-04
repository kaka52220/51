#ifndef __DS18B20_H__
#define __DS18B20_H__

void Delay_OneWire(unsigned int t);
unsigned char One_WireInit(void);
void One_WireWriteByte(unsigned char Byte);
unsigned char One_WireReadByte(void);
unsigned int Read_Temp();
#endif