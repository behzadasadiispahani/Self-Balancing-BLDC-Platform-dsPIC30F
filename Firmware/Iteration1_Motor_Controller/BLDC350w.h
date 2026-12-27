/************************************************************
 *
 *				BLDC350w.h
 *
 *************************************************************/

#ifndef _BLDC350w_H
#define _BLDC350w_H

/****************************
                Defenition
 *****************************/


/****************************
                Include
 *****************************/
#include "def.h"


/****************************
                Public var
 *****************************/
extern volatile u16 samples[];
extern volatile u8 sensorlessSelected;
extern volatile u8 sensoredSelected;

extern volatile u8 requestFlag;
extern volatile u8 continueFlag;
extern volatile u16 request;

extern volatile u8 cw_flag;
extern volatile u8 ccw_flag;




/****************************
        fuctions decleration
 *****************************/
s8 BLDC350wPWMCommutateSensored(void);
s8 BLDC350wCommutateSensored(void);
s8 BLDC350wCommutateSensorless(void);
s8 BLDC350wSoftStop(); //use PWM to soft stop
s8 BLDC350wImmediateStop(); //use mosfet to on the path of a large resistor to empty flux
s8 BLDC350wOverCurrentDetection();








#endif //end of ifdef _BLDC350w_H