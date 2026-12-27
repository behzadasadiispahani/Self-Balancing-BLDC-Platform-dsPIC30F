/********************************************************************
 *
 *				BLDC350w.c
 *
 ********************************************************************/
#include "BLDC350w.h"
/****************************
                Public var
 *****************************/

/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */

/*
u16 arrayValue[] = {
    0, 2, 4, 6, 8, 10, 12, 14,
    16, 18, 20, 22, 24, 26, 28, 30,
    32, 34, 36, 38, 40, 42, 44, 46,
    48, 50, 52, 54, 56, 58, 60, 62,
    0, 2, 4, 6, 8, 10, 12, 14,
    16, 18, 20, 22, 24, 26, 28, 30,
    32, 34, 36, 38, 40, 42, 44, 46,
    48, 50, 52, 54, 56, 58, 60, 62
};
 */
u16 arrayUnique[] = {
    0, 2, 4, 6, 8, 10, 12, 14,
    16, 18, 20, 22, 24, 26, 28, 30,
    32, 34, 36, 38, 40, 42, 44, 46,
    1, 1, 1, 54, 1, 58, 60, 62,
    0, 2, 4, 6, 8, 10, 12, 14,
    1, 1, 1, 22, 1, 26, 28, 30,
    1, 1, 1, 38, 1, 42, 44, 46,
    1, 1, 1, 54, 1, 58, 60, 62
};

u16 XOR = 0;
u16 sector = 0;
/*  bit operands are not performed with char type, but with int type operands  */
u16 bemfA = 0, bemfB = 0, bemfC = 0, logicalTest = 0, filterOutput = 0;
u16 AND_A[] = {0, 1, 0, 0, 1, 0};
u16 AND_B[] = {1, 0, 0, 1, 0, 0};
u16 AND_C[] = {0, 0, 1, 0, 0, 1};

#define debug

s8 BLDC350wCommutateSensored(void) {//without PWM OVD config
    if (cw_flag) {//Clock Wise
        ccw_flag != cw_flag;
        if (PORTBbits.RB3 == 1 && PORTBbits.RB4 == 0 && PORTBbits.RB5 == 1) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0006;
        } else if (PORTBbits.RB3 == 1 && PORTBbits.RB4 == 0 && PORTBbits.RB5 == 0) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0024;
        } else if (PORTBbits.RB3 == 1 && PORTBbits.RB4 == 1 && PORTBbits.RB5 == 0) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0021;
        } else if (PORTBbits.RB3 == 0 && PORTBbits.RB4 == 1 && PORTBbits.RB5 == 0) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0009;
        } else if (PORTBbits.RB3 == 0 && PORTBbits.RB4 == 1 && PORTBbits.RB5 == 1) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0018;
        } else if (PORTBbits.RB3 == 0 && PORTBbits.RB4 == 0 && PORTBbits.RB5 == 1) { //RB3 as C, RB4 as B , RB5 as A  hall effect sensor
            OVDCON = 0x0012;
        }
    } else if (ccw_flag) { //Counter Clock Wise
        cw_flag != ccw_flag;
        if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0009;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0018;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0012;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0006;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0024;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0021;
        }
    }
    return 0; //success
}

/**
 * 
 * @return
 */
s8 BLDC350wPWMCommutateSensored(void) {//with PWM OVD config
    if (cw_flag) {//Clock Wise
        ccw_flag != cw_flag;
        if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0204;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x2004;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x2001;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0801;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0810;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0210;
        }
    } else if (ccw_flag) { //Counter Clock Wise
        cw_flag != ccw_flag;
        if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0801;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0810;
        } else if (PORTBbits.RB6 == 1 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0210;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 0) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x0204;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 1 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x2004;
        } else if (PORTBbits.RB6 == 0 && PORTBbits.RB7 == 0 && PORTBbits.RB8 == 1) { //RB6 as C, RB7 as B , RB8 as A  hall effect sensor
            OVDCON = 0x2001;
        }
    }
    return 0; // success
}

s8 BLDC350wCommutateSensorless(void) {
    if (cw_flag) {//Clock Wise
        ccw_flag != cw_flag;
        if (sector == 0) {
            OVDCON = 0x0204;
        } else if (sector == 1) {
            OVDCON = 0x2004;
        } else if (sector == 2) {
            OVDCON = 0x2001;
        } else if (sector == 3) {
            OVDCON = 0x0801;
        } else if (sector == 4) {
            OVDCON = 0x0810;
        } else if (sector == 5) {
            OVDCON = 0x0210;
        }
    } else if (ccw_flag) { //Counter Clock Wise
        cw_flag != ccw_flag;


    }
    return 0; // success


}

s8 BLDC350wMajorityFunction(void) {

    u8 i = 0;
#ifdef debug
    u8 buf[32];
#endif


#ifdef debug
    for (i = 0; i < 32; i++) {
        buf[i] = '\0';
    }
#endif
    for (i = 0; i < 16; i += 4) {
        /* 3.3/1023=0.003225806/0.08=0.04 */
        bemfA = 0;
        bemfB = 0;
        bemfC = 0;
        if ((u16) (samples[i]*0.02) == (u16) (samples[i + 1]*0.02)) {
            bemfA = 1;
#ifdef debug
            //                    sprintf(buf, "2,%4X,%4X,%4X,%4X\r\n", samples[i], samples[i + 1], samples[i + 2], samples[i + 3]);
            sprintf(buf, "1,%4X,%4X,%4X,%4X\r\n", samples[i], samples[i + 1], samples[i + 2], samples[i + 3]);
            putsUART2((u16 *) buf);
#endif
        } else if ((u16) (samples[i]*0.02) == (u16) (samples[i + 2]*0.02)) {
            bemfB = 1;
#ifdef debug
            sprintf(buf, "2,%4X,%4X,%4X,%4X\r\n", samples[i], samples[i + 1], samples[i + 2], samples[i + 3]);
            putsUART2((u16 *) buf);
#endif
        } else if ((u16) (samples[i]*0.02) == (u16) (samples[i + 3]*0.02)) {
            bemfC = 1;
#ifdef debug
            sprintf(buf, "3,%4X,%4X,%4X,%4X\r\n", samples[i], samples[i + 1], samples[i + 2], samples[i + 3]);
            putsUART2((u16 *) buf);
#endif

        } else {
#ifdef debug
            sprintf(buf, "0,%4X,%4X,%4X,%4X\r\n", samples[i], samples[i + 1], samples[i + 2], samples[i + 3]);
            putsUART2((u16 *) buf);
#endif
        }
#ifdef debug
        for (i = 0; i < 32; i++) {
            buf[i] = '\0';
        }
        sprintf(buf, "M,%1X,%1X,%1X--\r\n", bemfA, bemfB, bemfC);
        putsUART2((u16 *) buf);
#endif
        bemfA = (bemfA ^ XOR) & AND_A[sector];
        bemfB = (bemfB ^ XOR) & AND_B[sector];
        bemfC = (bemfC ^ XOR) & AND_C[sector];
        logicalTest = bemfA | bemfB | bemfC;
        filterOutput = arrayUnique[logicalTest + filterOutput];
        if (filterOutput == 1) {
            if (XOR == 1) XOR = 0;
            else XOR = 1;
            if (++sector == 6) sector = 0;
            /*
             * Here Should to Do these :
             * 1-Commutate delay
             * 2-Speed Control
             * 3-Phase Advance (optional)
             * 4-PLL (optional)
             * 5-Commutate motor to next sector
             */
#ifdef debug
            for (i = 0; i < 32; i++) {
                buf[i] = '\0';
            }
            sprintf(buf, "xor,%1X,%1X,%2X--\r\n", sector, logicalTest, filterOutput);
            putsUART2((u16 *) buf);
#endif
            BLDC350wCommutateSensorless();
        }

    }
    return 0; // success
}

//if((IFS0>>15)==1){
//           debug();
//           debug();
//           IFS0 &= 0x7FFF;
//       }