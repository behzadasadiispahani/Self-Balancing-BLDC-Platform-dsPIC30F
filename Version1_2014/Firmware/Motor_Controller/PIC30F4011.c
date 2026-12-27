/********************************************************************
 *
 *				PIC30F4011.c
 *
 ********************************************************************/

#include "PIC30F4011.h"

volatile u16 samples[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
volatile u8 newSamplesAvailable = 0;

volatile u8 sensorlessSelected = 0;
volatile u8 sensoredSelected = 1;

volatile u8 requestFlag = 0;
volatile u8 continueFlag = 0;
volatile u16 request = 0;

volatile u8 cw_flag = 1;
volatile u8 ccw_flag = 0;

volatile u8 T4T5_32BitInterrupt = 0;


u8 buf[16];
f16 dutyCycle = 0.6;

s16 main(void) {
    u16 i = 0;
    u16 resp = 0;


    if (PIC30F4011MainInit()) PIC30F4011Led_blank();

    while (1) {
        //Stop befor switch
        if (sensoredSelected && requestFlag) {
            switch (request) {
                case MM_STOP:
                {
                    requestFlag = 0;
                    continueFlag = 0;
                    PIC30F4011PWMStop();
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
                case MM_START:
                {
                    requestFlag = 0;
                    continueFlag = 1;
                    PIC30F4011PWMStart();
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;

                    while (continueFlag) {
                        if (BLDC350wPWMCommutateSensored()) PIC30F4011Led_blank();
                    }
                    break;
                }
                case MM_FOREWARD:
                {//foreward
                    //                    PIC30F4011PWMStop();
                    request = MM_START;
                    cw_flag = 1;
                    ccw_flag = 0;

                    requestFlag = 1;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
                case MM_BACKWARD:
                {//backward
                    //                    PIC30F4011PWMStop();
                    request = MM_START;
                    cw_flag = 0;
                    ccw_flag = 1;

                    requestFlag = 1;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
                case MM_SPEED_UP:
                {//speed up
                    PIC30F4011PWMSpeedConfigure(MC_SPEED_UP);
                    request = MM_START;
                    requestFlag = 1;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
                case MM_SPEED_DOWN:
                {//speed down
                    PIC30F4011PWMSpeedConfigure(MC_SPEED_DOWN);
                    request = MM_START;
                    requestFlag = 1;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
            }

        }

        //        else if (sensorlessSelected) {
        //            //Stop befor switch
        //            if (newSamplesAvailable == 1) {
        //                newSamplesAvailable = 0;
        //                if (BLDC350wMajorityFunction()) PIC30F4011Led_blank();
        //
        //            }
        //        }
    }


    //PIC30F4011PWMStop();

    //call stop and finish function
    while (1) {
        PIC30F4011Led_blank();
    }
}

s8 PIC30F4011MainInit(void) {
    //OSCCON = 0x3303;
    TRISD = 0x0002;

    INTCON1 &= 0x8000; /*disable nesting interrupt*/
    INTCON2 = 0x0000;
    //    {/*Init*/
    //        IPC0 |= 0x0007; /*Set INT0IP<2:0> as High periority*/
    //        IFS0 &= 0xFFFE; /*Reset INT0IF*/
    //        IEC0 |= 0x0001; /*Set INT0IE*/
    //    }
    //    {/*Init*/
    //        IPC4 |= 0x0006; /*Set INT1IP<2:0> as High periority */
    //        IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //        IEC1 |= 0x0001; /*Set INT1IE*/
    //    }
    //    {/*Init*/
    //        IPC5 |= 0x6000; /*Set INT2IP<14:11> as High periority*/
    //        IFS1 &= 0xFF7F; /*Reset INT2IF*/
    //        IEC1 |= 0x0080; /*Set INT2IE*/
    //    }

#ifdef debug
#endif

    if (PIC30F4011UARTInit()) return 1;
    if (PIC30F4011PWMInit()) return 3;
    //if (PIC30F4011ADCInit()) return 5;
    return 0; //success
}

s8 PIC30F4011Led_blank(void) {

    LATDbits.LATD3 = 1;
    //__delay32(1000000);//1sec
    __delay_ms(1000);
    LATDbits.LATD3 = 0;
    __delay_ms(1000);
    return 0; //success
}

s8 PIC30F4011PWMSpeedConfigure(u16 conf) {
    if (conf == MC_SPEED_UP) {
        dutyCycle += 0.05;
    }
    if (conf == MC_SPEED_DOWN) {
        dutyCycle -= 0.05;
    }
    if (dutyCycle > 1.0) dutyCycle = 1.0;
    if (dutyCycle < 0.6) dutyCycle = 0.6;

    PDC1 = (PTPER + 1) * dutyCycle;
    PDC2 = (PTPER + 1) * dutyCycle;
    PDC3 = (PTPER + 1) * dutyCycle;
}

s8 PIC30F4011PWMInit() {
    LATE = 0x0000;
    TRISE = 0x0100;
    ADPCFG = 0xFFFF; //A2D Port Con, All pins are digital input.
    LATB = 0x0000;
    TRISB = 0xFFFF; //as input

    /************************************************
          Fosc = 4Mhz,PLLx16
          Fcpu = 16MHz,        Tcpu = 62ns
          Fcy  = 16MHz,        Tcy  = 62ns
          Fpwm = 10KHz,        Tpwm = 99.2us

          Tpwm = Tcy*(PTPER+1)*(PTMR Prescale)
     ************************************************/

    PTCON = 0x0000; //prescale 1:1 , 0=free mode,2=up/down mode, Postscale 1:1, off
    PTPER = 0x063F; //10KHz //Period value <14:0> ,Lenght of The period of a pulse
    PTMR = 0x0005; //PWM counts PTMR to PTPER
    PDC1 = (PTPER + 1) * dutyCycle;
    PDC2 = (PTPER + 1) * dutyCycle;
    PDC3 = (PTPER + 1) * dutyCycle;

    /* this line mixed with OVDCON register in BLDC350wStartRotate() function to use PWM control*/
    PWMCON1 = 0x00FF; // 0x00FF is complementry mode, 0x0FFF is independent
    /***********************************************************************************
        PWMCON2:
        1-Updates to the active PDC registers are immediate
        1-Output overrides via the OVDCON register are synchronized to the PWM time base
        0-Updates from duty cycle and period buffer registers are enabled
        PostScaler 1:1  0x0006, 1:8  0x0706, 1:16 0x0F06
     ***********************************************************************************/
    PWMCON2 = 0x0006;
    /**********************************
          Tdead time = DTCON1 * Tcy
     **********************************/
    DTCON1 = 0x0008;

    //    FLTACON=0x000F;
    //     FBORPOR &= 0x0000FF;
    //     FLTAIF=0;
    return 0; // success
}

s8 PIC30F4011PWMStart(void) {
    PTCON |= 0x8000; // Enable PWM time base
    return 0; //success
}

s8 PIC30F4011PWMStop(void) {
    PTCON &= 0x7FFF; // disable PWM time base
    return 0; //success
}

s8 PIC30F4011UARTInit(void) {

    u16 baudrate = 103; //(u16) (FCY / 1600000) - 1; //9=(16Mhz/(16*100K))-1 // 200000) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */
    u16 conf1 = UART_EN & UART_IDLE_CON & UART_RX_TX & UART_EN_WAKE & UART_DIS_LOOPBACK &
            UART_DIS_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;

    u16 conf2 = UART_TX_PIN_NORMAL & UART_TX_ENABLE &
            UART_INT_RX_3_4_FUL & UART_ADR_DETECT_DIS & UART_RX_OVERRUN_CLEAR;

    ConfigIntUART2(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART2(conf1, conf2, baudrate);
    putsUART2((u16*) "\t\tUART2 Init...ed\n");
#ifdef Debug
#endif
    return 0; //success
}

s8 PIC30F4011ADCInit(void) {
    ADCSSL = 0x0000;
    /* ADPCFG -> AN0,AN1,AN2,AN3,AN4,AN5 as Analog, AN6,AN7,AN8 as Digital inputs.*/
    ADPCFG = 0x01C0;
    /* ADCON1 Options
     * Continue in IDLE mode ,Integer Data Format , PWM interrupt ends sampling
     * Simultaneous Sampling all chanels , sample auto start , sample enable */
    ADCON1 = 0x006E;
    /* ADCON2
     * External Vref +,-
     * 4Chanels
     * Interrupt at completion each 4 sample */
    ADCON2 = 0x630C;
    /* ADCON3
     * Autosample time 1TAD, Clock drived from system,
     * conversion clock 4Tcy -> Tcy/2 *(4+1)=158ns, need external ref for 600Ksps Vdd=3-5 */
    ADCON3 = 0x0104;
    /* ADCHS
     * Mux A just use, CH0,CH1,CH2,CH3 -> negative Input Vref- pin,
     * CH0->AN2,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs */
    ADCHS = 0x0022;
    /* Enable ADC Interrupt */
    INTCON1 = 0x8000; // &=0x071E;
    IFS0 &= 0xF7FF;
    IEC0 |= 0x0800;
    IPC2 |= 0x7000;
    /* Enable ADC Module */
    ADCON1 |= 0x8000;

    return 0;
}

s8 PIC30F4011DisableLowChangeSpeed() {
    //Disable T4
    T4CON = 0x0000;
    //Disable T5 INT
    IEC1 &= 0xFFBF; //              T5IE
    //    IEC1 &= 0xFFDF; //              T4IE
    //Clear T4,T5 INT Flag
    IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
    return 0;
}

s8 PIC30F4011EnableLowChangeSpeed() {
    //s8 PIC30F4011EnableLowChangeSpeed(d32 t_delay) {//sec
    //INIT FOR 80000000*62.5nsec=5.00sec

    T4CON = 0x2008; //              32BIT TIMER,Prescaler 1:1
    PR5 = 0X0262;
    PR4 = 0X5A00;
    //    PR5 = t_delay << 16;
    //    PR4 = t_delay;


    //WRITTING...
    TMR5HLD = 0x00; // HIGH;
    TMR4 = 0x00; //LOW;

    //READING...
    //    LOW = TMR4;
    //    HIGH = TMR5HLD;

    //INTERRUPT...
    IEC1 |= 0x0060; //              T5IE
    IPC5 |= 0x0700; //             T5IP
    IFS1 &= 0xFFBF; //              T5IF


    //enableing...
    T4CON |= 0x8000;

    return 0; //success
}

void __attribute__((interrupt, no_auto_psv)) _T5Interrupt(void) { //MC left says to MM
    T4T5_32BitInterrupt = 1;
    IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
}

void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void) { //MC left says to MM
    memset(buf, '\0', 16);
    u8 * buf_pointer = (u8*) buf;
    IFS1bits.U2RXIF = 0;
    while (DataRdyUART2()) {
        //    response
        (*(buf_pointer)++) = ReadUART2();
    }
    u16 i = 0;
    request = 0xFFFF;
    while ((i + 1) < 15) {
#ifdef debug
        //        u8 buf3[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        //        sprintf(buf3, "\n\rBuf[%u]=%X\n\r", i, buf[i]);
        //        putsUART2((u16*) buf3);
#endif
        if (buf[i] == 0xDA) {
            request = buf[i + 1];
            break;
        }
        i++;
    }
    //    u8 buf2[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    //    sprintf(buf2, "\n\rReq=%X\n\r", request);
    //    putsUART2((u16*) buf2);
    if (request == MM_START) continueFlag = 1;
    else continueFlag = 0;
    requestFlag = 1; //!requestFlag;
}

void __attribute__((interrupt, no_auto_psv)) _ADCInterrupt(void) {
    /* 10bits ADC =>    2^10=1024 step, resulation is 0-1023 */
    /* --  Neutral Voltage
     * --  10K/(47K+68K+10K)=0.08Vbus => Max: 36v*0.080=2.880v
     * --  Vref is 0-3.3v
     * --  each step is 3.3/1024 = 0.003225
     */
    u8 counter = 0;
    u16* res = (u16*) (&ADCBUF0);
    for (counter = 0; counter < 16; counter++, res++)
        samples[counter] = *res;

    newSamplesAvailable = 1;
    IFS0 &= 0xF7FF;
}

void __attribute__((interrupt, no_auto_psv)) _INT0Interrupt(void) {

    LATDbits.LATD3 = 0;
    //    __delay_ms(1000);
    //    IFS0 &= 0xFFFE; /*Reset INT0IF*/
    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT1Interrupt(void) {

    //    if (LATFbits.LATF2 == 0 && LATFbits.LATF1 == 0 && LATFbits.LATF0 == 0) request = MM_STOP;
    //    if (LATFbits.LATF2 == 0 && LATFbits.LATF1 == 0 && LATFbits.LATF0 == 1) request = MM_START;
    //    if (LATFbits.LATF2 == 0 && LATFbits.LATF1 == 1 && LATFbits.LATF0 == 0) request = MM_FOREWARD;
    //    if (LATFbits.LATF2 == 0 && LATFbits.LATF1 == 1 && LATFbits.LATF0 == 1) request = MM_BACKWARD;
    //    if (LATFbits.LATF2 == 1 && LATFbits.LATF1 == 0 && LATFbits.LATF0 == 0) request = MM_SPEED_UP;
    //    if (LATFbits.LATF2 == 1 && LATFbits.LATF1 == 0 && LATFbits.LATF0 == 1) request = MM_SPEED_DOWN;
    //
    //    LATDbits.LATD3 = 0;
    //    __delay_ms(1000);
    //    LATDbits.LATD3 = 1;
    //    __delay_ms(1000);

    IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT2Interrupt(void) {

    LATDbits.LATD3 = 0;
    //    __delay_ms(1000);
    //    IFS1 &= 0xFF7F; /*Reset INT2IF*/
    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _OscillatorFail(void) {
    LATDbits.LATD3 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _AddressError(void) {
    LATDbits.LATD3 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv))_StackError(void) {
    LATDbits.LATD3 = 0;

    while (1);
}

void __attribute__((interrupt, no_auto_psv))_MathError(void) {
    LATDbits.LATD3 = 0;
    while (1);
}


/*

 */



/***
 s8 PIC30F4011DisableLowChangeSpeed() {
    //Disable T1
    T1CON = 0x0000;
    //Disable T1 INT
    IEC0 &= 0xFFF7; //              T1IE
    //Clear T1 INT Flag
    IFS0 &= 0xFFF7; //              T1IF
    return 0;
}

s8 PIC30F4011EnableLowChangeSpeed() {
    //INIT FOR 80000000*63nsec=5.04sec
    T1CON = 0x2030; //              32BIT TIMER,Prescaler 1:1
    PR1 = 0xFFFF;

    //WRITTING...
    TMR1 = 0x00; //LOW;

    //INTERRUPT...
    IEC0 |= 0x0008; //              T1IE
    IPC0 |= 0x7000; //              T1IP
    IFS0 &= 0xFFF7; //              T1IF


    //enableing...
    T1CON |= 0x8000;

    return 0; //success
}

void __attribute__((interrupt, no_auto_psv)) _T1Interrupt(void) { //MC left says to MM
    T4T5_32BitInterrupt = 1;
    IFS0 &= 0xFFF7; //              T1IF
}

 */







/*
  case MM_STOP_SLOW:
                {//stop
                    //decreasing speed and then stop
                    requestFlag = 0;
                    continueFlag = 1;

                    PIC30F4011PWMSpeedConfigure(MC_SPEED_SET);
                    i = 0;
                    if (PIC30F4011EnableLowChangeSpeed()) return 4;
                    while (continueFlag) {
                        if (T4T5_32BitInterrupt) {
                            T4T5_32BitInterrupt = 0;
                            LATDbits.LATD3 = !LATDbits.LATD3;
                            PIC30F4011PWMSpeedConfigure(MC_SPEED_DOWN);
                            i++;
                        }
                        if (i > 4) {
                            PIC30F4011DisableLowChangeSpeed();
                            continueFlag = 0;
                        }
                        if (BLDC350wPWMCommutateSensored()) PIC30F4011Led_blank();
                    }
                    PIC30F4011PWMStop();
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;

                    break;

                }
                case MM_START_SLOW:
                {//start
                    requestFlag = 0;
                    continueFlag = 1;
                    PIC30F4011PWMStart();
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;

                    dutyCycle = 0.65;
                    PIC30F4011PWMSpeedConfigure(MC_SPEED_SET);
                    i = 0;
                    if (PIC30F4011EnableLowChangeSpeed()) return 4;
                    while (continueFlag) {
                        if (T4T5_32BitInterrupt) {
                            T4T5_32BitInterrupt = 0;
                            LATDbits.LATD3 = !LATDbits.LATD3;
                            PIC30F4011PWMSpeedConfigure(MC_SPEED_UP);
                            i++;
                        }
                        if (i > 4) {
                            PIC30F4011DisableLowChangeSpeed();
                        }
                        if (BLDC350wPWMCommutateSensored()) PIC30F4011Led_blank();
                    }
                    break;
                }
                case MM_FOREWARD_SLOW:
                {//foreward
                    //                    PIC30F4011PWMStop();
                    request = MM_STOP_SLOW;
                    cw_flag = 1;
                    ccw_flag = 0;

                    requestFlag = 0;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }
                case MM_BACKWARD_SLOW:
                {//backward
                    //                    PIC30F4011PWMStop();
                    request = MM_STOP_SLOW;
                    cw_flag = 0;
                    ccw_flag = 1;

                    requestFlag = 0;
                    resp = (MC_ACK << 8) | 0xDA;
                    putsUART2((u16 *) & resp);
                    resp = 0;
                    break;
                }



 */