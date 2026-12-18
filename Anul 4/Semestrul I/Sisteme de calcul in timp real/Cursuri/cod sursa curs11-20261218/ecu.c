/*
 * ecu.c
 *
 * Created: 12/9/2026 11:03:54 AM
 *  Author: Laurentiu Ionescu
 */ 

#include "ecu.h"

void initECU()
{
	MA_Init_IO();
	MA_Init_TMR();
	MA_Start_TMR(0,0);
	
	sei();
}

U8 readContact()
{
	if(MA_ReadPort_IO(MA_PORTA) & 0x08) //0000 1000
		return 1;
	return 0;
}

U8 readAvarii()
{
	if(MA_ReadPort_IO(MA_PORTB) & 0x02) //0000 0010
		return 1;
	return 0;
}

void writeAvarii(U8 status)
{
	if(status)
		MA_WritePort_IO(MA_PORTB,0xFF,0xC0); //1100 0000
	else
		MA_WritePort_IO(MA_PORTB,0,0xC0);
}

void writeMartor(U8 status)
{
	if(status)
		MA_WritePort_IO(MA_PORTA,0xFF,0x20); //0010 0000
	else
		MA_WritePort_IO(MA_PORTA,0,0x20);	
}