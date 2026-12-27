/********************************************************************
 *
 *				BLDC350w.c
 *
 ********************************************************************/
#include "BLDC350w.h"

int8_t BLDC350wPWMStopCommutateSensored(void) {
    OVDCON = 0x0000;
    return 1;
}

int8_t BLDC350wPWMCommutateSensored(int8_t direction) {
    uint8_t halls = 0;
    if (PORTBbits.RB5) {
        halls |= 0x04;
    } else {
        halls &= 0x03;
    }
    if (PORTDbits.RD0) {
        halls |= 0x02;
    } else {
        halls &= 0x05;
    }
    if (PORTDbits.RD1) {
        halls |= 0x01;
    } else {
        halls &= 0x06;
    }
    if (direction == ROTATE_DIRECT_CW) {//Clock Wise
        switch (halls) {
            case 7:
                OVDCON = 0x0000;
                break;
            case 5:
                OVDCON = 0x0204;
                break;
            case 4:
                OVDCON = 0x2004;
                break;
            case 6:
                OVDCON = 0x2001;
                break;
            case 2:
                OVDCON = 0x0801;
                break;
            case 3:
                OVDCON = 0x0810;
                break;
            case 1:
                OVDCON = 0x0210;
                break;
        }
    } else if (direction == ROTATE_DIRECT_CCW) { //Counter Clock Wise
        switch (halls) {
            case 7:
                OVDCON = 0x0000;
                break;
            case 5:
                OVDCON = 0x0801;
                break;
            case 4:
                OVDCON = 0x0810;
                break;
            case 6:
                OVDCON = 0x210;
                break;
            case 2:
                OVDCON = 0x0204;
                break;
            case 3:
                OVDCON = 0x2004;
                break;
            case 1:
                OVDCON = 0x2001;
                break;
        }
    }
//    if (direction == ROTATE_DIRECT_CW) {//Clock Wise
//        //ccw_flag != cw_flag;
//        if (PORTBbits.RB5 == 1 && PORTDbits.RD0 == 1 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0000;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0204;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x2004;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x2001;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x0801;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0810;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0210;
//        }
//    } else if (direction == ROTATE_DIRECT_CCW) { //Counter Clock Wise
//        //cw_flag != ccw_flag;
//        if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0000;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x0801;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x0810;
//        } else if (PORTDbits.RD3 == 1 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x0210;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 0) {
//            OVDCON = 0x0204;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 1 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x2004;
//        } else if (PORTDbits.RD3 == 0 && PORTDbits.RD2 == 0 && PORTDbits.RD1 == 1) {
//            OVDCON = 0x2001;
//        }
//    }
    return 1; // success
}
