/********************************************************************
 *
 *				PIC30F4011.c
 *
 ********************************************************************/

#include "PIC30F4011.h"
//#define DEBUGING

///////////////////////////////////////////////////////////////////////////////
const uint16_t MAX512 = 1024 / 2;
const uint16_t MARGIN = (1024 / 2) * 0.15;
const uint8_t SPEED_CHANGE_STEPS = 20;
///////////////////////////////////////////////////////////////////////////////
uint8_t THIS = MOTOR_LEFT;
///////////////////////////////////////////////////////////////////////////////
uint8_t T4T5_32BitInterrupt = 0;
uint16_t samples[16] = {0};
uint8_t newSamplesAvailable = 0;
///////////////////////////////////////////////////////////////////////////////


uint8_t responseLFlag = 0;
uint8_t responseRFlag = 0;

uint16_t responseL = 0;
uint16_t responseR = 0;

///////////////////////////////////////////////////////////////////////////////
double dutyCycle = 0.5f;

///////////////////////////////////////////////////////////////////////////////
///////////////////////////////////////////////////////////////////////////////
static double difud_last_stat = 0xFFFF;
///////////////////////////////////////////////////////////////////////////////
///uint16_t ud_min = 0, ud_max = 1023, lr_min = 0, lr_max = 1023;
uint16_t UD = 0, LR = 0;
double difUD = 0;
double difLR = 0;
double difUD_Last = 0;
double difLR_Last = 0;
///////////////////////////////////////////////////////////////////////////////
uint8_t COMMAND = CMD_STANDBY;
uint8_t COMMAND_EXTERA = CMD_STANDBY;
uint8_t SOFT_RUNNING = CMD_SOFT_RUNNING_END;
///////////////////////////////////////////////////////////////////////////////
uint8_t SPEED = CMD_SPEED_FIX;
static uint8_t SPEED_CHNG_STEP = 0;
///////////////////////////////////////////////////////////////////////////////

int16_t main(void) {
//    __delay_ms(3000);
//    while (!PIC30F4011MainInit()) {
//        PIC30F4011Led_blank();
//    }
//    PIC30F4011Led_blank();
//
//    PIC30F4011PWMStart();
//    while (1) {
//        BLDC350wPWMCommutateSensored(ROTATE_DIRECT_CW);
//
//    };
//
//
//    __delay_ms(3000);
    __delay_us(10);
    while (!PIC30F4011MainInit()) {
        PIC30F4011Led_blank();
    }
    __delay_ms(1000);
    DEBUG_Show_text((uint16_t*) "\n************************************************\n");
    DEBUG_Show_text((uint16_t*) "\n\tFanAvaranParvazIsfahan Co.\n");
    DEBUG_Show_text((uint16_t*) "\n\tWheelchair CONTROLLER\n");
    DEBUG_Show_text((uint16_t*) "\n\tTechnical Manager\n");
    DEBUG_Show_text((uint16_t*) "\n\tCapitan AmirHosein Binaie\n");
    DEBUG_Show_text((uint16_t*) "\n\tHardware Designing - Software Programming\n");
    DEBUG_Show_text((uint16_t*) "\n\tBehzad Asadi Isfahani\n");
    DEBUG_Show_text((uint16_t*) "\n\tALL RIGHT RESERVED\n");
    //DEBUG_Show_text((uint16_t*) "\n\t(+98) 935 644 4348\n");
    DEBUG_Show_text((uint16_t*) "\n************************************************\n");
    PIC30F4011Led_blank();


    //PIC30F4011PWMStart();



    while (1) {
        //__delay_us(10);
        PIC30F4011CalcSpeed();
        PIC30F4011ControlSpeed();

        switch (COMMAND) {
            case CMD_STOP:
            {

                break;
            }
            case CMD_STANDBY:
            {
                break;
            }
            case CMD_BREAK:
            {
                break;
            }
            case CMD_GOING_FORWARD:
            {

                PIC30F4011PWMStart();



                switch (COMMAND_EXTERA) {
                    case CMD_LEFT:

                        break;
                    case CMD_RIGHT:

                        break;
                }
                break;
            }
            case CMD_GOING_BACKWARD:
            {

                PIC30F4011PWMStart();


                switch (COMMAND_EXTERA) {
                    case CMD_LEFT:

                        break;
                    case CMD_RIGHT:

                        break;
                }
                break;
            }

        }

        //        if (T4T5_32BitInterrupt) {
        //            PIC30F4011Check();
        //            T4T5_32BitInterrupt = 0;
        //        }


    }



    while (1) {
        PIC30F4011Led_blank();
    }
    return 1;
}

int8_t PIC30F4011CalcSpeed(void) {

    if (SOFT_RUNNING == CMD_SOFT_RUNNING_IN_PROGRESS) {
        newSamplesAvailable = 0;
        return 1;
    }
    LR = samples[8];
    UD = samples[12];
    static uint8_t shown = 0;

    if ((UD <= MAX512 + MARGIN) && (UD >= MAX512 - MARGIN) && (LR <= MAX512 + MARGIN) && (LR >= MAX512 - MARGIN)) {
        ///////////////////////////
        //STOP
        COMMAND = CMD_STOP;
        SOFT_RUNNING = CMD_SOFT_RUNNING_IN_PROGRESS;
        difUD = 0;
        ///////////////////////////
#ifdef DEBUGING
        if (!shown) {
            shown = 1;
            char buf[96] = {0};
            sprintf(buf, "\tSTOP %3.2lf, %3.2lf --> %3.2lf\n", difUD_Last, difud_last_stat, difUD);
            DEBUG_Show_text((uint16_t*) buf);
        }
#endif
        ///////////////////////////
        //newSamplesAvailable = 1;
        PIC30F4011EnableTimer();
        return 1;
        ///////////////////////////
    }
    shown = 0;

    if (UD > MAX512 + MARGIN) {
        ///////////////////////////
        //Forward CMD
        COMMAND = CMD_GOING_FORWARD;
        difUD = (UD - (MAX512 + MARGIN)) * 100.0f / (float) MAX512;
        ///////////////////////////
    } else if (UD < MAX512 - MARGIN) {
        ///////////////////////////
        //Backward CMD
        COMMAND = CMD_GOING_BACKWARD;
        difUD = ((MAX512 + MARGIN) - UD) * 100.0f / (float) MAX512;
        ///////////////////////////
    }
    SOFT_RUNNING = CMD_SOFT_RUNNING_IN_PROGRESS;
    if (LR > MAX512 + MARGIN) {
        ///////////////////////////
        //Right CMD
        COMMAND_EXTERA = CMD_RIGHT;
        difLR = (LR - (MAX512 + MARGIN)) * 100.0f / (float) MAX512;
        ///////////////////////////
    } else if (LR < MAX512 - MARGIN) {
        ///////////////////////////
        //Left CMD
        COMMAND_EXTERA = CMD_LEFT;
        difLR = ((MAX512 + MARGIN) - LR) * 100.0f / (float) MAX512;
        ///////////////////////////
    } else {
        ///////////////////////////
        COMMAND_EXTERA = CMD_STANDBY;
        ///////////////////////////
    }
    ///////////////////////////
    if (difUD > 100) {
        difUD = 100;
    } else if (difUD < 0) {
        difUD = 0;
    }
    ///////////////////////////
    if (difLR > 100) {
        difLR = 100;
    } else if (difLR < 0) {
        difLR = 0;
    }
    ///////////////////////////
#ifdef DEBUGING
    char buf[96] = {0};
    switch (COMMAND) {
        case CMD_GOING_FORWARD:
            sprintf(buf, "\tGoing Forward %3.2lf", difUD);
            DEBUG_Show_text((uint16_t*) buf);
            break;
        case CMD_GOING_BACKWARD:
            sprintf(buf, "\tGoing Backward %3.2lf", difUD);
            DEBUG_Show_text((uint16_t*) buf);
            break;
    }
    switch (COMMAND_EXTERA) {
        case CMD_LEFT:
            sprintf(buf, "\tTurning Left %3.2lf", difLR);
            DEBUG_Show_text((uint16_t*) buf);
            break;
        case CMD_RIGHT:
            sprintf(buf, "\tTurning Right %3.2lf", difLR);
            DEBUG_Show_text((uint16_t*) buf);
            break;
    }
    DEBUG_Show_text((uint16_t*) "\n");
#endif
    ///////////////////////////
    PIC30F4011EnableTimer();

    return 1;
}

int8_t PIC30F4011ControlSpeed(void) {
    if (T4T5_32BitInterrupt == 0) {
        return 1;
    }
    if (difUD == difUD_Last) {
        SOFT_RUNNING = CMD_SOFT_RUNNING_END;
        difud_last_stat = difUD_Last;
        SPEED = CMD_SPEED_FIX;
        SPEED_CHNG_STEP = 0;
        T4T5_32BitInterrupt = 0;
        return 1;
    }
    if (difUD < difUD_Last) {
        //SPEED Down
        SPEED = CMD_SPEED_DOWN;
        SPEED_CHNG_STEP++;
        difud_last_stat = difUD_Last - (((difUD_Last - difUD) / (float) SPEED_CHANGE_STEPS) * SPEED_CHNG_STEP);
        if (SPEED_CHNG_STEP >= SPEED_CHANGE_STEPS) {
            difUD_Last = difUD;
            difud_last_stat = difUD_Last;
            PIC30F4011DisableTimer();
            if (COMMAND == CMD_STOP) {
                BLDC350wPWMStopCommutateSensored();
                dutyCycle = 0.0f;
#ifdef DEBUGING
                DEBUG_Show_text((uint16_t*) "\t----SOFT STOPED----\n");
#endif
            }
        }
        dutyCycle = difud_last_stat / 100;
        PDC1 = PDC2 = PDC3 = (PTPER + 1) * dutyCycle;

#ifdef DEBUGING
        char buf[96] = {0};
        sprintf(buf, "\tSPEED_DOWN %3.2lf --> %3.2lf\t %3.2lf\t\t%u\n", difUD_Last, difUD, difud_last_stat, PDC1);
        DEBUG_Show_text((uint16_t*) buf);
#endif
    } else {
        //SPEED Up
        SPEED = CMD_SPEED_UP;
        SPEED_CHNG_STEP++;
        difud_last_stat = difUD_Last + (((difUD - difUD_Last) / (float) SPEED_CHANGE_STEPS) * SPEED_CHNG_STEP);
        if (SPEED_CHNG_STEP >= SPEED_CHANGE_STEPS) {
            difUD_Last = difUD;
            difud_last_stat = difUD_Last;
            PIC30F4011DisableTimer();
        }

        dutyCycle = difud_last_stat / 100;
        PDC1 = PDC2 = PDC3 = (PTPER + 1) * dutyCycle;

#ifdef DEBUGING
        char buf[96] = {0};
        sprintf(buf, "\tSPEED_UP %3.2lf --> %3.2lf\t %3.2lf\t\t%u\n", difUD_Last, difUD, difud_last_stat, PDC1);
        DEBUG_Show_text((uint16_t*) buf);
#endif
    }

    return 1;
}

int8_t PIC30F4011Led_blank(void) {
    PORTFbits.RF1 = 1;
    __delay_ms(1000);
    PORTFbits.RF1 = 0;
    __delay_ms(1000);
    return 1; //success
}

int8_t PIC30F4011MainInit(void) {
//    OSCCONL = 0x46;
//    OSCCONL = 0x57;
//    OSCCONL = 0x03;
//    
//    OSCCONH = 0x78;
//    OSCCONH = 0x9A;
//    OSCCONH = 0x33;
    
    TRISFbits.TRISF1 = 0; //LED Out

    //    INTCON1 &= 0x8000; /*disable nesting interrupt*/
    //    INTCON2 = 0x0000;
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
    if (!PIC30F4011UARTInit()) return 0;
    //    //    if (PIC30F4011SPIInit()) return 2;
    //    if (!PIC30F4011ADCInit()) return 0;
    //
    //    if (!PIC30F4011EnableTimer()) return 0;

    if (!PIC30F4011PWMInit()) return 0;

    return 1; //success
}

int8_t PIC30F4011PWMInit(void) {
    LATE = 0x0000;
    if (THIS == MOTOR_LEFT) {
        TRISE = 0x0000;
    } else if (THIS == MOTOR_RIGHT) {
        TRISE = 0x0100;
    }
    ADPCFG = 0x0038;
    TRISBbits.TRISB3 = 1;
    TRISBbits.TRISB4 = 1;
    TRISBbits.TRISB5 = 1;

//    INTCON1 &= 0x8000;
//    INTCON2 = 0x0000;
//    IFS0bits.CNIF = 0;
//    IPC3bits.CNIP = 7;
//    IEC0bits.CNIE = 1;
//
//    CNPU1 = 0x0000;
//    CNEN1 = 0x00E0;

    //    TRISDbits.TRISD0 = 1;
    //    TRISDbits.TRISD1 = 1;
    //
    ////    IPC0bits.IC1IP = 5;
    ////    IPC1bits.IC2IP = 6;
    ////    IPC4bits.IC8IP = 7;
    //
    //    IEC0bits.IC1IE = 1;
    //    IEC0bits.IC2IE = 1;
    //    IEC1bits.IC8IE = 1;
    //
    //    IFS0bits.IC1IF = 0;
    //    IFS0bits.IC2IF = 0;
    //    IFS1bits.IC8IF = 0;
    //
    //    //T3CON = 0x8000;
    //    
    //    
    //    IC1CON = 0x0001;
    //    IC2CON = 0x0001;
    //    IC8CON = 0x0001;




    //    HALL_EFFECT_A_TRIS = 1;
    //    HALL_EFFECT_B_TRIS = 1;
    //    HALL_EFFECT_C_TRIS = 1;
    /************************************************
          Fosc = 4Mhz,PLLx16
          Fcpu = 16MHz,        Tcpu = 62.5ns
          Fcy  = 16MHz,        Tcy  = 62.5ns
          Fpwm = 10KHz,        Tpwm = 100us
          Fpwm = 50Hz,         Tpwm = 20ms

          Tpwm = Tcy*(PTPER+1)*(PTMR Prescale)
     ************************************************/
    //PTCON = 0x0000; //prescale 1:1 , 0=free mode,2=up/down mode, Postscale 1:1, off
    //PTPER = 0x063F; //10KHz //Period value <14:0> ,Lenght of The period of a pulse
    //PTMR = 0x0005; //PWM counts PTMR to PTPER


    //PWM Time Base Control Register
    PTCON = 0x0000; //prescale 1:1 ,free mode, Postscale 1:1, off
    //PTPER = 0x0B84; //10KHz  at Fcy = 29.48 MHz//Period value <14:0> ,Lenght of The period of a pulse
    //PTPER = 0x05C2; //10KHz at 7.37MHz * PLL8 = Fcy = 14.74 MHz //Period value <14:0> ,Lenght of The period of a pulse
    PTPER = (FCY / 10000) - 1; //10KHz FPWM


    PTMR = 0x0000; //PWM counts PTMR to PTPER
    PDC1 = PDC2 = PDC3 = (PTPER + 1) * dutyCycle;


    /* this line mixed with OVDCON register in BLDC350wStartRotate() function to use PWM control*/
    PWMCON1 = 0x00FF; // 0x0077 is complementry mode, 0x0777 is independent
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
    DTCON1 = 0x0003;

    //    FLTACON=0x000F;
    //     FBORPOR &= 0x0000FF;
    //     FLTAIF=0;

    OVDCON = 0x0000; //Stop Every PWM
    return 1; // success
}

int8_t PIC30F4011PWMStart(void) {
    PTCON |= 0x8000; // Enable PWM time base
    return 1; //success
}

int8_t PIC30F4011PWMStop(void) {
    OVDCON = 0x0000; //Stop Every PWM
    PTCON &= 0x7FFF; // disable PWM time base
    return 1; //success
}

int8_t PIC30F4011ADCInit(void) {
    TRISB = 0x01FF;

    // ,AN6,AN7 selected for input
    ADCSSL = 0x00C0;

    /* ADPCFG -> AN0,AN1,AN2,AN6,AN7  as Analog input.*/
    ADPCFG = 0x0038;
    //ADPCFGbits.PCFG5 = 0;

    /* ADCON1 Options
     * Continue in IDLE mode ,Integer Data Format ,auto ends sampling
     * Simultaneous Sampling all chanels , sample enable */
    ADCON1 = 0x00EC;

    /* ADCON2
     * External Vref +,-
     * 4Chanels
     * Interrupt at completion each sample */
    ADCON2 = 0x870C;

    /* ADCON3
     * Auto sample time 1TAD, Clock drived from system,
     * conversion clock 4Tcy -> Tcy/2 *(4+1)=158ns, need external ref for 600Ksps Vdd=3-5 */
    ADCON3 = 0x000A;
    /* ADCHS
     * Mux A just use, CH0,CH1,CH2,CH3 -> negative Input Vref- pin,
     * CH0->AN7,  CH1->AN3,  CH2->AN4,CH3->AN5 Positive Inputs */
    ADCHS = 0x0000;
    { //not useful
        //        ADCON1 |= 0x8000;
        //        __delay_ms(20);
        //        ADCON1 |= 0x0002;
        //        while (!(ADCON1 & 0x0001));
        //        ADCON1 &= 0x7FFF;
    }
    ADCON1 |= 0x8000;
    __delay_us(100);
    IPC2bits.ADIP = 0x06;
    IEC0bits.ADIE = 1;
    IFS0bits.ADIF = 0;

    return 1; //success
}

int8_t PIC30F4011UARTInit(void) {

    uint16_t baudrate = 94; //103; //(u16) (FCY / 1600000) - 1; //9=(16Mhz/(16*100K))-1 // 200000) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */
    uint16_t conf1 = UART_EN & UART_IDLE_CON & UART_RX_TX & UART_EN_WAKE & UART_DIS_LOOPBACK &
            UART_EN_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;
    //UART_DIS_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;

    uint16_t conf2 = UART_TX_PIN_NORMAL & UART_TX_ENABLE &
            UART_INT_RX_3_4_FUL & UART_ADR_DETECT_DIS & UART_RX_OVERRUN_CLEAR;

    ConfigIntUART1(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART1(conf1, conf2, baudrate); //0x8000, 0x400, baudrate); //left
    ConfigIntUART2(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART2(conf1, conf2, baudrate); //right

    return 1; //success
}

int8_t PIC30F4011DisableTimer(void) {
    //Disable T4
    T4CON = 0x0000;
    //Disable T5 INT
    IEC1 &= 0xFFBF; //              T5IE
    //    IEC1 &= 0xFFDF; //              T4IE
    //Clear T4,T5 INT Flag
    IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
    return 1;
}

int8_t PIC30F4011EnableTimer(void) {
    T4CON = 0x0008; //              32BIT TIMER,Prescaler 1:1

    //    PR5 = 0x001C;
    //    PR4 = 0x1D44; //125 Milli Sec at 14.74MHz
    PR5 = 0x0038;
    PR4 = 0x3A88; //125 Milli Sec at 14.74MHz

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
    IPC5bits.T5IP = 0x07;
    IFS1 &= 0xFFBF; //              T5IF


    //enableing...
    T4CON |= 0x8000;

    return 1; //success
}

//////////////////////////////////
//////////////////////////////////
//////////////////////////////////

void __attribute__((interrupt, no_auto_psv)) _T5Interrupt(void) {
    T4T5_32BitInterrupt = 1;
    //
    //    if (difUD == difUD_Last) {
    //        SOFT_RUNNING = CMD_SOFT_RUNNING_END;
    //        difud_last_stat = difUD_Last;
    //        SPEED = CMD_SPEED_FIX;
    //        SPEED_CHNG_STEP = 0;
    //
    //        IFS1bits.T5IF = 0;
    //        return;
    //    }
    //    if (difUD < difUD_Last) {
    //        //SPEED Down
    //        SPEED = CMD_SPEED_DOWN;
    //        SPEED_CHNG_STEP++;
    //        difud_last_stat = difUD_Last - (((difUD_Last - difUD) / (float) SPEED_CHANGE_STEPS) * SPEED_CHNG_STEP);
    //        if (SPEED_CHNG_STEP >= SPEED_CHANGE_STEPS) {
    //            difUD_Last = difUD;
    //            difud_last_stat = difUD_Last;
    //            if (COMMAND == CMD_STOP) {
    //                BLDC350wPWMStopCommutateSensored();
    //                dutyCycle = 0.0f;
    //#ifdef DEBUGING
    //                DEBUG_Show_text((uint16_t*) "\t----SOFT STOPED----\n");
    //#endif
    //            }
    //        }
    //        dutyCycle = difud_last_stat / 100;
    //        PDC1 = PDC2 = PDC3 = (PTPER + 1) * dutyCycle;
    //
    //#ifdef DEBUGING
    //        char buf[96] = {0};
    //        sprintf(buf, "\tSPEED_DOWN %3.2lf --> %3.2lf\t %3.2lf\t\t%u\n", difUD_Last, difUD, difud_last_stat, PDC1);
    //        DEBUG_Show_text((uint16_t*) buf);
    //#endif
    //    } else {
    //        //SPEED Up
    //        SPEED = CMD_SPEED_UP;
    //        SPEED_CHNG_STEP++;
    //        difud_last_stat = difUD_Last + (((difUD - difUD_Last) / (float) SPEED_CHANGE_STEPS) * SPEED_CHNG_STEP);
    //        if (SPEED_CHNG_STEP >= SPEED_CHANGE_STEPS) {
    //            difUD_Last = difUD;
    //            difud_last_stat = difUD_Last;
    //        }
    //
    //        dutyCycle = difud_last_stat / 100;
    //        PDC1 = PDC2 = PDC3 = (PTPER + 1) * dutyCycle;
    //
    //#ifdef DEBUGING
    //        char buf[96] = {0};
    //        sprintf(buf, "\tSPEED_UP %3.2lf --> %3.2lf\t %3.2lf\t\t%u\n", difUD_Last, difUD, difud_last_stat, PDC1);
    //        DEBUG_Show_text((uint16_t*) buf);
    //#endif
    //    }


    IFS1bits.T5IF = 0;
    return;
    //IFS1 &= 0xFFBF; //              T5IF
    //    IFS1 &= 0xFFDF; //              T4IF
}

void __attribute__((interrupt, no_auto_psv)) _U1RXInterrupt(void) {
    /*
 
        IFS0bits.U1RXIF = 0;
        while (DataRdyUART1()) {
            //response
            scanRxWifi[idxWriteScanRxWifi++] = ReadUART1();
            if (idxWriteScanRxWifi > SCAN_RX_WIFI_SIZE) {
                memset((uint8_t*) scanRxWifi, 0, SCAN_RX_WIFI_SIZE);
                idxWriteScanRxWifi = 0;
            }
        }
     */
}

void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void) {
    IFS1bits.U2RXIF = 0;
    /*
    memset(buf2, 0, SCAN_RX_WIFI_SIZE);
    uint8_t * buf_pointer = buf2;
    while (DataRdyUART2() && buf_pointer != NULL) {
        //response
        (*(buf_pointer)++) = ReadUART2();
    }
    //putsUART2(buf2);
     */
}

void __attribute__((interrupt, no_auto_psv)) _ADCInterrupt(void) {

    //DEBUG_Show_text((uint16_t*) "\n____ADCInterrupt\n");
    /* 10bits ADC =>    2^10=1024 step, resulation is 0-1023 */
    /* --  Neutral Voltage
     * --  10K/(47K+68K+10K)=0.08Vbus => Max: 36v*0.080=2.880v
     * --  Vref is 0-3.3v
     * --  each step is 3.3/1024 = 0.003225
     */

    if (SOFT_RUNNING == CMD_SOFT_RUNNING_IN_PROGRESS) {
        newSamplesAvailable = 0;
        IFS0bits.ADIF = 0;
        return;
    }
    uint8_t counter = 0;
    //AN0,AN1,AN2 are Repeated 4 times
    samples[counter++] = ADCBUF0; //AN4
    samples[counter++] = ADCBUF1; //AN0
    samples[counter++] = ADCBUF2; //AN1
    samples[counter++] = ADCBUF3; //AN2
    samples[counter++] = ADCBUF4; //AN5
    samples[counter++] = ADCBUF5; //AN0
    samples[counter++] = ADCBUF6; //AN1
    samples[counter++] = ADCBUF7; //AN2
    samples[counter++] = ADCBUF8; //AN6
    samples[counter++] = ADCBUF9; //AN0
    samples[counter++] = ADCBUFA; //AN1
    samples[counter++] = ADCBUFB; //AN2
    samples[counter++] = ADCBUFC; //AN7
    samples[counter++] = ADCBUFD; //AN0
    samples[counter++] = ADCBUFE; //AN1
    samples[counter++] = ADCBUFF; //AN2
    //
    //    LR = samples[8];
    //    UD = samples[12];
    //    static uint8_t shown = 0;
    //
    //    if ((UD <= MAX512 + MARGIN) && (UD >= MAX512 - MARGIN) && (LR <= MAX512 + MARGIN) && (LR >= MAX512 - MARGIN)) {
    //        ///////////////////////////
    //        //STOP
    //        COMMAND = CMD_STOP;
    //        SOFT_RUNNING = CMD_SOFT_RUNNING_IN_PROGRESS;
    //        difUD = 0;
    //        ///////////////////////////
    //#ifdef DEBUGING
    //        if (!shown) {
    //            shown = 1;
    //            char buf[96] = {0};
    //            sprintf(buf, "\tSTOP %3.2lf, %3.2lf --> %3.2lf\n", difUD_Last, difud_last_stat, difUD);
    //            DEBUG_Show_text((uint16_t*) buf);
    //        }
    //#endif
    //        ///////////////////////////
    //        newSamplesAvailable = 1;
    //        IFS0bits.ADIF = 0;
    //        return;
    //        ///////////////////////////
    //    }
    //    shown = 0;
    //
    //    if (UD > MAX512 + MARGIN) {
    //        ///////////////////////////
    //        //Forward CMD
    //        COMMAND = CMD_GOING_FORWARD;
    //        difUD = (UD - (MAX512 + MARGIN)) * 100.0f / (float) MAX512;
    //        ///////////////////////////
    //    } else if (UD < MAX512 - MARGIN) {
    //        ///////////////////////////
    //        //Backward CMD
    //        COMMAND = CMD_GOING_BACKWARD;
    //        difUD = ((MAX512 + MARGIN) - UD) * 100.0f / (float) MAX512;
    //        ///////////////////////////
    //    }
    //    SOFT_RUNNING = CMD_SOFT_RUNNING_IN_PROGRESS;
    //    if (LR > MAX512 + MARGIN) {
    //        ///////////////////////////
    //        //Right CMD
    //        COMMAND_EXTERA = CMD_RIGHT;
    //        difLR = (LR - (MAX512 + MARGIN)) * 100.0f / (float) MAX512;
    //        ///////////////////////////
    //    } else if (LR < MAX512 - MARGIN) {
    //        ///////////////////////////
    //        //Left CMD
    //        COMMAND_EXTERA = CMD_LEFT;
    //        difLR = ((MAX512 + MARGIN) - LR) * 100.0f / (float) MAX512;
    //        ///////////////////////////
    //    } else {
    //        ///////////////////////////
    //        COMMAND_EXTERA = CMD_STANDBY;
    //        ///////////////////////////
    //    }
    //    ///////////////////////////
    //    if (difUD > 100) {
    //        difUD = 100;
    //    } else if (difUD < 0) {
    //        difUD = 0;
    //    }
    //    ///////////////////////////
    //    if (difLR > 100) {
    //        difLR = 100;
    //    } else if (difLR < 0) {
    //        difLR = 0;
    //    }
    //    ///////////////////////////
    //#ifdef DEBUGING
    //    char buf[96] = {0};
    //    switch (COMMAND) {
    //        case CMD_GOING_FORWARD:
    //            sprintf(buf, "\tGoing Forward %3.2lf", difUD);
    //            DEBUG_Show_text((uint16_t*) buf);
    //            break;
    //        case CMD_GOING_BACKWARD:
    //            sprintf(buf, "\tGoing Backward %3.2lf", difUD);
    //            DEBUG_Show_text((uint16_t*) buf);
    //            break;
    //    }
    //    switch (COMMAND_EXTERA) {
    //        case CMD_LEFT:
    //            sprintf(buf, "\tTurning Left %3.2lf", difLR);
    //            DEBUG_Show_text((uint16_t*) buf);
    //            break;
    //        case CMD_RIGHT:
    //            sprintf(buf, "\tTurning Right %3.2lf", difLR);
    //            DEBUG_Show_text((uint16_t*) buf);
    //            break;
    //    }
    //    DEBUG_Show_text((uint16_t*) "\n");
    //#endif
    //    ///////////////////////////
    newSamplesAvailable = 1;
    IFS0bits.ADIF = 0;
}

//void __attribute__((interrupt, no_auto_psv)) _IC8Interrupt(void) {
//    if (THIS == MOTOR_LEFT) {
//        BLDC350wPWMCommutateSensored(ROTATE_DIRECT_CW);
//    } else if (THIS == MOTOR_RIGHT) {
//        BLDC350wPWMCommutateSensored(ROTATE_DIRECT_CCW);
//    }
//    if (IFS1bits.IC8IF) {
//        DEBUG_Show_text((uint16_t*) "\n____IC8Interrupt\n");
//        uint8_t tmp = IC8BUF;
//        tmp = IC8BUF;
//        tmp = IC8BUF;
//        tmp = IC8BUF;
//        IFS1bits.IC8IF = 0;
//    }
//
//
//    return;
//}

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void) {
    if (IFS0bits.CNIF) {
        BLDC350wPWMCommutateSensored(ROTATE_DIRECT_CW);

#ifdef DEBUGING
        if (PORTBbits.RB3) {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B3 - 1\n");
        } else {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B3 - 0\n");
        }
        if (PORTBbits.RB4) {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B4 - 1\n");
        } else {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B4 - 0\n");
        }
        if (PORTBbits.RB5) {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B5 - 1\n");
        } else {
            DEBUG_Show_text((uint16_t*) "\n____CNInterrupt --> B5 - 0\n");
        }
#endif

    }
    IFS0bits.CNIF = 0;
}

void __attribute__((interrupt, no_auto_psv)) _INT0Interrupt(void) {

    DEBUG_Show_text((uint16_t*) "\n____INT0Interrupt\n");
    LATDbits.LATD3 = 1;
    __delay_ms(3000);
    LATDbits.LATD3 = 0;
    __delay_ms(3000);
    //    IFS0 &= 0xFFFE; /*Reset INT0IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT1Interrupt(void) {

    DEBUG_Show_text((uint16_t*) "\n____INT1Interrupt\n");
    LATDbits.LATD3 = 1;
    __delay_ms(1000);
    LATDbits.LATD3 = 0;
    __delay_ms(1000);
    IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT2Interrupt(void) {
    DEBUG_Show_text((uint16_t*) "\n____INT2Interrupt\n");
    LATDbits.LATD3 = 1;
    __delay_ms(2000);
    LATDbits.LATD3 = 0;
    __delay_ms(2000);
    IFS1 &= 0xFF7F; /*Reset INT2IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _OscillatorFail(void) {

    DEBUG_Show_text((uint16_t*) "\n____****____OscillatorFail\n");
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv)) _AddressError(void) {

    DEBUG_Show_text((uint16_t*) "\n____****____AddressError\n");
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv))_StackError(void) {
    DEBUG_Show_text((uint16_t*) "\n____****____StackError\n");
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv))_MathError(void) {
    DEBUG_Show_text((uint16_t*) "\n____****____MathError\n");
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

//////////////////////////////////////
//////////////////////////////////////
//////////////////////////////////////

void DEBUG_Show_text(uint16_t * text) {
    putsUART1(text);
    return;
}

void DEBUG_Show_hex(uint8_t * buf) {

    uint8_t buftmp[4] = {0};
    uint16_t idx = 0;
    while (*buf != 0) {
        if ((idx + 1) % 16 == 0) {
            sprintf((char*) buftmp, "%02X\n", *buf);
        } else {
            sprintf((char*) buftmp, "%02X ", *buf);
        }
        putsUART1((uint16_t*) buftmp);
        buf++;
        idx++;
        memset(buftmp, 0, 4);
    }

    return;
}

void DEBUG_Show_char(uint8_t buf) {
    putsUART1((uint16_t*) & buf);
    return;
}

void DEBUG_Show_decimal(uint64_t number) {
    uint8_t buftmp[32] = {0};
    int ret = sprintf((char*) buftmp, "%llu", number);
    if (ret > 0) {
        putsUART1((uint16_t*) buftmp);
    }
    return;
}

void DEBUG_Show_hex_Decimal(uint64_t number) {
    uint8_t buftmp[32] = {0};
    int ret = sprintf((char*) buftmp, "%08llX", number);
    if (ret > 0) {
        putsUART1((uint16_t*) buftmp);
    }
    return;
}

void DEBUG_Show_float(double number) {
    uint8_t buftmp[32] = {0};
    int ret = sprintf((char*) buftmp, "%f", number);
    if (ret > 0) {
        putsUART1((uint16_t*) buftmp);
    }
    return;
}
