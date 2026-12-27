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
#include "def.h"
#include "p30F4011.h"
#include "BLDC350w.h"



_FOSC(CSW_FSCM_OFF & PRI & XT_PLL16);
_FWDT(WDT_OFF & WDTPSB_16 & WDTPSA_512);
_FBORPOR(PBOR_ON & BORV20 & PWRT_64 & RST_PWMPIN & MCLR_EN);
_FGS(CODE_PROT_OFF & GWRP_OFF);
_FICD(ICS_PGD);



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





extern volatile u8 L3G4200DDataAvailable;
extern u8 delay1u;
/**
 *     public variable should be define in c files instead of h files.
 *     After that, can redefine it as extern variable in any h files.
       Can't assign any values while redefining it with extern key.
 */
//extern  u8 cw_flag;
//extern  u8 ccw_flag;


#define MC_SPEED_SET                           0xF0 //MC==Motor Controller
#define MC_SPEED_UP                            0xF1
#define MC_SPEED_DOWN                          0xF2 //MC==Motor Controller




s8 PIC30F4011MainInit(void);
s8 PIC30F4011Led_blank(void);
s8 PIC30F4011SPIInit(void);
s8 PIC30F4011UARTInit(void);
s8 PIC30F4011PWMStop(void);
s8 PIC30F4011PWMStart(void);
s8 PIC30F4011PWMInit(void);
s8 PIC30F4011PWMSpeedConfigure(u16 conf);
s8 PIC30F4011ADCInit(void);
s8 PIC30F4011DisableLowChangeSpeed();
s8 PIC30F4011EnableLowChangeSpeed();




#endif		//end if def