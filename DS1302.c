#include <REGX52.H>
#include "DS1302.h"

sbit DS_SCLK=P3^6;
sbit DS_IO=P3^4;
sbit DS_CE=P3^5;

unsigned char Time[7];//year\mon\date\day\hour\min\sec

#define DS1302_SECOND		0x80
#define DS1302_MINUTE		0x82
#define DS1302_HOUR			0x84
#define DS1302_DATE			0x86//1-31
#define DS1302_MONTH		0x88
#define DS1302_DAY			0x8A
#define DS1302_YEAR			0x8C


void DS1302_Init()
{
	DS_SCLK=0;
	DS_CE=0;
	DS_IO=0;
}

void DS1302_WriteE()//关闭写保护
{
	DS1302_Write(0x8E, 0x00);
}

void DS1302_WriteDE()//打开写保护
{
	DS1302_Write(0x8E, 0x80);
}


void DS1302_Write(unsigned char Command,unsigned char Data)//1000 1110
{
	unsigned int i;
	DS_CE=1;
	
	for(i=0;i<8;i++)
	{
		DS_IO=Command&(0x01<<i);
		DS_SCLK=1;
		DS_SCLK=0;
	}
	
	for(i=0;i<8;i++)
	{
		DS_IO=Data&(0x01<<i);
		DS_SCLK=1;
		DS_SCLK=0;
	}
	
	DS_CE=0;
}


unsigned char DS1302_Read(unsigned char Command)
{
	unsigned int i;
	unsigned char Data=0x00;
	DS_CE=1;
	Command |= 0x01;
	
	for(i=0;i<8;i++)
	{
		DS_IO=Command&(0x01<<i);
		DS_SCLK=0;
		DS_SCLK=1;
	}
	

	for(i=0;i<8;i++)
	{
		DS_SCLK=1;
		DS_SCLK=0;
		if(DS_IO!=0){Data=Data|(0x01<<i);}
	}
	
	DS_CE=0;
	DS_IO=0;

	return Data;
}

void DS1302_SetTime()//2025-05-15-05	23:59:50
{
	DS1302_WriteE();
	DS1302_Write(DS1302_SECOND,0x50);//sec
	DS1302_Write(DS1302_MINUTE,0x59);//min
	DS1302_Write(DS1302_HOUR,0x23);//hour
	DS1302_Write(DS1302_YEAR,0x26);//year
	DS1302_Write(DS1302_MONTH,0x05);//mon
	DS1302_Write(DS1302_DATE,0x15);//date
	DS1302_Write(DS1302_DAY,0x05);//day
	DS1302_WriteDE();
}

void DS1302_ReadTime()
{
	 unsigned char temp;

    temp = DS1302_Read(DS1302_YEAR+1);
    Time[0] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_MONTH+1);
    Time[1] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_DATE+1);
    Time[2] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_DAY+1);
    Time[3] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_HOUR+1);
    temp &= 0x3F;
    Time[4] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_MINUTE+1);
    Time[5] = temp / 16 * 10 + temp % 16;

    temp = DS1302_Read(DS1302_SECOND+1);
    temp &= 0x7F;
    Time[6] = temp / 16 * 10 + temp % 16;
}

