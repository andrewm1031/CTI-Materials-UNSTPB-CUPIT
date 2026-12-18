/*
 * ecu.c
 *
 * Created: 11/11/2026 9:12:45 AM
 *  Author: Laurentiu Ionescu
 */ 

#include "ecu.h"

void initECU()
{
	MA_Init_IO(); //initializare GPIO
	MA_Init_TMR();
	TCNT0 = 256 - 125;
	MA_Start_TMR(0,0);//timer 0 fara restart TCNT0
	//activare mecanism global de intreruperi
	sei();
}

U8 readInput(U8 input)
{
	switch(input){
		case SEM_LEFT:
		if(MA_ReadPort_IO(MA_PORTA) & 0x01)//0000 0001
		 return 1;
		return 0;
		case SEM_RIGHT:
		if(MA_ReadPort_IO(MA_PORTA) & 0x02)//0000 0010
		 return 1;
		return 0;
		case AVARII:
		if(MA_ReadPort_IO(MA_PORTA) & 0x04)//0000 0100
	     return 1;
		return 0;
		default:
		 return 0;
	}
}

void writeCom(U8 com, U8 value)
{
	switch(com)
	{
		case COM_LEFT:
		if(value)
			MA_WritePort_IO(MA_PORTB,0xFF,0x01);//0000 0001
		else
			MA_WritePort_IO(MA_PORTB,0x00,0x01);
		break;
		case COM_RIGHT:
		if(value)
			MA_WritePort_IO(MA_PORTB,0xFF,0x02);//0000 0010
		else
			MA_WritePort_IO(MA_PORTB,0x00,0x02);
		break;
		default:
			MA_WritePort_IO(MA_PORTB,0x00,0x03);//0000 0011
		break;
	}
}
