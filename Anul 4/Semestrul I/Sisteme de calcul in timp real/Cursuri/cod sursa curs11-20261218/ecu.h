/*
 * ecu.h
 *
 * Created: 12/9/2026 11:03:39 AM
 *  Author: Laurentiu Ionescu
 */ 


#ifndef ECU_H_
#define ECU_H_

#include <ma_io.h>
#include <ma_tmr.h>
#include <ma_tgt.h>

#include <xc.h>

void initECU();
U8 readContact();
U8 readAvarii();
void writeAvarii(U8 status);
void writeMartor(U8 status);



#endif /* ECU_H_ */