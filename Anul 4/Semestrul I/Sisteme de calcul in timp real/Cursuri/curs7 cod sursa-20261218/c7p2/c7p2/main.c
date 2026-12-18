/*
 * main.c
 *
 * Created: 11/11/2026 8:36:27 AM
 *  Author: Laurentiu Ionescu
 */ 
#include "ecu.h"


//functie temporizare 750ms
U8 flagDelayMs = 0;
U8 delayMs(U16 ms)
{
	if(!flagDelayMs){
		contorMs = ms;
		flagDelayMs = 1;
		return 0;
	}
	if(!contorMs)
	{
		flagDelayMs = 0;
		return 1;
	}
	return 0;
	
	
}

#define NEUTRU 1
#define LEFT 2
#define LEFTOFF 3
#define RIGHT 4
#define RIGHTOFF 5
#define STATEAVARII 6
#define AVARIIOFF 7

int main(void)
{
	U8 state = NEUTRU;
	initECU();
	
    while(1)
    {
        switch(state){
			case NEUTRU:
				writeCom(COM_LEFT,0);
				writeCom(COM_RIGHT,0);
				if(readInput(SEM_LEFT))
				 state = LEFT;
				if(readInput(SEM_RIGHT))
				 state = RIGHT;
				if(readInput(AVARII))
				 state = STATEAVARII;
			break;
			case LEFT:
				writeCom(COM_LEFT,1);
				if(readInput(AVARII))
				 state = STATEAVARII;
				if(!readInput(SEM_LEFT))
				 state = NEUTRU;

				if(delayMs(750))
				 state = LEFTOFF;
			break;
			case LEFTOFF:
				writeCom(COM_LEFT,0);
				if(readInput(AVARII)){
					state = STATEAVARII;
				}
				else{
					if(delayMs(750))
						state = LEFT;				
				}
			break;
			case RIGHT:
				writeCom(COM_RIGHT,1);
				if(readInput(AVARII))
					state = STATEAVARII;
				if(!readInput(SEM_RIGHT))
					state = NEUTRU;
				if(delayMs(750))
					state = RIGHTOFF;
			break;
			case RIGHTOFF:
				writeCom(COM_RIGHT,0);
				if(readInput(AVARII)){
					state = AVARII;
				}
				else{
					if(delayMs(750))
						state = RIGHT;				
				}
			break;
			case STATEAVARII:
				writeCom(COM_LEFT,1);
				writeCom(COM_RIGHT,1);
				if(!readInput(AVARII))
				 state = NEUTRU;
				if(delayMs(750))
					state = AVARIIOFF;
			break;
			case AVARIIOFF:
				writeCom(COM_LEFT,0);
				writeCom(COM_RIGHT,0);
				if(delayMs(750))
					state = STATEAVARII;
			break;
		} 
    }
}