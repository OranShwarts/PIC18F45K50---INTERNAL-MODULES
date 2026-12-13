//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - INTERNAL ADC*/////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////PORT A
#define INTERNAL_ADC_DEVICE_ON_RA0  1          //AN0
#define INTERNAL_ADC_DEVICE_ON_RA1  2          //AN1
#define INTERNAL_ADC_DEVICE_ON_RA2  3          //AN2
#define INTERNAL_ADC_DEVICE_ON_RA3  4          //AN3
#define INTERNAL_ADC_DEVICE_ON_RA5  5          //AN4
///////////////////////PORT B
#define INTERNAL_ADC_DEVICE_ON_RB0  6          //AN12
#define INTERNAL_ADC_DEVICE_ON_RB1  7          //AN10
#define INTERNAL_ADC_DEVICE_ON_RB2  8          //AN8
#define INTERNAL_ADC_DEVICE_ON_RB3  9          //AN9
#define INTERNAL_ADC_DEVICE_ON_RB4  10          //AN11
#define INTERNAL_ADC_DEVICE_ON_RB5  11          //AN13
///////////////////////PORT C
#define INTERNAL_ADC_DEVICE_ON_RC2  12          //AN14
#define INTERNAL_ADC_DEVICE_ON_RC6  13          //AN18
#define INTERNAL_ADC_DEVICE_ON_RC7  14          //AN19
///////////////////////PORT D
#define INTERNAL_ADC_DEVICE_ON_RD0  15          //AN20
#define INTERNAL_ADC_DEVICE_ON_RD1  16          //AN21
#define INTERNAL_ADC_DEVICE_ON_RD2  17          //AN22
#define INTERNAL_ADC_DEVICE_ON_RD3  18          //AN23
#define INTERNAL_ADC_DEVICE_ON_RD4  19          //AN24
#define INTERNAL_ADC_DEVICE_ON_RD5  20          //AN25
#define INTERNAL_ADC_DEVICE_ON_RD6  21          //AN26
#define INTERNAL_ADC_DEVICE_ON_RD7  22          //AN27
///////////////////////PORT E
#define INTERNAL_ADC_DEVICE_ON_RE0  23          //AN5
#define INTERNAL_ADC_DEVICE_ON_RE1  24          //AN6
#define INTERNAL_ADC_DEVICE_ON_RE2  25          //AN7
//////////////////////////////////////////
#define INTERNAL_ADC_ENABLE     1
#define INTERNAL_ADC_DISABLE  0
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_INTERNAL_ADC_INITIAL(void);
unsigned int PIC18F45K50_INTERNAL_ADC_READ(unsigned char device);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_INTERNAL_ADC_INITIAL(void)
{
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + ANALOG IN 'PIC18F45K50_PORTS()'!!!
     */
    ADCON1bits.PVCFG1=0;    ADCON1bits.PVCFG0=0;        //VREF+ => VDD
    ADCON1bits.NVCFG1=0;    ADCON1bits.NVCFG0=0;        //VREF-  => VSS

    ADCON2bits.ADFM=1;      //(000000?? ????????) => to the right

    switch(PIC_OSC_SPEED)   //adc convert speed
    {
        case 8:                                   //8 Mhz
            ADCON2bits.ADCS2=0;ADCON2bits.ADCS1=0;ADCON2bits.ADCS0=0;   //Fosc/16
            /*
             * THE OPTIONS FOR 8Mhz:
             * Fosc/8         (8Mhz/8=1Mhz      =>  1/1Mhz=1usec)
             * Fosc/16       (8Mhz/16                 =>                2usec)  < BEST!!!
             * Fosc/32       (8Mhz/32                 =>                4usec)
             * Fosc/64       (8Mhz/64                 =>                8usec)
             */
            break;
            //*********************************************************************************************
        case 16:                                 //16 Mhz
            ADCON2bits.ADCS2=0;ADCON2bits.ADCS1=0;ADCON2bits.ADCS0=0;   //Fosc/32
            /*
             * THE OPTIONS FOR 16Mhz:
             * Fosc/16       (16Mhz/16                 =>                1usec)
             * Fosc/32       (16Mhz/32                 =>                2usec)  < BEST!!!
             * Fosc/64       (16Mhz/64                 =>                4usec)
             */
            break;
            //*********************************************************************************************
        case 24:                                 //24 Mhz
            ADCON2bits.ADCS2=0;ADCON2bits.ADCS1=0;ADCON2bits.ADCS0=0;   //Fosc/64
            /*
             * THE OPTIONS FOR 24Mhz:
             * Fosc/32       (24Mhz/32                 =>                1.3usec)
             * Fosc/64       (24Mhz/64                 =>                2.6usec)  < BEST!!!
             */
            break;
            //*********************************************************************************************
        case 48:                                 //48 Mhz
            ADCON2bits.ADCS2=1;ADCON2bits.ADCS1=1;ADCON2bits.ADCS0=1;   //FRC
            /*
             * THE OPTIONS FOR 48Mhz:
             * FRC      =>      1-4usec
             */
            break;
    }
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned int PIC18F45K50_INTERNAL_ADC_READ(unsigned char device)
{
    unsigned int sum;

    switch(device)  //select the pin to read from
    {
            ///////////////////////////PORT A
        case 1:     //RA0
            ADCON0bits.CHS=0b00000000;break;
        case 2:     //RA1
            ADCON0bits.CHS=0b00000001;break;
        case 3:     //RA2
            ADCON0bits.CHS=0b00000010;break;
        case 4:     //RA3
            ADCON0bits.CHS=0b00000011;break;
        case 5:     //RA5
            ADCON0bits.CHS=0b00000100;break;
            ///////////////////////////PORT B
        case 6:     //RB0
            ADCON0bits.CHS=0b00001100;break;
        case 7:     //RB1
            ADCON0bits.CHS=0b00001010;break;
        case 8:     //RB2
            ADCON0bits.CHS=0b00001000;break;
        case 9:     //RB3
            ADCON0bits.CHS=0b00001001;break;
        case 10:     //RB4
            ADCON0bits.CHS=0b00001011;break;
        case 11:     //RB5
            ADCON0bits.CHS=0b00001101;break;
            ///////////////////////////PORT C
        case 12:     //RC2
            ADCON0bits.CHS=0b00001110;break;
        case 13:     //RC6
            ADCON0bits.CHS=0b00010010;break;
        case 14:     //RC7
            ADCON0bits.CHS=0b00010011;break;
            ///////////////////////////PORT D
        case 15:     //RD0
            ADCON0bits.CHS=0b00010100;break;
        case 16:     //RD1
            ADCON0bits.CHS=0b00010101;break;
        case 17:     //RD2
            ADCON0bits.CHS=0b00010110;break;
        case 18:     //RD3
            ADCON0bits.CHS=0b00010111;break;
        case 19:     //RD4
            ADCON0bits.CHS=0b00011000;break;
        case 20:     //RD5
            ADCON0bits.CHS=0b00011001;break;
        case 21:     //RD6
            ADCON0bits.CHS=0b00011010;break;
        case 22:     //RD7
            ADCON0bits.CHS=0b00011011;break;
            ///////////////////////////PORT E
        case 23:     //RE0
            ADCON0bits.CHS=0b00000101;break;
        case 24:     //RE1
            ADCON0bits.CHS=0b00000110;break;
        case 25:     //RE2
            ADCON0bits.CHS=0b00000111;break;
    }

    ADCON0bits.ADON=INTERNAL_ADC_ENABLE;
    
    ADRESH=0x00;
    ADRESL=0x00;

    __delay_ms(2); 				//Acquisition time to charge hold capacitor

    ADCON0bits.GO_nDONE=1; 			    //Initializes A/D Conversion (start)

    while(ADCON0bits.GO_nDONE); 			//Wait for A/D Conversion to complete

    sum=((ADRESH<<8)+ADRESL);	//(000000?? ????????)=> 10 bits/16 bits => 2^10=1024 => 0-1023

    return sum;  				//Returns Result    
}