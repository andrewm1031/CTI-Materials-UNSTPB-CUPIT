/*
 * main.c
 *
 * Created: 11/11/2026 8:36:27 AM
 *  Author: Laurentiu Ionescu
 */ 
#include "ecu.h"


//functie temporizare 750ms
void delayms(U16 ms)//U16 === unsinged int 
{
	for(U16 i = 0; i<ms; i++){
		for(U16 j=0;j<16000; j++);//delay de 1 ms
	}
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
				delayms(750);
				state = LEFTOFF;
			break;
			case LEFTOFF:
				writeCom(COM_LEFT,0);
				if(readInput(AVARII)){
					state = STATEAVARII;
				}
				else{
					delayms(750);
					state = LEFT;				
				}
			break;
			case RIGHT:
				writeCom(COM_RIGHT,1);
				if(readInput(AVARII))
					state = STATEAVARII;
				if(!readInput(SEM_RIGHT))
					state = NEUTRU;
				delayms(750);
				state = RIGHTOFF;
			break;
			case RIGHTOFF:
				writeCom(COM_RIGHT,0);
				if(readInput(AVARII)){
					state = AVARII;
				}
				else{
					delayms(750);
					state = RIGHT;				
				}
			break;
			case STATEAVARII:
				writeCom(COM_LEFT,1);
				writeCom(COM_RIGHT,1);
				if(!readInput(AVARII))
				 state = NEUTRU;
				delayms(750);
				state = AVARIIOFF;
			break;
			case AVARIIOFF:
				writeCom(COM_LEFT,0);
				writeCom(COM_RIGHT,0);
				delayms(750);
				state = AVARII;
			break;
		} 
    }
}