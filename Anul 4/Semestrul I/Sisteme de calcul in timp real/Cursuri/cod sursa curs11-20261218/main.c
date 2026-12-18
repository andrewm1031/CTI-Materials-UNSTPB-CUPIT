/*
 * main.c
 *
 * Created: 12/9/2026 10:45:04 AM
 *  Author: Laurentiu Ionescu
 */ 

#include "ecu.h"
#include "rtos.h"

void task1()
{
	while(1){
		if(readContact())
			writeMartor(0);
		else
			writeMartor(1);
	}
}

void task2()
{
	U8 flagDelay = 0;
	//aici declaram variabile
	while(1){
		if(readAvarii())
		{
			writeAvarii(1);
			delayMs(&flagDelay,500);
			writeAvarii(0);
			delayMs(&flagDelay,500);
		}
		else{
			writeAvarii(0);
		}
	}
}
extern volatile U16 contorMs;
U8 delayMs(U8 *startDelay, U16 value)
{
	if(!startDelay)
	{
		*startDelay = 1;
		contorMs = value;
		return 0;
	}
	if(!contorMs){
		*startDelay = 0;
		return 1;
	}
	return 0;
}
int main(void)
{
	initECU();
	initRTOS();
	//initializare stiva pentru lucru cu rtos
	SP = VTasks[0].V + DIM_STACK-1;
    task1();
}