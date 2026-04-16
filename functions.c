
#include "main.h"

// Buffer to store raw RTC register values (hours, minutes, seconds)
unsigned char clock_reg[3];

// Formatted time string (HH:MM:SS)
unsigned char time[9];

// External global variables from main.c
extern unsigned char speed_value, gear, read_ind, write_ind, write_flag;

// Temporary variables for time
unsigned char seconds = 0, minutes = 0, hours = 0;


// Function to read speed using ADC
unsigned char read_speed()
{
    unsigned int val = read_adc(CHANNEL4); // Read ADC value
    return (val / 10.23); // Convert ADC value to speed (0?100 scale)
}


// Function to read time from RTC (DS1307)
void get_time(void)
{
    // Read hour, minute, second registers
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);

    // Check 12-hour or 24-hour format
    if (clock_reg[0] & 0x40)
    {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x01);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    }
    else
    {
        time[0] = '0' + ((clock_reg[0] >> 4) & 0x03);
        time[1] = '0' + (clock_reg[0] & 0x0F);
    }

    // Format HH:MM:SS
    time[2] = ':';
    time[3] = '0' + ((clock_reg[1] >> 4) & 0x0F);
    time[4] = '0' + (clock_reg[1] & 0x0F);
    time[5] = ':';
    time[6] = '0' + ((clock_reg[2] >> 4) & 0x0F);
    time[7] = '0' + (clock_reg[2] & 0x0F);
    time[8] = '\0';
}


// Display time on CLCD
void display_time(void)
{
    clcd_print(time, LINE2(8));
}


// Main menu function
void main_menu()
{
    unsigned char i = 0, count = 0;
    unsigned char cursor = 0;

    // Menu options
    unsigned char* menu[] = {"VIEW LOG","DOWNLOAD LOG", "SET TIME", "CLEAR LOG"};

    CLEAR_DISP_SCREEN;

    while(1)
    {   
        unsigned char key = read_matrix_keypad(EDGE);

        // Move down in menu
        if(key == SW1 && i < 2)
        {
            CLEAR_DISP_SCREEN;
            count++;
            if(count == 1)
            {
                cursor++;
            }
            else
            {
                i++;
            }     
        }

        // Move up in menu
        else if(key == SW2 && i > 0)
        {
            CLEAR_DISP_SCREEN;
            count--;
            if(count == 2)
            {
                cursor = 0;
            }
            else 
            {
                i--;
            }
        }

        // Exit menu
        else if(key == SW12)
        {
            return;
        }

        // Select menu option
        else if(key == SW11)     
        {
            if(count == 0)
            {
                CLEAR_DISP_SCREEN;
                clcd_print("VIEW LOG", LINE1(3));
                __delay_ms(500);
                read_data();
                CLEAR_DISP_SCREEN;
            }
            if(count == 1)
            {
                CLEAR_DISP_SCREEN;
                clcd_print("DOWNLOD", LINE1(3));
                __delay_ms(500);
                download_data();
                CLEAR_DISP_SCREEN;
            }
            if(count == 2)
            {
                CLEAR_DISP_SCREEN;
                clcd_print("SET TIME", LINE1(3));
                __delay_ms(500);
                set_time();
                CLEAR_DISP_SCREEN;
            }
            if(count == 3)
            {
                CLEAR_DISP_SCREEN;
                clcd_print("CLEAR LOG", LINE1(3));
                __delay_ms(500);
                clear_logs();
            }
        }

        // Display cursor
        if(cursor == 0)
        { 
            clcd_print("->", LINE1(0));
        }
        else
        {
            clcd_print("->", LINE2(0));
        }

        // Display menu options
        clcd_print(menu[i], LINE1(3));
        clcd_print(menu[i+1], LINE2(3));
    }  
}


// Collision detection function
void collision_function()
{
    CLEAR_DISP_SCREEN;
    clcd_print("COLLISION ", LINE1(3));
    clcd_print("DECTED", LINE2(4));

    // Wait until key press
    while(1)
    {
        unsigned char key = read_matrix_keypad(EDGE);
        if(key != ALL_RELEASED)
        {
            break;
        }
    }
}


// Save speed, gear and time into EEPROM
void save_data()
{
    write_external_eeprom(write_ind + SPEED_ADDR, speed_value);
    write_external_eeprom(write_ind + GEAR_ADDR, gear); 
    write_time_to_eeperom();
}


// Read stored logs and display
void read_data()
{
    CLEAR_DISP_SCREEN;
    unsigned char count = 0;

    // Initialize read index
    if(write_flag == 0)
    {
        read_ind = 0;   
    }
    else
    {
        read_ind = write_ind;
    }

    while(1)
    {
        unsigned char key = read_matrix_keypad(EDGE);

        // No logs condition
        if(write_flag == 0 && write_ind == 0)
        {
            clcd_print("NO LOGS TO", LINE1(3));
            clcd_print("DISPLAY", LINE2(5));
            __delay_ms(2000);
            return;
        }

        clcd_print("SN SP GR TIME", LINE1(0));

        // Next log
        if(key == SW1)
        {
            if((write_flag == 0) && ((read_ind + 5) < write_ind))
            {
                count++;
                read_ind = read_ind + 5;
            }
            else if(count < 9 && write_flag)
            {
                read_ind = read_ind + 5;
                count++;  
                if(read_ind >= 50)
                    read_ind = 0;
            }
        }

        // Previous log
        else if(key == SW2 && count > 0)
        {
            if(read_ind < 5)
                read_ind = 45;
            else
                read_ind = read_ind - 5;

            count--;    
        }

        // Exit
        else if(key == SW12)
        {
            return;
        }

        // Display current log
        read_and_print_line(read_ind, count);

        if(read_ind >= 50)
        {
            read_ind = 0;
        }
    }
}


// Print one log entry
void read_and_print_line(unsigned char addr, unsigned char count)
{
    char *str[] = {"01","02","03","04","05","06","07","08","09","10"};

    unsigned char re_speed1 = read_external_eeprom(addr + SPEED_ADDR);
    unsigned char re_gear1 = read_external_eeprom(addr + GEAR_ADDR); 

    // Convert speed to string
    unsigned char rec_spd1[4];
    rec_spd1[0] = (re_speed1/100)%10 + '0';
    rec_spd1[1] = (re_speed1/10)%10 + '0';
    rec_spd1[2] = (re_speed1)%10 + '0';
    rec_spd1[3] = '\0';

    // Read stored time
    unsigned char hr1 = read_external_eeprom(addr + EEPROM_HOURS_ADDR);
    unsigned char min1 = read_external_eeprom(addr + EEPROM_MIN_ADDR);
    unsigned char sec1 = read_external_eeprom(addr + EEPROM_SEC_ADDR);

    // Format time
    unsigned char recv_time[9];  
    recv_time[0] = (hr1/10) + '0';
    recv_time[1] = (hr1%10) + '0';
    recv_time[2] = ':';
    recv_time[3] = (min1/10) + '0';
    recv_time[4] = (min1%10) + '0';
    recv_time[5] = ':';
    recv_time[6] = (sec1/10) + '0';
    recv_time[7] = (sec1%10) + '0';
    recv_time[8] = '\0';

    // Display log
    clcd_print(str[count], LINE2(0));
    clcd_print(rec_spd1, LINE2(2));

    // Display gear
    if(re_gear1 == 0)
        clcd_putch('N', LINE2(6));
    else if(re_gear1 <= 5)
        clcd_putch(re_gear1 + '0', LINE2(6));
    else if(re_gear1 == 6)
        clcd_putch('R', LINE2(6));
    else
        clcd_putch(re_gear1, LINE2(6));

    clcd_print(recv_time, LINE2(8));
}


// Store RTC time into EEPROM
void write_time_to_eeperom()
{
    unsigned char hrs = ((((clock_reg[0] >> 4) & 0x03) *10 ) + (clock_reg[0] & 0X0F));
    unsigned char mins = (((clock_reg[1] >> 4) *10 ) + (clock_reg[1] & 0X0F));
    unsigned char sec = (((clock_reg[2] >> 4) *10 ) + (clock_reg[2] & 0X0F));

    write_external_eeprom(write_ind + EEPROM_HOURS_ADDR, hrs);
    write_external_eeprom(write_ind + EEPROM_MIN_ADDR, mins);
    write_external_eeprom(write_ind + EEPROM_SEC_ADDR, sec);   
}


// Clear logs
void clear_logs()
{
    CLEAR_DISP_SCREEN;
    write_flag = write_ind = 0;

    clcd_print("CLEARING", LINE1(3));
    clcd_print("THE LOGS", LINE2(3));  

    __delay_ms(2000);

    write_external_eeprom(WRITE_FLAG_ADDR, write_flag);
    write_external_eeprom(WRITE_IND_ADDR, write_ind);
}


// Set time using keypad
void set_time()
{
    CLEAR_DISP_SCREEN;

    unsigned char hours = 0, mins = 0, secs = 0;
    unsigned char field = 1, blink_flag = 0;
    unsigned long int delay = 0;

    clcd_print("HH:MM:SS", LINE1(3));

    while(1)
    {
        unsigned char key = read_matrix_keypad(EDGE);

        // Increment values
        if(key == SW1)
        {
            if(field == 1)
            {
                secs++;
                if(secs == 60)
                {
                    secs = 0;
                }
            }
            else if(field == 2)
            {
                mins++;
                if(mins == 60)
                {
                    mins = 0;
                }
            }
            else if(field == 3)
            {
                hours++;
                if(hours == 24)
                {
                    hours = 0;
                }
            }
        }

        // Decrement values
        else if(key == SW2)
        {
            if(field == 1)
            {
                secs--;
                if(secs == 255)
                {
                    secs = 59;
                }
            }
            else if(field == 2)
            {
                mins--;
                if(mins == 255)
                {
                    mins = 59;
                }
            }
            else if(field == 3)
            {
                hours--;
                if(hours == 255)
                {
                    hours = 23;
                }
            }
        }

        // Switch field
        else if(key == SW4)
        {
            field++;
            if(field == 4) field = 1;
        }

        // Save time
        else if(key == SW11)
        {
            CLEAR_DISP_SCREEN;

            unsigned char bcd_hours = ((hours/10 << 4) | hours%10);
            unsigned char bcd_mins = ((mins/10 << 4) | mins%10);
            unsigned char bcd_secs = ((secs/10 << 4) | secs%10);

            write_ds1307(HOUR_ADDR, bcd_hours);
            write_ds1307(MIN_ADDR, bcd_mins);
            write_ds1307(SEC_ADDR, bcd_secs);

            clcd_print("TIME SAVED!", LINE1(3));
            __delay_ms(2000);
            break;
        }

        // Blinking logic for selected field
        if(delay++ >= 500)
        {
            delay = 0;
            blink_flag = !blink_flag;
        }

        // Display time with blinking
        if(field == 3 && blink_flag)
            clcd_print("  ", LINE2(3));
        else
        {
            clcd_putch(hours/10 + '0', LINE2(3));
            clcd_putch(hours%10 + '0', LINE2(4));
        }

        clcd_putch(':', LINE2(5));

        if(field == 2 && blink_flag)
            clcd_print("  ", LINE2(6));
        else
        {
            clcd_putch(mins/10 + '0', LINE2(6));
            clcd_putch(mins%10 + '0', LINE2(7));
        }

        clcd_putch(':', LINE2(8));

        if(field == 1 && blink_flag)
            clcd_print("  ", LINE2(9));
        else
        {
            clcd_putch(secs/10 + '0', LINE2(9));
            clcd_putch(secs%10 + '0', LINE2(10));
        }
    }
}

// Function to send stored logs via UART (download feature)
void download_data()
{
    // Initialize read index based on circular buffer status
    if(write_flag == 0)
    {
        read_ind = 0; 
    }
    else
    {
        read_ind = write_ind ;
    }

    // Check if no logs are available
    if(write_flag == 0 && write_ind == 0)
    {
        putstr("NO LOGS TO PRINT"); // Send message via UART
        return;
    }

    // Serial numbers for logs
    unsigned char *arr[] = {"1 ","2 ","3 ","4 ","5 ","6 ","7 ","8 ","9 ","10"};
    unsigned char s_no = 0;

    // Print header
    putstr("S.NO    SPEED  GEAR    TIME\n\r ");

    // Loop through logs (max 10 records)
    for(int i = 0; i <= 9; i++)
    {
        // Stop condition when buffer not full
        if(write_flag == 0)
        {
            if((read_ind + 5) > write_ind)
            {
                break;
            }
        }

        // Print serial number
        putstr(arr[s_no]);
        s_no++;
        putstr("     ");

        // Read speed and gear from EEPROM
        unsigned char re_speed1 = read_external_eeprom(read_ind + SPEED_ADDR);
        unsigned char re_gear1  = read_external_eeprom(read_ind + GEAR_ADDR); 

        // Convert speed to string
        unsigned char rec_spd1[4];
        rec_spd1[0] = (re_speed1/100)%10 + '0';
        rec_spd1[1] = (re_speed1/10)%10 + '0';
        rec_spd1[2] = (re_speed1)%10 + '0';
        rec_spd1[3] = '\0';

        // Read time from EEPROM
        unsigned char hr1  = read_external_eeprom(read_ind + EEPROM_HOURS_ADDR);
        unsigned char min1 = read_external_eeprom(read_ind + EEPROM_MIN_ADDR);
        unsigned char sec1 = read_external_eeprom(read_ind + EEPROM_SEC_ADDR);

        // Convert time to string format
        unsigned char recv_time[9];  
        recv_time[0] = (hr1/10) + '0';
        recv_time[1] = (hr1%10) + '0';
        recv_time[2] = ':';
        recv_time[3] = (min1/10) + '0';
        recv_time[4] = (min1%10) + '0';
        recv_time[5] = ':';
        recv_time[6] = (sec1/10) + '0';
        recv_time[7] = (sec1%10) + '0';
        recv_time[8] = '\0';

        // Send speed
        putstr(rec_spd1);
        putstr("     ");

        // Send gear
        if(re_gear1 == 0)
        {
            putchar('N');    
        }
        else if(re_gear1 <= 5)
        {
            putchar(re_gear1 + '0');
        }
        else if(re_gear1 == 6)
        {
            putchar('R');
        }
        else 
        {
            putchar(re_gear1);
        }

        putstr("    ");

        // Send time
        putstr(recv_time); 
        putstr("\n\r ");  

        // Move to next record
        read_ind = read_ind + 5;

        // Circular buffer wrap
        if(read_ind >= 50)
        {
            read_ind = 0;
        }
    }   
}
