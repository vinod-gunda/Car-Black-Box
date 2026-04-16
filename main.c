/* 
 * File:   main.c
 * Author: ASUS
 *
 * Created on 7 April, 2026, 10:20 AM
 */

#include <xc.h>
#include "clcd.h"     // CLCD display functions
#include "i2c.h"      // I2C communication
#include "mkp.h"      // Matrix keypad
#include "uart.h"     // UART communication
#include "adc.h"      // ADC for speed input
#include "main.h"     // Project-specific definitions

// Global variables for speed, gear, buffers and EEPROM indexing
unsigned char speed_value = 0, gear = 0, speed_data[4], read_ind = 0, write_ind = 0, write_flag = 0;

// Initialization function for all peripherals
void init_config()
{
    init_clcd();            // Initialize CLCD
    init_uart();            // Initialize UART
    init_matrix_keypad();   // Initialize keypad
    init_adc();             // Initialize ADC
    init_i2c();             // Initialize I2C
    init_ds1307();          // Initialize RTC (DS1307)
}

void main() 
{
    init_config();  // Call all initializations

    // Check if EEPROM already contains valid stored data
    if(read_external_eeprom(STOREING_FLAG) == 0XBB)
    {
        write_flag = read_external_eeprom(WRITE_FLAG_ADDR); // Load write flag
        write_ind = read_external_eeprom(WRITE_IND_ADDR);   // Load write index
    }

    // Set storing flag to indicate EEPROM initialized
    write_external_eeprom(STOREING_FLAG ,0XBB);

    CLEAR_DISP_SCREEN; // Clear display

    // Gear display strings
    unsigned char *gear_arr[] = {"N","1","2","3","4","5","R"};

    while(1)
    { 
        // Display header
        clcd_print("SPD GER   TIME", LINE1(0));

        // Read speed from ADC
        speed_value = read_speed(); 

        // Read keypad input
        unsigned char key = read_matrix_keypad(EDGE);

        // Gear increment
        if(key == SW1 && gear < 6)
        {
            gear++;            // Increase gear
            save_data();       // Store data to EEPROM

            write_ind = write_ind + 5; // Move to next record

            // Circular buffer handling
            if(write_ind >= 50)
            {
                write_ind = 0;       // Reset index
                write_flag = 1;      // Indicate buffer full
                write_external_eeprom(WRITE_FLAG_ADDR, write_flag);
            }

            // Store updated index
            write_external_eeprom(WRITE_IND_ADDR, write_ind);
        }

        // Gear decrement
        else if (key == SW2 && gear > 0)
        {
            gear--;            // Decrease gear
            save_data();       // Store data

            write_ind = write_ind + 5; // Move index

            // Circular buffer handling
            if(write_ind >= 50)
            {
                write_ind = 0;
                write_flag = 1;
                write_external_eeprom(WRITE_FLAG_ADDR, write_flag);
            }

            // Store updated index
            write_external_eeprom(WRITE_IND_ADDR, write_ind);
        }

        // Collision event handling
        else if(key == SW3)
        {
            collision_function(); // Store emergency data
            CLEAR_DISP_SCREEN;
            gear = 0;             // Reset gear
        }

        // Open main menu
        else if(key == SW11)
        {
            main_menu();
            CLEAR_DISP_SCREEN;
        }

        // If gear is neutral, speed should be zero
        if(gear == 0)
        {
            speed_value = 0;
        }

        // Convert speed integer to string
        speed_data[0] = (speed_value/100)%10 + '0';
        speed_data[1] = (speed_value/10)%10 + '0';
        speed_data[2] = (speed_value)%10 + '0';
        speed_data[3] = '\0';

        // Display speed
        clcd_print(speed_data, LINE2(0));

        // Display gear
        clcd_print(gear_arr[gear], LINE2(5));   

        // Get time from RTC
        get_time();

        // Display time on CLCD
        display_time();
    }   

    return;
}
