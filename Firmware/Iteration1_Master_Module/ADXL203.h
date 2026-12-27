/* 
 * File:   ADXL203.h
 * Author: BehzadAsadiIsfahani
 *
 * Created on July 7, 2014, 10:37 AM
 */

#ifndef ADXL203_H
#define	ADXL203_H

#include "def.h"



u8 ADXL203GetData(f16* X, f16* Y);
u8 ADXL203ConvertAngle(f16 Xout, f16 Yout, f16* X, f16* Y);
s8 ADXL203ADCInit(void);


#endif	/* ADXL203_H */

