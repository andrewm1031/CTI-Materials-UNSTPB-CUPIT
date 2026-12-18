/*
 * rtos.c
 *
 * Created: 11/25/2026 11:13:23 AM
 *  Author: Laurentiu Ionescu
 */ 
#include "rtos.h"

task VTasks[MAX_TASKS];

volatile U8 taskCrt = 0;
U8 taskMax = 0;
volatile U16 currentRunningTime = 0;


void addTask(void *f, U16 runningTime)
{
	if(taskMax >= MAX_TASKS)
		return;
	VTasks[taskMax].runningTime = runningTime;
	VTasks[taskMax].V[DIM_STACK-1] = (U8)((U16)f & 0x00FF); //ultimul octet din pointerul f (16 biti) se pune in stiva pe prima pozitie
	VTasks[taskMax].V[DIM_STACK-2] = (U8)(((U16)f>>8) & 0x00FF); //primul octet din pointerul f se pune in stiva pe a doua pozitie
	VTasks[taskMax].spSave = VTasks[taskMax].V + DIM_STACK - 1 - 2 - 15; //SP se va initializa cu cei doi octeti care deja sunt in stiva + alte locatii in care se afla contextul
	taskMax++;
}

void initRTOS()
{
	currentRunningTime = VTasks[0].runningTime;
}