/************************************************************
 *
 *				def.h
 *
 *************************************************************/

#ifndef _def_H
#define _def_H

/****************************
                Defenition
 *****************************/
#define     PLLx        8
#define     Fosc        7370000 * PLLx        //4000000 * PLLx   /*4MHz * PLL8 Fosc*/
#define     FCY         Fosc/4
//#define     Tcy         1/FCY

/****************************
                Include
 *****************************/

#include <xc.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <uart.h>
#include <spi.h>
#include <libpic30.h>
#include <p30F4011.h>


#include "BLDC350w.h"



#endif		//end if def