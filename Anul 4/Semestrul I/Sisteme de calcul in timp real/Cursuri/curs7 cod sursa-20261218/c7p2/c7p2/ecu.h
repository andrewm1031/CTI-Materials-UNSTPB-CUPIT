/*
 * ecu.h
 *
 * Created: 11/11/2026 9:13:11 AM
 *  Author: Laurentiu Ionescu
 */ 

//directive de compilare pentru declarare doar o data
#ifndef ECU_H_
#define ECU_H_
//incluziuni - librarii de care avem nevoie in ecu.c sau in alta parte
#include "ma_tgt.h"
#include "ma_io.h"
#include "ma_tmr.h"
extern volatile U16 contorMs;
//definire etichete - labels
#define SEM_LEFT 1
#define SEM_RIGHT 2
#define AVARII 3
#define COM_LEFT 4
#define COM_RIGHT 5

//declaratii functii
void initECU();
U8 readInput(U8 input);
void writeCom(U8 com, U8 value);


#endif /* ECU_H_ */