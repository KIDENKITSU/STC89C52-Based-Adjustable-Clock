#ifndef DS1302_H
#define DS1302_H

void DS1302_Init();
void DS1302_WriteE();
void DS1302_WriteDE();
void DS1302_Write(unsigned char Command,unsigned char Data);
unsigned char DS1302_Read(unsigned char Command);
extern unsigned char Time[7];
void DS1302_ReadTime();
void DS1302_SetTime();

#endif