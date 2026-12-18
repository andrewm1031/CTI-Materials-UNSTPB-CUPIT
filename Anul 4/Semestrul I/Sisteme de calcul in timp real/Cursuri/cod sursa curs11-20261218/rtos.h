/*
 * rtos.h
 *
 * Created: 11/25/2026 11:13:08 AM
 *  Author: Laurentiu Ionescu
 */ 


#ifndef RTOS_H_
#define RTOS_H_


#include "ma_tgt.h"
#define DIM_STACK 100
typedef struct Task{
	U8 V[DIM_STACK];
	U16 runningTime;
	U16 spSave;
}task;

#define MAX_TASKS 2
extern task VTasks[MAX_TASKS];

extern volatile U8 taskCrt; 
extern U8 taskMax;

void initRTOS(); //initializare RTOS - running time primul task
void addTask(void *f, U16 runningTime); //adaugare taskuri
extern volatile U16 currentRunningTime;

#endif /* RTOS_H_ */