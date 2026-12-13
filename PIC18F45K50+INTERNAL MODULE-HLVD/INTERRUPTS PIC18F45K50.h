//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*USFULL LIBRARIES*//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//#include "EXTERNAL INTERRUPTS PIC18F45K50.h"
//#include "EXTERNAL INTERRUPTS ON CHANGE PIC18F45K50.h"
#include "TIMER_0 PIC18F45K50.h"
///////////////////////////////////*  PIC18F45K50   - INTERRUPTS*////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void interrupt PIC18F45K50(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void interrupt PIC18F45K50(void)
{
    unsigned int i,j;
    unsigned char P_B,P_C;

    //////////--------------------------------------------------//////////
    ///////////////KEEP DATA AS COME HERE////////////////
    //////////--------------------------------------------------//////////
    //FOR IOC:
    P_B=PORTB;  //befor the state on PORTB will change - keep the data! 
    P_C=PORTC;  //befor the state on PORTC will change - keep the data!
    P_B=P_B & 0xf0; //delet the low 4 bits
    P_C=P_C & 0b11110111; //delet the RC3 bit

    //////////--------------------------------------------------//////////
    /////////////////EXTERNAL INTERRUPTS////////////////
    //////////--------------------------------------------------//////////
    /////////////EXTERNAI INTERRUPT - INT0
    if(INTCONbits.INT0IF==1 && PORTBbits.RB0==1)    //if we came here there was interrupt, but to insure we ask again if 'INT0IF'='1'
    {
        INTCONbits.INT0IF=0;    //reset INT0 flag

        PORTAbits.RA1=1;
        for(i=0;i<100;i++)
        {
            __delay_ms(10);
        }
        PORTAbits.RA1=0;

        goto EXIT_INTERRUPTS;
    }
    /////////////EXTERNAI INTERRUPT - INT1
    if(INTCON3bits.INT1IF==1 && PORTBbits.RB1==1)    //if we came here there was interrupt, but to insure we ask again if 'INT1IF'='1'
    {
        INTCON3bits.INT1IF=0;    //reset INT1 flag

        PORTAbits.RA2=1;
        for(i=0;i<100;i++)
        {
            __delay_ms(10);
        }
        PORTAbits.RA2=0;

        goto EXIT_INTERRUPTS;
    }
    /////////////EXTERNAI INTERRUPT - INT2
    if(INTCON3bits.INT2IF==1 && PORTBbits.RB2==1)    //if we came here there was interrupt, but to insure we ask again if 'INT2IF'='1'
    {
        INTCON3bits.INT2IF=0;    //reset INT2 flag

        PORTAbits.RA3=1;
        for(i=0;i<100;i++)
        {
            __delay_ms(10);
        }
        PORTAbits.RA3=0;

        goto EXIT_INTERRUPTS;
    }

    //////////--------------------------------------------------//////////
    /////////////////EXTERNAL IOC//////////////////////////////
    //////////--------------------------------------------------//////////
    if(INTCONbits.IOCIF==1)
    {
        //P_B=PORTB;  //befor the state on PORTB will change - keep the data!
        //P_C=PORTC;  //befor the state on PORTC will change - keep the data!
        PORTB=0x00;  //reaset PORTB
        PORTC=0x00;  //reaset PORTC

        INTCONbits.IOCIF=0;    //reset IOC flag

        switch(P_B) //for PORTB
        {
            case 0x10:                  //RB4
                for(j=0;j<1;j++)
                {
                    PORTAbits.RA1=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA1=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x20:                  //RB5
                for(j=0;j<2;j++)
                {
                    PORTAbits.RA1=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA1=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x40:                  //RB6
                for(j=0;j<3;j++)
                {
                    PORTAbits.RA1=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA1=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x80:                  //RB7
                for(j=0;j<4;j++)
                {
                    PORTAbits.RA1=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA1=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
        }
        ////////////////////////////////////////////////////////////
        switch(P_C) //for PORTC
        {
            case 0x01:                  //RC0
                for(j=0;j<1;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x02:                  //RC1
                for(j=0;j<2;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x04:                  //RC2
                for(j=0;j<3;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x10:                  //RC4
                for(j=0;j<4;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x20:                  //RC5
                for(j=0;j<5;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x40:                  //RC6
                for(j=0;j<6;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
                //***************************************
            case 0x80:                  //RC7
                for(j=0;j<7;j++)
                {
                    PORTAbits.RA2=1;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                    PORTAbits.RA2=0;
                    for(i=0;i<100;i++)
                    {
                    __delay_ms(10);
                    }
                }
                goto EXIT_INTERRUPTS;
                break;
        }
    }
    //////////--------------------------------------------------//////////
    /////////////////////////////TIMER_0////////////////////////////
    //////////--------------------------------------------------//////////
    if(INTCONbits.TMR0IF==1)
    {
        INTCONbits.TMR0IF=0;    //reset TIMER_0 flag

        TIMER_0_END=1;  //flag for stop in the main program

        goto EXIT_INTERRUPTS;
    }
    //////////--------------------------------------------------//////////
    //////////////////////////COMPARATORS//////////////////////
    //////////--------------------------------------------------//////////
    if(PIR2bits.C1IF==1)    //COMPARATOR_1
    {
        PIR2bits.C1IF=0;    //reset c1 flag
        
        PORTBbits.RB0=1;
        for(i=0;i<100;i++)
        {
            __delay_ms(10);
        }
        PORTBbits.RB0=0;

        goto EXIT_INTERRUPTS;
    }
    //////////////////////
    if(PIR2bits.C2IF==1)    //COMPARATOR_2
    {
        PIR2bits.C2IF=0;    //reset c2 flag
        
        PORTBbits.RB1=1;
        for(i=0;i<100;i++)
        {
            __delay_ms(10);
        }
        PORTBbits.RB1=0;

        goto EXIT_INTERRUPTS;
    }
    //////////--------------------------------------------------//////////
    /////////////////////////////HLVD/////////////////////////////////
    //////////--------------------------------------------------//////////
    if(PIR2bits.HLVDIF==1)
    {
        PIR2bits.HLVDIF=0;    //reset HLVD flag

        switch(HLVDCONbits.VDIRMAG) //high or low voltage?
        {
            case 0: P_RA1=1; break; //low
            case 1: P_RA2=1; break; //high
        }

        goto EXIT_INTERRUPTS;
    }
    //////////--------------------------------------------------//////////
    ////////////////////////////////EXIT//////////////////////////////
    //////////--------------------------------------------------//////////
    EXIT_INTERRUPTS:    //reaet all flags
    INTCONbits.INT0IF=0;    //reset INT0 flag
    INTCON3bits.INT1IF=0;    //reset INT1 flag
    INTCON3bits.INT2IF=0;    //reset INT2 flag
    ////////////
    INTCONbits.IOCIF=0;    //reset IOC flag
    ////////////
    INTCONbits.TMR0IF=0;    //reset TIMER_0 flag
    ////////////
    PIR2bits.C1IF=0;    //reset c1 flag
    PIR2bits.C2IF=0;    //reset c2 flag
    ////////////
    PIR2bits.HLVDIF=0;    //reset HLVD flag
}