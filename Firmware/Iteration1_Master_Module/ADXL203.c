
#include "ADXL203.h"
//#define Debug

/**
 *
 * @param X
 * @param Y
 * @return
 */
u8 ADXL203GetData(f16* X, f16* Y) {
    f16 X1out = 0, Y1out = 0;
    f16 X2out = 0, Y2out = 0;


    ADCON1 |= 0x8000;
    __delay_us(100);
    ADCON1 |= 0x0002;
    while (!(ADCON1 & 0x0001));
    ADCON1 &= 0x7FFF;
    //conversion is done
    //CH0->AN8,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs
    X1out = (ADCBUF0 * 0.00489); //CH0
    Y1out = (ADCBUF1 * 0.00489); //CH1
    X2out = (ADCBUF2 * 0.00489); //CH2          // sample : Xc:2.5  Xr:2.8  Xl:2.1
    Y2out = (ADCBUF3 * 0.00489); //CH3

    if (ADXL203ConvertAngle(X1out, Y1out, X, Y)) return 1; 
#ifdef Debug
    putsUART2((u16*) "\n\r\tGet Data...");
    u8 buf[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
//    sprintf(buf, "\tXout:%5.2f\tYout:%5.2f\tX:%5.2f\tY:%5.2f", X1out, Y1out, *X, *Y);
    sprintf(buf, "\tX1:%6.3f \tY1:%6.3f \tX2:%6.3f \tY2:%6.3f", X1out, Y1out, X2out, Y2out);
    putsUART2((u16*) buf);
#endif

    return 0;//success
}

/**
 * 
 * @param Xout  the original data from gyros
 * @param Yout  the original data from gyros
 * @param X     the angle
 * @param Y     the angle
 * @return      success or error
 */
u8 ADXL203ConvertAngle(f16 Xout, f16 Yout, f16* X, f16* Y) {
    //    errno = 0;

    if (Xout > 3.5) Xout = 3.5;
    if (Xout < 1.5) Xout = 1.5;

    if (Yout > 3.5) Yout = 3.5;
    if (Yout < 1.5) Yout = 1.5;

    //    *X = asinf(Xout - 2.5);
    //    *Y = asinf(Yout - 2.5);
    *X = (Xout - 2.5) / 0.01111;
    *Y = (Yout - 2.5) / 0.01111;
    //    if (!errno) {
    //        //        valid degree provided
    //    }

    return 0; //success
}

s8 ADXL203ADCInit(void) {
    TRISB = 0x01FF;
    ADCSSL = 0x0000;
    /* ADPCFG -> AN0,AN1,AN2,AN3,AN4,AN5,AN6,AN7,AN8  as Analog input.*/
    ADPCFG = 0x0000;
    /* ADCON1 Options
     * Continue in IDLE mode ,Integer Data Format ,auto ends sampling
     * Simultaneous Sampling all chanels , sample enable */
    ADCON1 = 0x00E8;

    /* ADCON2
     * External Vref +,-
     * 4Chanels
     * Interrupt at completion each sample */
    ADCON2 = 0x6300;
    /* ADCON3
     * Autosample time 1TAD, Clock drived from system,
     * conversion clock 4Tcy -> Tcy/2 *(4+1)=158ns, need external ref for 600Ksps Vdd=3-5 */
    ADCON3 = 0x1F3F;
    /* ADCHS
     * Mux A just use, CH0,CH1,CH2,CH3 -> negative Input Vref- pin,
     * CH0->AN8,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs */
    ADCHS = 0x0028;
    { //not useful
        ADCON1 |= 0x8000;
        __delay_ms(20);
        ADCON1 |= 0x0002;
        while (!(ADCON1 & 0x0001));
        ADCON1 &= 0x7FFF;
    }
#ifdef Debug
    putsUART2((u16*) "\t\tADXL Init...ed\n");
#endif
    return 0;
}

