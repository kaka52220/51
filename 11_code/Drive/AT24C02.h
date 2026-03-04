#ifndef __AT24C02_H__
#define __AT24C02_H__
#define PCF8591
void EEPROM_W(unsigned char Place, unsigned char Word);
unsigned char EEPROM_R(unsigned char Place);
unsigned char PCF_AD(unsigned char AINChannel);
#endif