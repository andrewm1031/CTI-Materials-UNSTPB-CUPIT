/*
 * ecu.c
 *
 * Created: 11/25/2026 10:51:17 AM
 *  Author: Laurentiu Ionescu
 */ 
#include "ecu.h"

void initECU()
{
	MA_Init_IO();
	MA_Init_TMR();
	
	TCNT0 = 256 - 125;
	MA_Start_TMR(0,0);
	
	sei();
}

U8 readInput1()
{
	return MA_ReadPort_IO(MA_PORTA) & 0x01;
}

U8 readInput2()
{
	if(MA_ReadPort_IO(MA_PORTA) & 0x02) //0000 0010
		return 1;
	return 0;
}

void display1(U8 value)
{
	MA_WritePort_IO(MA_PORTB, value, 0xFF);
}

void display2(U8 value)
{
	MA_WritePort_IO(MA_PORTD, value, 0xFF);
}