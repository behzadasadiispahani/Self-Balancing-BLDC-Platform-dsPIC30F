/********************************************************************
 *
 *				PIC30F4011.h
 *
 ********************************************************************/

#ifndef _PIC30F4011_H
#define _PIC30F4011_H


/****************************
                Include
 *****************************/
#include "p30F4011.h"
#include "def.h"
#include "ADXL203.h"




_FOSC(CSW_FSCM_OFF & PRI & XT_PLL16);
_FWDT(WDT_OFF & WDTPSB_16 & WDTPSA_512);
_FBORPOR(PBOR_ON & BORV20 & PWRT_64 & RST_PWMPIN & MCLR_EN);
_FGS(CODE_PROT_OFF & GWRP_OFF);
_FICD(ICS_PGD);




/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */
extern volatile u8 cw_flag;
extern volatile u8 ccw_flag;

#define MC_NACK                 0xE0    //MC says NACK
#define MC_ACK                  0xE1    //MC says ACK
#define MC_OVCU                 0xE2    //MC says Over Current
#define MC_OVVO                 0xE3    //MC says Over Voltage
#define MC_LEFT                 0xE4
#define MC_RIGHT                0xE5

#define MM_STOP                 0xC0    //MM says Stop
#define MM_START                0xC1
#define MM_FOREWARD             0xC2
#define MM_BACKWARD             0xC3
#define MM_SPEED_UP             0xC4
#define MM_SPEED_DOWN           0xC5
#define MM_STOP_SLOW            0xC6
#define MM_START_SLOW           0xC7
#define MM_FOREWARD_SLOW        0xC8
#define MM_BACKWARD_SLOW        0xC9




s8 PIC30F4011MainInit(void);
s8 PIC30F4011Led_blank(void);
s8 PIC30F4011SPIInit(void);
s8 PIC30F4011UARTInit(void);
s8 PIC30F4011PWMStop(void);
s8 PIC30F4011PWMStart(void);
s8 PIC30F4011PWMInit(void);
s8 PIC30F4011ADCInit(void);
s8 PIC30F4011MM_MC_TalkInit(void);
s8 PIC30F4011MM2MCRequest(u16 request, u16 mc);
s8 PIC30F4011MM2MC_DOIT(void);





#endif		//end if def