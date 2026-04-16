# 🚗 Car Black Box (Event Data Recorder)

An Embedded Systems project that records and stores recent vehicle data such as speed, gear, and time for analysis, similar to a car black box.

🔧 Features
-
📊 Real-time logging of Speed, Gear, and Time

🕒 RTC (DS1307) integration using I2C

💾 Data storage using External EEPROM

🔁 Circular buffer to store only latest logs

📟 CLCD display with Keypad interface

📥 Download logs via UART

⚙️ Options: View Logs, Set Time, Clear Logs


🛠️ Tech Stack
-
Embedded C

PIC Microcontroller

I2C, UART Protocols

EEPROM & RTC Interfacing

📌 How It Works
-
Reads speed using ADC

Fetches time from RTC

Stores data in EEPROM

Displays logs on CLCD

Allows navigation using keypad

🎯 Learning Outcomes
-
Hands-on experience with I2C & UART

RTC and EEPROM interfacing

Circular buffer implementation

Real-time embedded system design


🚀 Future Improvements
-
CAN protocol integration

SD card storage

GUI-based data visualization
