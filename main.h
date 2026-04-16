/* 
 * File:   main.h
 * Author: ASUS
 *
 * Created on 9 April, 2026, 12:01 PM
 */


#ifndef MAIN_H
#define	MAIN_H

#include "adc.h"        // ADC for reading speed input
#include "clcd.h"       // CLCD display functions
#include "i2c.h"        // I2C communication
#include "mkp.h"        // Matrix keypad interface
#include "uart.h"       // UART communication
#include "ds1307.h"     // RTC (DS1307) functions
#include "ext_eeprom.h" // External EEPROM functions
#include <xc.h>         // PIC microcontroller header


// EEPROM memory mapping for storing one record (5 bytes)
#define SPEED_ADDR 0            // Speed stored at offset 0
#define GEAR_ADDR 1             // Gear stored at offset 1
#define EEPROM_HOURS_ADDR 2     // Hours stored at offset 2
#define EEPROM_MIN_ADDR 3       // Minutes stored at offset 3
#define EEPROM_SEC_ADDR 4       // Seconds stored at offset 4

// EEPROM locations for system control variables
#define WRITE_FLAG_ADDR 100     // Indicates buffer full (circular queue flag)
#define WRITE_IND_ADDR 101      // Current write index in EEPROM
#define STOREING_FLAG 102       // Flag to check if EEPROM is initialized


// Function prototypes

unsigned char read_speed();     // Reads speed value using ADC
void get_time(void);            // Reads time from RTC
void display_time(void);        // Displays time on CLCD
void main_menu();               // Displays and handles main menu
void collision_function();      // Handles collision event logging
void save_data();               // Saves speed, gear, time to EEPROM
void read_data();               // Reads and displays stored logs
void download_data();           // Sends logs via UART
void write_time_to_eeperom();   // Writes updated time to RTC
void clear_logs();              // Clears stored EEPROM logs
void set_time();                // Sets time using keypad

// Display helper functions
void read_and_print_line1(unsigned char addr); // Print log on line 1
void read_and_print_line(unsigned char addr, unsigned char count); // Generic print
void read_and_print_line2(unsigned char addr); // Print log on line 2

#endif	/* MAIN_H */