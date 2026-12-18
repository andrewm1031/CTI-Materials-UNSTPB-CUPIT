/*
 * main.c
 *
 * Created: 10/28/2026 11:35:26 AM
 *  Author: Laurentiu Ionescu
 */ 

#include <xc.h>
#include "ma_io.h"
#include "ma_tmr.h"
#include <avr/interrupt.h>

extern volatile int flag;
int main(void)
{
	MA_Init_IO(); //initializare GPIO
	MA_Init_TMR(); //initializare timer
	
	TCNT1 = 65536 - 6250; //configurare TCNT1 - divizor main
	MA_Start_TMR(1,0); //pornire timer
	
	sei(); //activare intreruperi global
	
    while(1)
    {
        MA_WritePort_IO(MA_PORTA,0x04,0x04);
		while(!flag);
		flag = 0;
		MA_WritePort_IO(MA_PORTA,0x00,0x04);
		while(!flag);
		flag = 0;		
    }
}