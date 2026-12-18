/*
 * ecu.h
 *
 * Created: 11/25/2026 10:51:32 AM
 *  Author: Laurentiu Ionescu
 */ 


#ifndef ECU_H_
#define ECU_H_


#include <xc.h>
#include "ma_io.h"
#include "ma_tmr.h"

U8 readInput1(); //citire intrare 1 PA0
U8 readInput2(); //citire intrare 2 PA1

void initECU(); //initializare resurse hardware

void display1(U8 value); //afisare pe portul PB
void display2(U8 value); //afisare pe portul PD


#endif /* ECU_H_ */