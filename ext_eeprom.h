/* 
 * File:   ext_eeprom.h
 * Author: ASUS
 *
 * Created on 10 April, 2026, 10:02 AM
 */

#ifndef EXT_EEPROM_H
#define	EXT_EEPROM_H

#define SLAVE_READ_E		0xA1
#define SLAVE_WRITE_E		0xA0


void write_external_eeprom(unsigned char address1,  unsigned char data);
unsigned char read_external_eeprom(unsigned char address1);


#endif	/* EXT_EEPROM_H */

