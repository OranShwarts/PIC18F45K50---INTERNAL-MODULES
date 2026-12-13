//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//* (c) ORAN SHWARTS */////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  PIC18F45K50   - UART COMMUNICATION*/////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////////*  MASTER / SLAVE *//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define UART_SPEED_1200BPS         1
#define UART_SPEED_2400BPS         2
#define UART_SPEED_9600BPS         3
#define UART_SPEED_19200BPS        4
#define UART_SPEED_57600BPS        5
#define UART_SPEED_115200BPS      6
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*///////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//!!! ALL THE FUNCTIONS ARE RIGHT FOR MASTER AND SLAVE!!!
void UART_INITIAL(unsigned char slew_rate);
unsigned char UART_TX_EMPTY();
unsigned char UART_DATA_READY();
////////////////    FUNCTIONS FOR READING/WRITING BYTE/TEXT WITH UNLIMITED TIME
void UART_WRITE(unsigned char data);
void UART_WRITE_TEXT(unsigned char *text);
unsigned char UART_READ();
void UART_READ_TEXT(unsigned char *Output, unsigned int length);
////////////////    FUNCTIONS FOR READING BYTE/TEXT WITH LIMITED TIME
unsigned char UART_SPECIAL_READ();
unsigned char UART_SPECIAL_READ_TEXT(char *Output, unsigned int length);
////////////////    FUNCTIONS FOR 'PRINTF'
void putch(unsigned char byte);
unsigned char peekch();
unsigned char getch();
unsigned char getche(void);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL THE UART*/////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UART_INITIAL(unsigned char slew_rate)
{
    /*
     * DON'T FORGET TO CHANGE THE DIRECTION + DIGITAL IN 'PIC18F45K50_PORTS()'!!!
     */
    //****************************
    //  TX - RC6
    //  RX - RC7
    //****************************
    TRISCbits.TRISC6=1;					//choose RC6 to act as UART behave: TX
    TRISCbits.TRISC7=1;					//choose RC7 to act as UART behave: RX

    /////////////////////////UART CONFIGURATION:
    TXSTAbits.TXEN=1;			//enable transmiter
    RCSTAbits.CREN=1;			//enable reciever

    switch(PIC_OSC_SPEED)
    {
        case 8:                                   //8 Mhz
            switch(slew_rate)
            {
                case 1:     //1200BPS
                    TXSTAbits.BRGH=0;SPBRG=103;break;
                //*************************
                case 2:     //2400BPS
                    TXSTAbits.BRGH=0;SPBRG=51;break;
                //*************************
                case 3:     //9600BPS
                    TXSTAbits.BRGH=0;SPBRG=12;break;
                //*************************
                case 4:     //19200BPS
                    TXSTAbits.BRGH=1;SPBRG=25;break;
            }

            break;
            //*********************************************************************************************
        case 16:                                 //16 Mhz
            switch(slew_rate)
            {
                //*************************
                case 1:     //1200BPS
                    TXSTAbits.BRGH=0;SPBRG=207;break;
                //*************************
                case 2:     //2400BPS
                    TXSTAbits.BRGH=0;SPBRG=103;break;
                //*************************
                case 3:     //9600BPS
                    TXSTAbits.BRGH=0;SPBRG=25;break;
                //*************************
                case 4:     //19200BPS
                    TXSTAbits.BRGH=0;SPBRG=12;break;
            }

            break;
            //*********************************************************************************************
        case 24:                                 //24 Mhz
            switch(slew_rate)
            {
                case 2:     //2400BPS
                    TXSTAbits.BRGH=0;SPBRG=155;break;
                //*************************
                case 3:     //9600BPS
                    TXSTAbits.BRGH=0;SPBRG=38;break;
                //*************************
                case 4:     //19200BPS
                    TXSTAbits.BRGH=1;SPBRG=77;break;
                //*************************
                case 5:     //57600BPS
                    TXSTAbits.BRGH=1;SPBRG=25;break;
                //*************************
                case 6:     //115200BPS
                    TXSTAbits.BRGH=1;SPBRG=12;break;
            }

            break;
            //*********************************************************************************************
        case 48:                                 //48 Mhz
            switch(slew_rate)
            {
                case 3:     //9600BPS
                    TXSTAbits.BRGH=0;SPBRG=77;break;
                //*************************
                case 4:     //19200BPS
                    TXSTAbits.BRGH=0;SPBRG=38;break;
                //*************************
                case 5:     //57600BPS
                    TXSTAbits.BRGH=0;SPBRG=12;break;
                //*************************
                case 6:     //115200BPS
                    TXSTAbits.BRGH=1;SPBRG=25;break;
            }

            break;
    }

	PIE1bits.RCIE=1;						//enable UART receive interrupt
	RCSTAbits.SPEN=1;						//enable UART
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - CHECK IF TRANSMITED COMPLETE*//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char UART_TX_EMPTY()
{
    return TRMT;								//TRMT is the flag for transmiting, when '1' - complete, when '0' - in process
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - CHECK IF DATA RECIEVED*////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char UART_DATA_READY()
{
    return RCIF;								//RCIF is the flag for recieving, when '1' - complete, when '0' - in process
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - TRANSMIT CHAR*/////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UART_WRITE(unsigned char data)
{
  while(!TRMT);								//check if transmiter in process-if TRMT='0'
  TXREG = data;;							//transmit the char through TXREG register
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - TRANSMIT STRING*///////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UART_WRITE_TEXT(unsigned char *text)
{
  int i;
  for(i=0;text[i]!='\0';i++)				//does this routin until the string ends
	  UART_WRITE(text[i]);					//every time in the routin: check TRMT flag and transmit through TXREG register
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - RECIEVE CHAR*//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char UART_READ()
{
  while(!RCIF);								//check if reciever in process-if RCIF='0'
  return RCREG;								//bring the char through RCREG register
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - RECIEVE STRING*////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UART_READ_TEXT(unsigned char *Output, unsigned int length)
{
	int i;
	for(int i=0;i<length;i++)				//does this routin until the string ends
		Output[i] = UART_READ();			//every time in the routin: check RCIF flag and recieve, then keep in correct byte
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - SPECIAL - RECIEVE CHAR*////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char UART_SPECIAL_READ()							//this function read one byte as "UART_READ()"
{
	unsigned int i=0;
	unsigned char keep;

  	while(RCIF==0 && i<10000)						//check if reciever in process-if RCIF='0' + IF THERE ISN'T DATA
	{
		i++;
	}

	if(i==10000)
	{
		keep='#';
		return keep;								//bring the end sign '#'
	}
	else
	{
  		return RCREG;								//bring the data through RCREG register
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*UART - SPECIAL - RECIEVE STRING*//////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
unsigned char UART_SPECIAL_READ_TEXT(unsigned char *Output, unsigned int length)
{
	unsigned char i,num,flag=0;

	for(i=0;i<length && flag==0;i++)		//does this routin until the string ends (length=19),flag=end of data
	{
		Output[i] = UART_SPECIAL_READ();	//every time in the routin: check RCIF flag and recieve, then keep in correct byte

		if(Output[i]=='#')
		{
			flag=1;
		}
	}

	i--;
	num=i;										//'num' is the number of bytes to print on the LCD

	return num;
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS FOR 'PRINTF'*///////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void putch(unsigned char byte)
{
	while(!TXIF)							//set when register is empty
	{
		continue;
	}
	TXREG=byte;
}

unsigned char peekch()
{
	if (RCIF)
	{
		return RCREG;
	}
	return 0;
}

unsigned char getch()
{
	while(!RCIF)							//set when register is not empty
		continue;
	return RCREG;
}

unsigned char getche(void)
{
	unsigned char c;
	putch(c = getch());
	return c;
}
