#include <xc.h>
#include "uart.h"

void init_uart()
{
    
    TRISC6 = 0; // FOR TRASMITER
    TRISC7 = 1; // FOR RECEIVER
    
    // TRANSMITTER
    
    TXEN = 1; // TREANSMIT ENABLE
    
    SYNC = 0; // FOR ASYNCHRONOUS
    
    BRGH = 1; // HIGH BAUD RATE
    
    // RECEIVER 
    
    SPEN = 1; // SERIAL PORT ENABLE
    
    CREN = 1; // CONTINUOUS RECEIVER ENABLE
    
    // BAUDCON 
    
    ABDEN = 0; // AUTO BAUD RATE DISABLE
    
    WUE = 0; // WAKE UP ENABLE DIABLE
    
    BRG16 = 0; // 8 - BIT BAUD RATE 
    
    SPBRG = 129; // 9600 BAUD RATE....
        
}

void putchar(unsigned char ch)
{
    while(!TXIF); // Checking Buffer is empty or not....
        
    TXREG = ch; // updating Buffer with Character 
}

void putstr(unsigned char *data)
{
    while(*data != '\0')
    {
        putchar(*data);
        data++;
    }
}


unsigned char getch(void)
{
    while(!RCIF);
    
    return RCREG;
}
