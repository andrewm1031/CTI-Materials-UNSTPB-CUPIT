/*
 * main.c
 *
 * Created: 11/25/2026 10:44:09 AM
 *  Author: Laurentiu Ionescu
 */ 

#include "ecu.h"
#include "rtos.h"

void task1()
{
	U8 oldState = 0;
	U8 contor = 0;
	for(;;)
	{
		if((readInput1()==1) && (oldState == 0)){
			oldState = 1;
			contor++;
			display1(contor);
		}
		else{
			oldState = readInput1();
		}
	}
}

void task2()
{
	U8 oldState = 0;
	U8 contor = 0;
	for(;;){
		if((readInput2() == 1) && (oldState == 0)){
			oldState = 1;
			contor++;
			display2(contor);
		}
		else{
			oldState = readInput2();
		}
	}
}

int main(void)
{
	initECU();
	addTask(task1,5);
	addTask(task2,5);
	initRTOS();
	SP = VTasks[0].V + DIM_STACK-1;
	task1();

}