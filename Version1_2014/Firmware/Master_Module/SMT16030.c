#include "SMT16030.h"

     u16 period=0,
                  pulse=0;

     u8 res1H=0,res1L=0,res2H=0,res2L=0,
                   res3H=0,res3L=0,res4H=0,res4L=0;
     u8 i=0;

u8 SMT16030Init() {
//T1CK pin
}
/*
{


     INTCON=0xD0;
     INTCON2=0xF5;
     T1CON=0x80;
     TMR1H=0;
     TMR1L=0;
     T1CON|=0x01;

     while(i!=2);

     INTCON=0xD0;
     INTCON2=0xF5;
     T1CON=0x80;
     TMR1H=0;
     TMR1L=0;
     T1CON|=0x01;

    while(i!=5);

     Soft_UART_Write('I');//debug
     while(pulse>period) pulse-=period;
     
}

void Interrupt(){
     if(INT0IF){
        if(i==0){
             res1L=TMR1L;
             res1H=TMR1H;
             i++;
             INTCON &=0xFD;
        }
        if(i==1){
             T1CON &=0xFE;
             res2L=TMR1L;
             res2H=TMR1H;
             i++;
             period= (res2H*256+res2L) - (res1H*256+res1L);
             INTCON=0x00;
 //            INTCON &=0xFD;
        }
        if(i==3){
             res3L=TMR1L;
             res3H=TMR1H;
             i++;
             INTCON2=0xB5;
             INTCON &=0xFD;

        }
        if(i==4){
             T1CON &=0xFE;
             res4L=TMR1L;
             res4H=TMR1H;
             i++;
             pulse= (res4H*256+res4L) - (res3H*256+res3L);
             INTCON=0x00;


        }

     }


}
 * */