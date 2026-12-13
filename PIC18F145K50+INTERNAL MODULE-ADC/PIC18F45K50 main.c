//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*USFULL LIBRARIES*//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <xc.h>
#include "CONFIGURATION PIC18F45K50.h"
//#include "INTERNAL EEPROM PIC18F45K50.h"
//#include "INTERRUPTS PIC18F45K50.h"
//#include "LCD 1602.h"
//#include "PWM PIC18F45K50.h"
//#include "SPI COMMUNICATION PIC18F45K50.h"
//#include "ADC MCP3202.h"
//#include "DAC MCP4922.h"
//#include "I2C COMMUNICATION PIC18F45K50.h"
//#include "EEPROM 24LC512.h"
//#include "PORT MCP23017.h"
//#include "UART COMMUNICATION PIC18F45K50.h"
//#include <stdio.h>
#include "INTERNAL ADC PIC18F45K50.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*MAIN PROGRAM*//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void main()
{
    unsigned int x,i;

    PIC18F45K50_INITIAL();

    PIC18F45K50_INTERNAL_ADC_INITIAL();

    while(1)
    {
        P_RA0=1;

        if(P_RD0==1)
        {
            P_RA0=0;
            __delay_ms(10);
            while(P_RD3==0)
            {
        x=PIC18F45K50_INTERNAL_ADC_READ(INTERNAL_ADC_DEVICE_ON_RA1);

        if(x<201){for(i=0;i<10;i++){P_RB0=1;__delay_ms(10);P_RB0=0;__delay_ms(10);}}
        else{if(x>200 && x<401){for(i=0;i<10;i++){P_RB1=1;__delay_ms(10);P_RB1=0;__delay_ms(10);}}
			else{if(x>400 && x<601){for(i=0;i<10;i++){P_RB2=1;__delay_ms(10);P_RB2=0;__delay_ms(10);}}
				else{if(x>600 && x<801){for(i=0;i<10;i++){P_RB3=1;__delay_ms(10);P_RB3=0;__delay_ms(10);}}
					else{if(x>800 && x<1001){for(i=0;i<10;i++){P_RB4=1;__delay_ms(10);P_RB4=0;__delay_ms(10);}}
						else{if(x>1000){for(i=0;i<10;i++){P_RB5=1;__delay_ms(10);P_RB5=0;__delay_ms(10);}}}}}}}
            }
        }
        P_RA0=1;
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(P_RD1==1)
        {
            __delay_ms(10);
            while(P_RD3==0)
            {
        x=PIC18F45K50_INTERNAL_ADC_READ(INTERNAL_ADC_DEVICE_ON_RA2);

        if(x<201){for(i=0;i<10;i++){P_RB0=1;__delay_ms(10);P_RB0=0;__delay_ms(10);}}
        else{if(x>200 && x<401){for(i=0;i<10;i++){P_RB1=1;__delay_ms(10);P_RB1=0;__delay_ms(10);}}
			else{if(x>400 && x<601){for(i=0;i<10;i++){P_RB2=1;__delay_ms(10);P_RB2=0;__delay_ms(10);}}
				else{if(x>600 && x<801){for(i=0;i<10;i++){P_RB3=1;__delay_ms(10);P_RB3=0;__delay_ms(10);}}
					else{if(x>800 && x<1001){for(i=0;i<10;i++){P_RB4=1;__delay_ms(10);P_RB4=0;__delay_ms(10);}}
						else{if(x>1000){for(i=0;i<10;i++){P_RB5=1;__delay_ms(10);P_RB5=0;__delay_ms(10);}}}}}}}
            }
        }
        P_RA0=1; 
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
        if(P_RD2==1)
        {
            __delay_ms(10);
            while(P_RD3==0)
            {
        x=PIC18F45K50_INTERNAL_ADC_READ(INTERNAL_ADC_DEVICE_ON_RA3);

        if(x<201){for(i=0;i<10;i++){P_RB0=1;__delay_ms(10);P_RB0=0;__delay_ms(10);}}
        else{if(x>200 && x<401){for(i=0;i<10;i++){P_RB1=1;__delay_ms(10);P_RB1=0;__delay_ms(10);}}
			else{if(x>400 && x<601){for(i=0;i<10;i++){P_RB2=1;__delay_ms(10);P_RB2=0;__delay_ms(10);}}
				else{if(x>600 && x<801){for(i=0;i<10;i++){P_RB3=1;__delay_ms(10);P_RB3=0;__delay_ms(10);}}
					else{if(x>800 && x<1001){for(i=0;i<10;i++){P_RB4=1;__delay_ms(10);P_RB4=0;__delay_ms(10);}}
						else{if(x>1000){for(i=0;i<10;i++){P_RB5=1;__delay_ms(10);P_RB5=0;__delay_ms(10);}}}}}}}
            }
        }        
        P_RA0=1; 
    }
}
