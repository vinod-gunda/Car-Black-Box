/* 
 * File:   mkp.h
 * Author: ASUS
 *
 * Created on 7 April, 2026, 10:24 AM
 */

#ifndef MKP_H
#define	MKP_H

void init_matrix_keypad(void);
unsigned char read_matrix_keypad(unsigned char trigger);

unsigned char scan_key(void);

#define LEVEL 0
#define EDGE 1
#define ROW1 RB5
#define ROW2 RB6
#define ROW3 RB7

#define COL1 RB1
#define COL2 RB2
#define COL3 RB3
#define COL4 RB4

#define _XTAL_FREQ                  20000000

#define SW1 1
#define SW2 2
#define SW3 3
#define SW4 4
#define SW5 5
#define SW6 6
#define SW7 7
#define SW8 8
#define SW9 9
#define SW10 10
#define SW11 11
#define SW12 12

#define ALL_RELEASED 0XFF

#endif	/* MKP_H */

