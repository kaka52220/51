#ifndef __DS18B20__H
#define __DS18B20__H
unsigned char One_WireInit(void);
void Delay_OneWire(unsigned int t) ;
void One_WireWriteByte(unsigned char Byte);

unsigned char One_WireReadByte(void);

unsigned int Read_Temp();
#endif