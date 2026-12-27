/********************************************************************
 *
 *				PIC30F4011.c
 *
 ********************************************************************/

#include "PIC30F4011.h"
u8 buf[8];

u8 request = 0;
u8 cpu16bits = 0;

u8 responseLFlag = 0;
u8 responseRFlag = 0;

u16 responseL = 0;
u16 responseR = 0;
#ifndef Debug
//#define Debug
#endif

s16 main(void) {
    u16 i = 1;
    f16 Xdeg = 0, Ydeg = 0;
    u16 CMD = 0xFFFF, lastCMD = 0xFFFF;
    s8 ang = 0, lastAng = 0;
    s8 ret = 0;
    //    f16 lastXdeg = 0, lastYdeg = 0;

    if (PIC30F4011MainInit()) PIC30F4011Led_blank();
    __delay_ms(500);
    while (i) {
        //        lastXdeg = Xdeg, lastYdeg = Ydeg;
        Xdeg = 0, Ydeg = 0;
        ret = ADXL203GetData(&Xdeg, &Ydeg);
        if (!ret) {
            //success
            ang = Xdeg / 5;
            if (ang < 1 && ang > -1) {
                CMD = MM_STOP;
            } else if (ang > 0) {
                CMD = MM_BACKWARD;
            } else if (ang < 0) {
                CMD = MM_FOREWARD;
            }


            //            ret = Xdeg; //         / 10; //each 10 degree is a level
            //            if (ret >= 20) {
            //                //UP
            //                CMD = MM_SPEED_UP; //in forward direction DOWN means increase speed, and in backward means decrease speed
            //            } else if (ret <= -20) {
            //                //DOWN
            //                CMD = MM_SPEED_DOWN; //in forward direction DOWN means increase speed, and in backward means decrease speed
            //            } else if (ret > 10 && ret < 20) {
            //                //forward slowly
            //                CMD = MM_FOREWARD;
            //            } else if (ret <= -10 && ret > -20) {
            //                //backward slowly
            //                CMD = MM_BACKWARD;
            //            } else if (ret < 10 && ret >-10) {
            //                //stop
            //                CMD = MM_STOP;
            //            }

#ifdef Debug
            u8 buf2[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
            sprintf(buf2, "\n\rF-> Xdeg:%6.3f \tYdeg:%6.3f\t\t resp=%2X\n\r", Xdeg, Ydeg, responseL);
            //which CMD?
            putsUART2((u16*) buf2);
#endif

            switch (CMD) {
                case MM_FOREWARD:
                {
                    if (CMD != lastCMD) {
                        PIC30F4011MM2MCRequest(MM_FOREWARD, MC_LEFT);
                        PIC30F4011MM2MCRequest(MM_FOREWARD, MC_RIGHT);

                        if (responseL == MC_ACK) {
                            PIC30F4011MM2MCRequest(MM_START, MC_LEFT);
                            responseL = 0xffff;
                        }
                        if (responseR == MC_ACK) {
                            PIC30F4011MM2MCRequest(MM_START, MC_RIGHT);
                            responseR = 0xffff;
                        }
                        lastCMD = CMD;

                        //                        if (responseR == MC_ACK && responseL == MC_ACK) {
                        //                            PIC30F4011MM2MCRequest(MM_START, MC_LEFT);
                        //                            PIC30F4011MM2MCRequest(MM_START, MC_RIGHT);
                        //                            responseL = 0xffff;
                        //                            responseR = 0xffff;
                        //                            lastCMD = CMD;
                        //                        }
                    } else { //if (CMD == lastCMD)
                        if (ang < lastAng) {
                            lastAng = ang;
                            PIC30F4011MM2MCRequest(MM_SPEED_UP, MC_LEFT);
                            if (responseL == MC_ACK) {
                                responseL = 0xffff;
                            }
                            PIC30F4011MM2MCRequest(MM_SPEED_UP, MC_RIGHT);
                            if (responseR == MC_ACK) {
                                responseR = 0xffff;
                            }
                            lastCMD = CMD;
                        } else if (ang > lastAng) {
                            lastAng = ang;
                            PIC30F4011MM2MCRequest(MM_SPEED_DOWN, MC_LEFT);
                            if (responseL == MC_ACK) {
                                responseL = 0xffff;
                            }
                            PIC30F4011MM2MCRequest(MM_SPEED_DOWN, MC_RIGHT);
                            if (responseR == MC_ACK) {
                                responseR = 0xffff;
                            }
                            lastCMD = CMD;
                        }
                    }
                    break;
                }
                case MM_BACKWARD:
                {
                    if (CMD != lastCMD) {
                        PIC30F4011MM2MCRequest(MM_BACKWARD, MC_LEFT);
                        PIC30F4011MM2MCRequest(MM_BACKWARD, MC_RIGHT);
                        if (responseL == MC_ACK) {
                            PIC30F4011MM2MCRequest(MM_START, MC_LEFT);
                            responseL = 0xffff;
                        }
                        if (responseR == MC_ACK) {
                            PIC30F4011MM2MCRequest(MM_START, MC_RIGHT);
                            responseR = 0xffff;
                        }
                        lastCMD = CMD;

                        //                        if (responseR == MC_ACK && responseL == MC_ACK) {
                        //                            PIC30F4011MM2MCRequest(MM_START, MC_RIGHT);
                        //                            responseL = 0xffff;
                        //                            responseR = 0xffff;
                        //                            lastCMD = CMD;
                        //                        }
                    } else { //if (CMD == lastCMD)
                        if (ang > lastAng) {
                            lastAng = ang;
                            PIC30F4011MM2MCRequest(MM_SPEED_UP, MC_LEFT);
                            if (responseL == MC_ACK) {
                                responseL = 0xffff;
                            }
                            PIC30F4011MM2MCRequest(MM_SPEED_UP, MC_RIGHT);
                            if (responseR == MC_ACK) {
                                responseR = 0xffff;
                            }
                            lastCMD = CMD;
                        } else if (ang < lastAng) {
                            lastAng = ang;
                            PIC30F4011MM2MCRequest(MM_SPEED_DOWN, MC_LEFT);
                            if (responseL == MC_ACK) {
                                responseL = 0xffff;
                            }
                            PIC30F4011MM2MCRequest(MM_SPEED_DOWN, MC_RIGHT);
                            if (responseR == MC_ACK) {
                                responseR = 0xffff;
                            }
                            lastCMD = CMD;
                        }
                    }
                    break;
                }
                case MM_STOP:
                {
                    if (CMD != lastCMD) {
                        //  Fast stop for fast start

                        //                        if (lastCMD == MM_BACKWARD || lastCMD == MM_FOREWARD) {
                        //                        }
                        PIC30F4011MM2MCRequest(MM_STOP, MC_LEFT);
                        PIC30F4011MM2MCRequest(MM_STOP, MC_RIGHT);
                        if (responseL == MC_ACK) {
                            responseL = 0xffff;
                        }
                        if (responseR == MC_ACK) {
                            responseR = 0xffff;
                        }
                        lastCMD = CMD;
                    }
                    break;
                }
            }

        }
        __delay_ms(100);
    }

    //call stop and finish function
    while (1) {
        PIC30F4011Led_blank();
    }
}

s8 PIC30F4011MainInit(void) {
    //OSCCON = 0x3303;

    TRISD = 0x0007;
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
#ifdef Debug
#endif
    if (PIC30F4011UARTInit()) return 1;
    //    if (PIC30F4011SPIInit()) return 2;
    if (ADXL203ADCInit()) return 3;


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

s8 PIC30F4011SPIInit(void) {

    u16 conf1 = FRAME_ENABLE_OFF & FRAME_SYNC_OUTPUT &
            ENABLE_SDO_PIN & SPI_MODE16_ON & SPI_SMP_OFF &
            SPI_CKE_OFF & SLAVE_ENABLE_OFF & CLK_POL_ACTIVE_HIGH &
            MASTER_ENABLE_ON & SEC_PRESCAL_2_1 & PRI_PRESCAL_1_1;

    u16 conf2 = SPI_ENABLE & SPI_IDLE_STOP & SPI_RX_OVFLOW;

    //    CloseSPI1();
    ConfigIntSPI1(SPI_INT_DIS);
    OpenSPI1(conf1, conf2);
#ifdef Debug
    putsUART2((u16*) "\t\tSPI Init...ed\n");
#endif
    return 0; //success
}

s8 PIC30F4011UARTInit(void) {

    u16 baudrate = 103; //(u16) (FCY / 1600000) - 1; //9=(16Mhz/(16*100K))-1 // 200000) - 1; /* 39=(8Mhz/(16*12500))-1   Baud_Rate = Fcy /(16*(baudrate+1))     */
    u16 conf1 = UART_EN & UART_IDLE_CON & UART_RX_TX & UART_EN_WAKE & UART_DIS_LOOPBACK &
            UART_DIS_ABAUD & UART_NO_PAR_8BIT & UART_1STOPBIT;

    u16 conf2 = UART_TX_PIN_NORMAL & UART_TX_ENABLE &
            UART_INT_RX_3_4_FUL & UART_ADR_DETECT_DIS & UART_RX_OVERRUN_CLEAR;

    ConfigIntUART1(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART1(conf1, conf2, baudrate); //0x8000, 0x400, baudrate); //left
    ConfigIntUART2(UART_TX_INT_DIS & UART_RX_INT_EN);
    OpenUART2(conf1, conf2, baudrate); //right
#ifdef Debug
    putsUART2((u16*) "\t\tUART2 Init...ed\n");
    putsUART2((u16*) "\t\tUART1 Init...ed\n");
#endif
    return 0; //success
}

s8 PIC30F4011MM2MCRequest(u16 request, u16 mc) {
    request = (request << 8) | 0xDA;
    switch (mc) {
        case MC_LEFT:
            putsUART1((u16*) & request);
            break;
        case MC_RIGHT:
            putsUART2((u16*) & request);
            break;
    }
    return 0;
}

void __attribute__((interrupt, no_auto_psv)) _U1RXInterrupt(void) { //MC left says to MM
    /*                     test
       u16 btmp = 0;
       IFS0bits.U1RXIF = 0;
       while (DataRdyUART1()) {
           btmp = ReadUART1();
           putsUART2((u16*) & btmp);
       }
     */
    memset(buf, '\0', 16);
    u8 * buf_pointer = buf;
    IFS0bits.U1RXIF = 0;
    while (DataRdyUART1()) {
        //response
        (*(buf_pointer)++) = ReadUART1();
    }
    u16 i = 0;
    responseL = 0xFFFF;
    while ((i + 1) < 15) {
        //        u8 buf3[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        //        sprintf(buf3, "\n\rBuf[%u]=%X\n\r", i, buf[i]);
        //        putsUART2((u16*) buf3);
        if (buf[i] == 0xDA) {
            responseL = buf[i + 1];
            break;
        }
        i++;
    }
    //    u8 buf2[] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    //    sprintf(buf2, "\n\rReq=%X\n\r", request);
    //    putsUART2((u16*) buf2);
    responseLFlag = 1;
}

void __attribute__((interrupt, no_auto_psv)) _U2RXInterrupt(void) { //MC right says to MM
    /*  memset(buf, '\0', 16);
      u8 * buf_pointer = (u8*) buf;
      IFS1bits.U2RXIF = 0;
      while (DataRdyUART2()) {
          //response
          (*(buf_pointer)++) = ReadUART2();
      }
      responseRFlag = 1;
      responseR = buf[0]; //second Item is the res
     */
    memset(buf, '\0', 16);
    u8 * buf_pointer = buf;
    IFS1bits.U2RXIF = 0;
    while (DataRdyUART2()) {
        //response
        (*(buf_pointer)++) = ReadUART2();
    }
    u16 i = 0;
    responseR = 0xFFFF;
    while ((i + 1) < 15) {
        if (buf[i] == 0xDA) {
            responseR = buf[i + 1];
            break;
        }
        i++;
    }
    responseRFlag = 1;

}

void __attribute__((interrupt, no_auto_psv)) _CNInterrupt(void) {
    if (IFS0bits.CNIF) {
        //        if (LATFbits.LATF5 == 0 && LATFbits.LATF4 == 0) response = MC_NACK;
        //        if (LATFbits.LATF5 == 0 && LATFbits.LATF4 == 1) response = MC_ACK;
        //        if (LATFbits.LATF5 == 1 && LATFbits.LATF4 == 0) response = MC_OVCU;
        //        if (LATFbits.LATF5 == 1 && LATFbits.LATF4 == 1) response = MC_OVVO;
    }
    IFS0 &= 0x7FFF; //Clear CN Interrupt Flag

}

void __attribute__((interrupt, no_auto_psv)) _INT0Interrupt(void) {

    LATDbits.LATD3 = 1;
    __delay_ms(3000);
    LATDbits.LATD3 = 0;
    __delay_ms(3000);
    //    IFS0 &= 0xFFFE; /*Reset INT0IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT1Interrupt(void) {

    LATDbits.LATD3 = 1;
    __delay_ms(1000);
    LATDbits.LATD3 = 0;
    __delay_ms(1000);
    IFS1 &= 0xFFFE; /*Reset INT1IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _INT2Interrupt(void) {

    LATDbits.LATD3 = 1;
    __delay_ms(2000);
    LATDbits.LATD3 = 0;
    __delay_ms(2000);
    IFS1 &= 0xFF7F; /*Reset INT2IF*/
    //    while (1);
}

void __attribute__((interrupt, no_auto_psv)) _OscillatorFail(void) {

    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv)) _AddressError(void) {

    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv))_StackError(void) {
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}

void __attribute__((interrupt, no_auto_psv))_MathError(void) {
    while (1) {
        LATDbits.LATD3 = 1;
        __delay_ms(100);
        LATDbits.LATD3 = 0;
        __delay_ms(100);
    }
}




/*
     s8 PIC30F4011MM_MC_TalkInit(void) {
    //setting request command lines

    //TODO: edit B
    TRISB = 0x01FF; // all are analoge input

    TRISF = 0x0070; // RF4,5,6 are as input ,,  RF0,1,2,3 are as output
    TRISE = 0x0030; // RE5,4   are as input ,,  RE3,2,1,0 are as output        RE15-6 output too

    //setting response command lines
    TRISC = 0x6000; //2 pins are input to get interrupt from MC devices
    CNEN1 = 0x0003;
    IFS0 &= 0x7FFF; //Clear CN Interrupt Flag
    IPC3 |= 0x7000;
    IEC0 |= 0x8000;

}
s8 PIC30F4011MM2MC_DOIT(void) {
    //    LATFbits.LATF3 = 1;
    //    LATEbits.LATE3 = 1;
    //    __delay_ms(100);
    //    while (1);
    //    LATFbits.LATF3 = 0;
    //    LATEbits.LATE3 = 0;
}
 */
