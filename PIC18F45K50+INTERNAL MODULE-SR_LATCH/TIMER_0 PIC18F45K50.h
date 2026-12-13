//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - TIMER_0*///////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define TIMER_0_MODE_TIMER_1_sec 1
#define TIMER_0_MODE_TIMER_1_msec 2
#define TIMER_0_MODE_TIMER_1_usec 3
////////////
#define TIMER_0_LENGTH_8_BIT 1
#define TIMER_0_LENGTH_16_BIT 0
////////////
#define TIMER_0_START 1
#define TIMER_0_STOP 0
////////////
#define TIMER_0_INT_ENABLE 1
#define TIMER_0_INT_DISABLE 0
////////////
unsigned char TIMER_0_END=0;    //flag to know when the interrupt when TIMER_0 came to 'ffffh'
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_TIMER_0_TIMER(unsigned char mode,unsigned long int rounds);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_TIMER_0_TIMER(unsigned char mode,unsigned long int rounds)
{
    unsigned char thigh,tlow;
    unsigned long int i;
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + DIGITAL IN 'PIC18F45K50_PORTS()'!!!
     */

    INTCONbits.TMR0IF=0;    //reset TIMER_0 flag
    RCONbits.IPEN=0;    //enable priority
    INTCONbits.GIE=1;   //enable all interrupts+high priority
    INTCONbits.PEIE=1;  //enable all peripherals interrupts+low priority
    INTCONbits.TMR0IE=TIMER_0_INT_ENABLE;   //enable INT of TIMER_0
    ///////////////
    switch(mode)
    {
        case 1: //TIMER 1 sec
            T0CONbits.T08BIT=TIMER_0_LENGTH_16_BIT;
            T0CONbits.T0CS=0;   //TIMER MODE
            T0CONbits.PSA=0;

            switch(PIC_OSC_SPEED)
            {
                case 8:                                 //8 Mhz
                    T0CONbits.T0PS2=1;T0CONbits.T0PS1=0;T0CONbits.T0PS0 =0;
                    thigh=0x0B;tlow=0xDC;
                    break;
                case 16:                                 //16 Mhz
                    T0CONbits.T0PS2=1;T0CONbits.T0PS1=0;T0CONbits.T0PS0 =1;
                    thigh=0x0B;tlow=0xDC;
                    break;
                case 24:                                 //24 Mhz
                    T0CONbits.T0PS2=1;T0CONbits.T0PS1=1;T0CONbits.T0PS0 =0;
                    thigh=0x48;tlow=0xE5;
                    break;
                case 48:                                 //48 Mhz
                    T0CONbits.T0PS2=1;T0CONbits.T0PS1=1;T0CONbits.T0PS0 =1;
                    thigh=0x48;tlow=0xE5;
                    break;
            }
  
            break;
            //***************************************************************************
        case 2: //TIMER 1 msec
            T0CONbits.T08BIT=TIMER_0_LENGTH_16_BIT;
            T0CONbits.T0CS=0;   //TIMER MODE
            T0CONbits.PSA=1;

            switch(PIC_OSC_SPEED)
            {
                case 8:                                 //8 Mhz
                    thigh=0xF8;tlow=0x30;
                    break;
                case 16:                                 //16 Mhz
                    thigh=0xF0;tlow=0x60;
                    break;
                case 24:                                 //24 Mhz
                    thigh=0xE8;tlow=0x90;
                    break;
                case 48:                                 //48 Mhz
                    thigh=0xD1;tlow=0x20;
                    break;
            }

            break;
            //***************************************************************************
        case 3: //TIMER 1 usec
            T0CONbits.T08BIT=TIMER_0_LENGTH_16_BIT;
            T0CONbits.T0CS=0;   //TIMER MODE
            T0CONbits.PSA=1;

            switch(PIC_OSC_SPEED)
            {
                case 8:                                 //8 Mhz
                    thigh=0xFF;tlow=0xFE;
                    break;
                case 16:                                 //16 Mhz
                    thigh=0xFF;tlow=0xFC;
                    break;
                case 24:                                 //24 Mhz
                    thigh=0xFF;tlow=0xFA;
                    break;
                case 48:                                 //48 Mhz
                    thigh=0xFF;tlow=0xF4;
                    break;
            }

            break;
    }

    for(i=0;i<rounds;i++)   //do this routin: 'rounds' x 1 sec/1 msec/1 usec = time (in 1 sec/1 msec/1 usec)
    {
        TMR0H=thigh;
        TMR0L=tlow;
        TIMER_0_END=0;  //reset the flag (THIS FLUG ISN'T IN THE PIC!!! IT'S OUR FLAG!!!)
        INTCONbits.TMR0IF=0;
        T0CONbits.TMR0ON=TIMER_0_START;
        while(TIMER_0_END==0);  //wait here untill - 1 sec/1 msec/1 usec have passed
        //while(INTCONbits.TMR0IF==0);
        T0CONbits.TMR0ON=TIMER_0_STOP;
        INTCONbits.TMR0IF=0;
    }

    INTCONbits.TMR0IE=TIMER_0_INT_DISABLE;   //disable INT of TIMER_0
}


 