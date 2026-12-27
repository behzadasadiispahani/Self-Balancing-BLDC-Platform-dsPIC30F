/************************************************************
 *
 *				BLDC350w.h
 *
 *************************************************************/

#ifndef _BLDC350w_H
#define _BLDC350w_H

#include "def.h"

#define ROTATE_DIRECT_CW        -1
#define ROTATE_DIRECT_CCW       1


#define HALL_EFFECT_A   PORTDbits.RD1           //AS Hall Effect Sensor  A
#define HALL_EFFECT_B   PORTDbits.RD2           //AS Hall Effect Sensor  B
#define HALL_EFFECT_C   PORTDbits.RD3           //AS Hall Effect Sensor  C

#define HALL_EFFECT_A_TRIS   TRISDbits.TRISD1           //AS Hall Effect Sensor  A TRIS
#define HALL_EFFECT_B_TRIS   TRISDbits.TRISD2           //AS Hall Effect Sensor  B TRIS
#define HALL_EFFECT_C_TRIS   TRISDbits.TRISD3           //AS Hall Effect Sensor  C TRIS

#define MOTOR_LEFT           0
#define MOTOR_RIGHT          1


/****************************
        fuctions decleration
 *****************************/
int8_t BLDC350wPWMStopCommutateSensored(void) ;

int8_t BLDC350wPWMCommutateSensored(int8_t direction); 






#endif //end of ifdef _BLDC350w_H