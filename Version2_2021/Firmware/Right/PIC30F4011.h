/********************************************************************
 *
 *				PIC30F4011.h
 *
 ********************************************************************/

#ifndef _PIC30F4011_H
#define _PIC30F4011_H


/****************************
                Defenition
 *****************************/


/****************************
                Include
 *****************************/
#include "p30F4011.h"
#include "def.h"
#include "BLDC350w.h"


// FOSC
#pragma config FPR = FRC_PLL8          // Primary Oscillator Mode (FRC w/ PLL 8x)
#pragma config FOS = PRI                  // Oscillator Source (FRC Oscillator)

#pragma config FCKSMEN = CSW_ON_FSCM_OFF// Clock Switching and Monitor (Sw Enabled, Mon Disabled)
// FWDT
#pragma config FWPSB = WDTPSB_16        // WDT Prescaler B (1:16)
#pragma config FWPSA = WDTPSA_512       // WDT Prescaler A (1:512)
#pragma config WDT = WDT_OFF            // Watchdog Timer (Disabled)
// FBORPOR
#pragma config FPWRT = PWRT_64          // POR Timer Value (64ms)
#pragma config BODENV = BORV20          // Brown Out Voltage (Reserved)
#pragma config BOREN = PBOR_ON          // PBOR Enable (Enabled)
#pragma config LPOL = PWMxL_ACT_HI      
#pragma config HPOL = PWMxH_ACT_HI      
#pragma config PWMPIN = RST_PWMPIN      // PWM Output Pin Reset (Control with HPOL/LPOL bits)
#pragma config MCLRE = MCLR_DIS         // Master Clear Enable (Disabled)
// FGS
#pragma config GWRP = GWRP_OFF          // General Code Segment Write Protect (Disabled)
#pragma config GCP = CODE_PROT_OFF      // General Segment Code Protection (Disabled)
// FICD
#pragma config ICS = ICS_PGD            // Comm Channel Select (Use PGC/EMUC and PGD/EMUD)


#define CMD_STANDBY                                 0xC0
#define CMD_GOING_FORWARD                           0xC1    
#define CMD_GOING_BACKWARD                          0xC2
#define CMD_LEFT                                    0xC3
#define CMD_RIGHT                                   0xC4
#define CMD_STOP                                    0xC5


#define CMD_SPEED_FIX                               0xCA
#define CMD_SPEED_UP                                0xCB
#define CMD_SPEED_DOWN                              0xCC



#define CMD_BREAK                                   0x00
////////////////////////////////////////////////////////////////////////////////
#define CMD_SOFT_RUNNING_END                        0xA0    
#define CMD_SOFT_RUNNING_IN_PROGRESS                0xA1    
////////////////////////////////////////////////////////////////////////////////





#define SPEED_UP                            0xF1
#define SPEED_DOWN                          0xF2 //MC==Motor Controller

int8_t PIC30F4011DisableTimer(void);
int8_t PIC30F4011EnableTimer(void);
int8_t PIC30F4011MainInit(void);
int8_t PIC30F4011UARTInit(void);

int8_t PIC30F4011PWMInit(void);
int8_t PIC30F4011PWMStart(void);
int8_t PIC30F4011PWMStop(void);

int8_t PIC30F4011CalcSpeed(void) ;
int8_t PIC30F4011ControlSpeed(void) ;

int8_t PIC30F4011ADCInit(void);



int8_t PIC30F4011Led_blank(void);




//////////////////////////////////
//////////////////////////////////
//////////////////////////////////

void DEBUG_Show_text(uint16_t * text);
void DEBUG_Show_hex(uint8_t * buf);
void DEBUG_Show_char(uint8_t buf);
void DEBUG_Show_decimal(uint64_t number);
void DEBUG_Show_hex_Decimal(uint64_t number);
void DEBUG_Show_float(double number);




#endif		//end if def
