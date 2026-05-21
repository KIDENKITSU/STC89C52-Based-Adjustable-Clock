#include <REGX52.H>
#include "Delay.h"
#include "DS1302.h"
#include "LCD1602.h"
#include "Timer0.h"

#define DS1302_SECOND		0x80
#define DS1302_MINUTE		0x82
#define DS1302_HOUR			0x84
#define DS1302_DATE			0x86//1-31
#define DS1302_MONTH		0x88
#define DS1302_DAY			0x8A
#define DS1302_YEAR			0x8C

unsigned char DecToBCD(unsigned char Dec)
{
	return (Dec / 10) * 16 + (Dec % 10);
}

unsigned char GetMonthDay(unsigned char Month, unsigned char Year)
{
	switch(Month)
	{
		case 1:  return 31;
		case 2:
			if((Year % 4) == 0)
				return 29;
			else
				return 28;
		case 3:  return 31;
		case 4:  return 30;
		case 5:  return 31;
		case 6:  return 30;
		case 7:  return 31;
		case 8:  return 31;
		case 9:  return 30;
		case 10: return 31;
		case 11: return 30;
		case 12: return 31;
		default: return 31;
	}
}


//unsigned char Time[7];//year\mon\date\day\hour\min\sec
unsigned int Mode=0;
unsigned int TimeSelect=0;
unsigned int TimeFlash=0;

void Time_Show()
{
	DS1302_ReadTime();
	LCD_ShowNum(2,1,Time[4],2);
	LCD_ShowNum(2,4,Time[5],2);
	LCD_ShowNum(2,7,Time[6],2);
	LCD_ShowNum(1,3,Time[0],2);
	LCD_ShowNum(1,6,Time[1],2);
	LCD_ShowNum(1,9,Time[2],2);
	LCD_ShowNum(1,12,Time[3],1);
}

void Time_Set()
{
	if(TimeSelect==0&&TimeFlash==1)
		LCD_ShowString(1,3,"  ");
	else if(TimeSelect==0&&TimeFlash==0)
		LCD_ShowNum(1,3,Time[0],2);
	
	if(TimeSelect==1&&TimeFlash==1)
		LCD_ShowString(1,6,"  ");
	else if(TimeSelect==1&&TimeFlash==0)
		LCD_ShowNum(1,6,Time[1],2);
	
	if(TimeSelect==2&&TimeFlash==1)
		LCD_ShowString(1,9,"  ");
	else if(TimeSelect==2&&TimeFlash==0)
		LCD_ShowNum(1,9,Time[2],2);
	
	if(TimeSelect==3&&TimeFlash==1)
		LCD_ShowString(1,12," ");
	else if(TimeSelect==3&&TimeFlash==0)
		LCD_ShowNum(1,12,Time[3],1);
	
	if(TimeSelect==4&&TimeFlash==1)
		LCD_ShowString(2,1,"  ");
	else if(TimeSelect==4&&TimeFlash==0)
		LCD_ShowNum(2,1,Time[4],2);
	
	if(TimeSelect==5&&TimeFlash==1)
		LCD_ShowString(2,4,"  ");
	else if(TimeSelect==5&&TimeFlash==0)
		LCD_ShowNum(2,4,Time[5],2);
	
	if(TimeSelect==6&&TimeFlash==1)
		LCD_ShowString(2,7,"  ");
	else if(TimeSelect==6&&TimeFlash==0)
		LCD_ShowNum(2,7,Time[6],2);
	
	switch(TimeSelect)
		{
			case 0:
				if(P3_2==0)
				{
					Delay(20);
					while(P3_2==0);
					Delay(20);
					Time[0]++;
					if(Time[0] > 99)
						Time[0] = 0;
					DS1302_WriteE();
					DS1302_Write(DS1302_YEAR,DecToBCD(Time[0]));
					DS1302_WriteDE();
				}
				if(P3_3==0)
				{
					Delay(20);
					while(P3_3==0);
					Delay(20);
					if(Time[0] == 0)
						Time[0] = 99;
					else
						Time[0]--;
					DS1302_WriteE();
					DS1302_Write(DS1302_YEAR,DecToBCD(Time[0]));
					DS1302_WriteDE();
				}
				break;
				
			case 1:
	if(P3_2==0)
	{
		Delay(20);
		while(P3_2==0);
		Delay(20);
		Time[1]++;
		if(Time[1] > 12)
			Time[1] = 1;
		
		if(Time[2] > GetMonthDay(Time[1], Time[0]))
			Time[2] = GetMonthDay(Time[1], Time[0]);
		
		DS1302_WriteE();
		DS1302_Write(DS1302_MONTH,DecToBCD(Time[1]));
		DS1302_WriteDE();
	}
	if(P3_3==0)
	{
		Delay(20);
		while(P3_3==0);
		Delay(20);
		if(Time[1] == 1)
			Time[1] = 12;
		else
			Time[1]--;
		
		if(Time[2] > GetMonthDay(Time[1], Time[0]))
			Time[2] = GetMonthDay(Time[1], Time[0]);
		
		DS1302_WriteE();
		DS1302_Write(DS1302_MONTH,DecToBCD(Time[1]));
		DS1302_WriteDE();
	}
	break;

case 2:
	if(P3_2==0)
	{
		Delay(20);
		while(P3_2==0);
		Delay(20);
		Time[2]++;
		if(Time[2] > GetMonthDay(Time[1], Time[0]))
			Time[2] = 1;
		DS1302_WriteE();
		DS1302_Write(DS1302_DATE,DecToBCD(Time[2]));
		DS1302_WriteDE();
	}
	if(P3_3==0)
	{
		Delay(20);
		while(P3_3==0);
		Delay(20);
		if(Time[2] == 1)
			Time[2] = GetMonthDay(Time[1], Time[0]);
		else
			Time[2]--;
		DS1302_WriteE();
		DS1302_Write(DS1302_DATE,DecToBCD(Time[2]));
		DS1302_WriteDE();
	}
	break;

			case 3:
				if(P3_2==0)
				{
					Delay(20);
					while(P3_2==0);
					Delay(20);
					Time[3]++;
					if(Time[3] > 7)
						Time[3] = 1;
					DS1302_WriteE();
					DS1302_Write(DS1302_DAY,DecToBCD(Time[3]));
					DS1302_WriteDE();
				}
				if(P3_3==0)
				{
					Delay(20);
					while(P3_3==0);
					Delay(20);
					if(Time[3] == 1)
						Time[3] = 7;
					else
						Time[3]--;
					DS1302_WriteE();
					DS1302_Write(DS1302_DAY,DecToBCD(Time[3]));
					DS1302_WriteDE();
				}
				break;
			
			case 4:
				if(P3_2==0)
				{
					Delay(20);
					while(P3_2==0);
					Delay(20);
					Time[4]++;
					if(Time[4] > 23)
						Time[4] = 0;
					DS1302_WriteE();
					DS1302_Write(DS1302_HOUR,DecToBCD(Time[4]));
					DS1302_WriteDE();
				}
				if(P3_3==0)
				{
					Delay(20);
					while(P3_3==0);
					Delay(20);
					if(Time[4] == 0)
						Time[4] = 23;
					else
						Time[4]--;
					DS1302_WriteE();
					DS1302_Write(DS1302_HOUR,DecToBCD(Time[4]));
					DS1302_WriteDE();
				}
				break;
			
			case 5:
				if(P3_2==0)
				{
					Delay(20);
					while(P3_2==0);
					Delay(20);
					Time[5]++;
					if(Time[5] > 59)
						Time[5] = 0;
					DS1302_WriteE();
					DS1302_Write(DS1302_MINUTE,DecToBCD(Time[5]));
					DS1302_WriteDE();
				}
				if(P3_3==0)
				{
					Delay(20);
					while(P3_3==0);
					Delay(20);
					if(Time[5] == 0)
						Time[5] = 59;
					else
						Time[5]--;
					DS1302_WriteE();
					DS1302_Write(DS1302_MINUTE,DecToBCD(Time[5]));
					DS1302_WriteDE();
				}
				break;
			
			case 6:
				if(P3_2==0)
				{
					Delay(20);
					while(P3_2==0);
					Delay(20);
					Time[6]++;
					if(Time[6] > 59)
						Time[6] = 0;
					DS1302_WriteE();
					DS1302_Write(DS1302_SECOND,DecToBCD(Time[6]));
					DS1302_WriteDE();
				}
				if(P3_3==0)
				{
					Delay(20);
					while(P3_3==0);
					Delay(20);
					if(Time[6] == 0)
						Time[6] = 59;
					else
						Time[6]--;
					DS1302_WriteE();
					DS1302_Write(DS1302_SECOND,DecToBCD(Time[6]));
					DS1302_WriteDE();
				}
				break;
		}

}

void main()
{
	
	LCD_Init();
	DS1302_Init();
	DS1302_SetTime();
	Timer0();
	
	LCD_ShowChar(2,3,':');
	LCD_ShowChar(2,6,':');
	LCD_ShowChar(1,5,'-');
	LCD_ShowChar(1,8,'-');
	LCD_ShowChar(1,11,'-');
	LCD_ShowNum(1,1,20,2);
	
	Time_Show();

	while(1)
	{
		
		if(P3_1==0)
		{
			Delay(20);
			while(P3_1==0);
			Delay(20);
			Mode=!Mode;
		}
		switch(Mode)
		{
			case 0:Time_Show();break;
			case 1:Time_Set();break;
		}
		
		if(P3_0==0)
		{
			Delay(20);
			while(P3_0==0);
			Delay(20);
			TimeSelect++;
			if(TimeSelect==7)
				TimeSelect=0;
			Time_Show();
			Time_Set();
		}
	}
}

void Timer0_Run()		interrupt 1
{
	static unsigned int Tcount=0;
	Tcount++;
	TL0 = 0x66;
	TH0 = 0xFC;
	if(Tcount==500)
	{
		Tcount = 0;
		TimeFlash=!TimeFlash;
	}
}