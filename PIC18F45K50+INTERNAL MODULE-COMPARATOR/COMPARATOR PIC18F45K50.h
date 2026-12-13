//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - COMPARATOR*////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define COMPARATOR_ENABLE 1
#define COMPARATOR_DISABLE 0
////////////////////
#define COMPARATOR_OUTPUT_ENABLE 1
#define COMPARATOR_OUTPUT_DISABLE 0
#define COMPARATOR_OUTPUT_INVERT 1
#define COMPARATOR_OUTPUT_NON_INVERT 0
////////////////////
#define COMPARATOR_SPEED_NORMAL 1
#define COMPARATOR_SPEED_SLOW 0
////////////////////
#define COMPARATOR_CIminus_ON_RA0 1
#define COMPARATOR_CIminus_ON_RA1 2
#define COMPARATOR_CIminus_ON_RB3 3
#define COMPARATOR_CIminus_ON_RB1 4
/*
 * V+   <   V-      => '0'
 * V+   >   V-      => '1'
 */
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_COMPARATOR_INITIAL(unsigned char c1_device,unsigned char c2_device);
/*
 * THERE ARE 2 OPTIONS FOR READING:
 * 1)   USE THE 2 FUNCTIONS AHEAD (DISABLE INTERRUPTS IN THE INITIAL FUNCTION!)
 * 2)   USE INTERRUPTS
 */
unsigned char PIC18F45K50_COMPARATOR_1_READ(void);
unsigned char PIC18F45K50_COMPARATOR_2_READ(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void PIC18F45K50_COMPARATOR_INITIAL(unsigned char c1_device,unsigned char c2_device)
{
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + DIGITAL/ANALOG IN 'PIC18F45K50_PORTS()'!!!
     */
    /////////////////////
    /*
     * COMPARATOR_1:
     * IN+  =>  C1IN+   => RA3
     * IN-  => (choose 1 from 4): C12IN0-   RA0
     *                                                   C12IN1-   RA1
     *                                                   C12IN2-   RB3
     *                                                   C12IN3-   RB1
     * OUT  =>  C1OUT   =>  RA4
     *
     * COMPARATOR_2:
     * IN+  =>  C2IN+   => RA2
     * IN-  => (choose 1 from 4): C12IN0-   RA0
     *                                                   C12IN1-   RA1
     *                                                   C12IN2-   RB3
     *                                                   C12IN3-   RB1
     * OUT  =>  C2OUT   =>  RA5
     */
    /////////////////////////////COMPARATOR_1
    CM1CON0bits.C1OE=COMPARATOR_OUTPUT_ENABLE;
    CM1CON0bits.C1POL=COMPARATOR_OUTPUT_NON_INVERT;
    CM1CON0bits.C1SP=COMPARATOR_SPEED_NORMAL;
    CM1CON0bits.C1R=0;  //C1IN+     is on RA3
    
    switch(c1_device)
    {
        case 1:    CM1CON0bits.C1CH1=0;CM1CON0bits.C1CH1=0;    break;   //C12IN0-   (RA0)
        case 2:    CM1CON0bits.C1CH1=0;CM1CON0bits.C1CH1=1;    break;   //C12IN1-   (RA1)
        case 3:    CM1CON0bits.C1CH1=1;CM1CON0bits.C1CH1=0;    break;   //C12IN2-   (RB3)
        case 4:    CM1CON0bits.C1CH1=1;CM1CON0bits.C1CH1=1;    break;   //C12IN3-   (RB1)
    }

    CM2CON1bits.C1SYNC=0;   //asynchronous

    CM1CON0bits.C1ON=COMPARATOR_ENABLE;

    
    /////////////////////////////COMPARATOR_2
    CM2CON0bits.C2OE=COMPARATOR_OUTPUT_ENABLE;
    CM2CON0bits.C2POL=COMPARATOR_OUTPUT_NON_INVERT;
    CM2CON0bits.C2SP=COMPARATOR_SPEED_NORMAL;
    CM2CON0bits.C2R=0;  //C2IN+     is on RA2
    
    switch(c2_device)
    {
        case 1:    CM2CON0bits.C2CH1=0;CM2CON0bits.C2CH1=0;    break;   //C12IN0-   (RA0)
        case 2:    CM2CON0bits.C2CH1=0;CM2CON0bits.C2CH1=1;    break;   //C12IN1-   (RA1)
        case 3:    CM2CON0bits.C2CH1=1;CM2CON0bits.C2CH1=0;    break;   //C12IN2-   (RB3)
        case 4:    CM2CON0bits.C2CH1=1;CM2CON0bits.C2CH1=1;    break;   //C12IN3-   (RB1)
    }

    CM2CON1bits.C2SYNC=0;   //asynchronous

    CM2CON0bits.C2ON=COMPARATOR_DISABLE;


    ////////////////////////WHEN USING INTERRUPTS:
    PIR2bits.C1IF=0;    //reset c1 flag
    PIE2bits.CM1IE=0;   //enable c1 flag
    ///////
    PIR2bits.C2IF=0;    //reset c2 flag
    PIE2bits.CM2IE=0;   //enable c2 flag
    ///////
    //INTCONbits.GIE=1;   //enable all interrupts+high priority
    //INTCONbits.PEIE=1;  //enable all peripherals interrupts+low priority
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char PIC18F45K50_COMPARATOR_1_READ(void)
{
    unsigned char c_value;

    c_value=CM1CON0bits.C1OUT;  //normal value

    return c_value;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL USFULL REGISTERS IN PIC16F1827*/////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char PIC18F45K50_COMPARATOR_2_READ(void)
{
    unsigned char c_value;
    
    c_value=CM2CON0bits.C2OUT;  //normal value

    return c_value;
}