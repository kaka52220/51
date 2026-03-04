#ifndef __PCF8591_H__
#define __PCF8591_H__

void I2CStart(void);
void I2CStop(void);
void I2CSendByte(unsigned char byt);
unsigned char I2CReceiveByte(void);
unsigned char I2CWaitAck(void);
void I2CSendAck(unsigned char ackbit);

//AOUT_Value 0-5V
void PCF8591_Write(unsigned char AOUT);
#endif
