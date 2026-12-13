//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - PWM + TIMER_2*//////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define TIMER_2_START 1
#define TIMER_2_STOP 0
////////////
#define PWM_FOSC8MHZ_488p28HRZ 1
#define PWM_FOSC8MHZ_500HRZ 2
#define PWM_FOSC8MHZ_1KHRZ 3
#define PWM_FOSC8MHZ_2p5KHRZ 4
#define PWM_FOSC8MHZ_5KHRZ 5
///
#define PWM_FOSC16MHZ_976p56HRZ 1
#define PWM_FOSC16MHZ_1KHRZ 2
#define PWM_FOSC16MHZ_2p5KHRZ 3
#define PWM_FOSC16MHZ_5KHRZ 4
///
#define PWM_FOSC24MHZ_1p464KHRZ 1
#define PWM_FOSC24MHZ_1p5KHRZ 2
#define PWM_FOSC24MHZ_2p5KHRZ 3
#define PWM_FOSC24MHZ_5KHRZ 4
///
#define PWM_FOSC48MHZ_2p929KHRZ 1
#define PWM_FOSC48MHZ_3KHRZ 2
#define PWM_FOSC48MHZ_5KHRZ 3
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_PWM_WRITE(unsigned char freqency,unsigned char duty_cycle);
void PIC18F45K50_PWM_STOP(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_PWM_WRITE(unsigned char freqency,unsigned char duty_cycle)
{
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + DIGITAL IN 'PIC18F45K50_PORTS()'!!!
     */
    //******************************
    //WE USE CCP1 + TIMER_2
    //CCP1 PIN IS ON RC2
    //******************************
    switch(PIC_OSC_SPEED)
    {
        case 8: //8 Mhz
            switch(freqency)
            {
                case 1:                                         //488.28Hrz (min)
                    PR2=0b11111111;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 2:                                         //500Hrz
                    PR2=0b11111001;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 3:                                         //1KHrz
                    PR2=0b01111100;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 4:                                         //2.5KHrz
                    PR2=0b11000111;     T2CON=0b00000101;   CCP1CON=0b00111100;     break;
                case 5:                                         //5KHrz
                    PR2=0b00011000;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
            }
            break;
            //*********************************************************************************************
        case 16:                                 //16 Mhz
            switch(freqency)
            {
                case 1:                                         //976.56Hrz (min)
                    PR2=0b11111111;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 2:                                         //1KHrz
                    PR2=0b11111001;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 3:                                         //2.5KHrz
                    PR2=0b01100011;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 4:                                         //5KHrz
                    PR2=0b11000111;     T2CON=0b00000101;   CCP1CON=0b00111100;     break;
            }
            break;
            //*********************************************************************************************
        case 24:                                 //24 Mhz
            switch(freqency)
            {
                case 1:                                         //1.464KHrz (min)
                    PR2=0b11111111;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 2:                                         //1.5KHrz
                    PR2=0b11111001;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 3:                                         //2.5KHrz
                    PR2=0b10010101;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 4:                                         //5KHrz
                    PR2=0b01001010;     T2CON=0b00000111;   CCP1CON=0b00011100;     break;
            }
            break;
            //*********************************************************************************************
        case 48:                                 //48 Mhz
            switch(freqency)
            {
                case 1:                                         //2.929KHrz (min)
                    PR2=0b11111111;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 2:                                         //3KHrz
                    PR2=0b11111001;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
                case 3:                                         //5KHrz
                    PR2=0b10010101;     T2CON=0b00000111;   CCP1CON=0b00111100;     break;
            }
            break;
    }

    CCPR1L=duty_cycle;

    T2CONbits.TMR2ON=TIMER_2_START;  //enabale TIMER_2
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_PWM_STOP(void)
{
    CCP1CONbits.DC1B1=0;CCP1CONbits.DC1B1=0;
    CCPR1L=0x00;
    
    T2CONbits.TMR2ON=TIMER_2_STOP;  //disable TIMER_2
}

 