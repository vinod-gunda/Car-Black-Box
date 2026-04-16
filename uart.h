/* 
 * File:   uart.h
 * Author: ASUS
 *
 * Created on 7 April, 2026, 10:24 AM
 */

#ifndef UART_H
#define	UART_H

void init_uart();

void putchar(unsigned char ch);

void putstr(unsigned char *data);

unsigned char getch(void);


#endif	/* UART_H */

