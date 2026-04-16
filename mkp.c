#include <xc.h>
#include "mkp.h"

void init_matrix_keypad(void)
{
    RBPU = 0; // To enable pull up in PORTB
    
    TRISB = ((TRISB & 0X1F) | 0X0E) ;
}

unsigned char scan_key(void)
{
    ROW1 = 0;                                           
    ROW2 = ROW3 = 1;
    if(COL1 == 0)
    {
        return SW1;
    }
    else if(COL2 == 0)
    {
        return SW4;
    }
    else if(COL3 == 0)
    {
        return SW7;
    }
    else if(COL4 == 0)
    {
        return SW10;
    }
    
    ROW2 = 0;
    ROW1 = ROW3 = 1;
    if(COL1 == 0)
    {
        return SW2;
    }
    else if(COL2 == 0)
    {
        return SW5;
    }
    else if(COL3 == 0)
    {
        return SW8;
    }
    else if(COL4 == 0)
    {
        return SW11;
    }
    
    ROW3 = 0;
    ROW2 = ROW1 = 1;
    if(COL1 == 0)
    {
        return SW3;
    }
    else if(COL2 == 0)
    {
        return SW6;
    }
    else if(COL3 == 0)
    {
        return SW9;
    }
    else if(COL4 == 0)
    {
        return SW12;
    }
    
    return ALL_RELEASED;
    
}

unsigned char read_matrix_keypad(unsigned char trigger)
{
    static int once = 1;
    if(trigger == LEVEL)
    {
        return scan_key();
    }
    else if(trigger == EDGE)
    {
        unsigned char key = scan_key();
        if((key != ALL_RELEASED) && (once == 1))
        {
            once = 0;
            __delay_ms(20);
//            __delay_ms(20);
            return key;
        }
        else if(key == ALL_RELEASED)
        {
            once = 1;
        }
        
    }
    return ALL_RELEASED;
}