
/*
 * Project: Battery Level Indicator Using LCD
 * Author: Abhinaya
 *
 * LCD Connections:
 *      RS  - RC3
 *      EN  - RC0
 *      D0-D7 - PORTD
 *      RW  - GND
 *
 * Push Button Connections:
 *      RB7 - Reset voltage
 *      RB6 - Decrease voltage
 *      RB5 - Increase voltage
 *      RB4 - Display battery information
 *
 * Voltage Range:
 *      Minimum - 15.5 V
 *      Maximum - 22.5 V
 */


// PIC16F877A Configuration Bit Settings

#pragma config FOSC = EXTRC     // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)


#include <xc.h>

#define _XTAL_FREQ 6000000

void LCD_Enable(void);
void LCD_Command(unsigned char command);
void LCD_Data(unsigned char data);
void LCD_Print(const char *text);
void LCD_init(void);
void output(void);
void status(void);
void display_header(void);
void wait_release(void);
void scan(void);

// Voltage Limits
#define MIN_VOLTAGE 15
#define MAX_VOLTAGE 22

// LCD Control Pins
#define LCD_RS 0x08
#define LCD_EN 0x01

#define BUTTON_MASK 0xF0        // Push Button Mask

// Global Variables
unsigned int battery_voltage = MIN_VOLTAGE;
unsigned char display_enabled = 0;


void main(void)
{
    TRISB = 0xF0;
    TRISC = 0x00;
    TRISD = 0x00;

    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    OPTION_REG &= 0x7F;     // Enable PORTB Internal Weak Pull-ups

    LCD_init();     // Initialize LCD

    // Initial LCD Message
    LCD_Command(0x80);
    LCD_Print("BATTERY LEVEL");
    
    LCD_Command(0xC0);
    LCD_Print("Press RB4");

    while(1)
    {
        scan();
    }
}


// LCD Enable Pulse
void LCD_Enable(void)
{
    PORTC |= LCD_EN;
    __delay_us(2);

    PORTC &= ~LCD_EN;
    __delay_us(50);
}


// Send Command to LCD
void LCD_Command(unsigned char command)
{
    PORTC &= ~LCD_RS;
    PORTD = command;

    LCD_Enable();

    if(command == 0x01 || command == 0x02)
    {
        __delay_ms(2);
    }
}


// Send Character Data to LCD
void LCD_Data(unsigned char data)
{
    PORTC |= LCD_RS;
    PORTD = data;

    LCD_Enable();
}


// Print String on LCD
void LCD_Print(const char *text)
{
    while(*text != '\0')
    {
        LCD_Data(*text);
        text++;
    }
}


// Initialize LCD
void LCD_init(void)
{
    __delay_ms(20);

    PORTC &= ~LCD_RS;
    PORTC &= ~LCD_EN;

    // 8-bit LCD initialization sequence
    PORTD = 0x30;
    LCD_Enable();
    __delay_ms(5);

    PORTD = 0x30;
    LCD_Enable();
    __delay_us(150);

    PORTD = 0x30;
    LCD_Enable();
    __delay_us(150);

    LCD_Command(0x38);   // 8-bit, 2-line, 5x8 font
    LCD_Command(0x0C);   // Display ON, cursor OFF
    LCD_Command(0x06);   // Increment cursor position
    LCD_Command(0x01);   // Clear display
}


// Display Battery Voltage
void output(void)
{
    LCD_Command(0x80);       // First row, first column
    LCD_Print("BATT VOLT:");

    LCD_Data((battery_voltage / 10) + '0');
    LCD_Data((battery_voltage % 10) + '0');
    LCD_Data('V');
}


// Display Battery Status
void status(void)
{
    LCD_Command(0xC0);       // Second row, first column
    LCD_Print("STATUS: ");

    if(battery_voltage <= 17)
    {
        LCD_Print("LOW   ");
    }
    else if(battery_voltage <= 20)
    {
        LCD_Print("NORMAL");
    }
    else
    {
        LCD_Print("HIGH  ");
    }
}


// Display Battery Information
void display_header(void)
{
    output();
    status();
}


// Wait Until All Buttons Are Released
void wait_release(void)
{
    while((PORTB & BUTTON_MASK) != BUTTON_MASK)
    {
        // Wait for button release
    }

    __delay_ms(20);
}


// Scan Push Buttons
void scan(void)
{
    unsigned char button;

    button = PORTB & BUTTON_MASK;

    if(button != BUTTON_MASK)
    {
        __delay_ms(20);

        button = PORTB & BUTTON_MASK;

        switch(button)
        {
            case 0x70:     // RB7: Reset voltage 
                battery_voltage = MIN_VOLTAGE;

                if(display_enabled == 1)
                {
                    display_header();
                }
                break;

            case 0xB0:     // RB6: Decrease voltage
                if(battery_voltage > MIN_VOLTAGE)
                {
                    battery_voltage--;
                }

                if(display_enabled == 1)
                {
                    display_header();
                }
                break;

            case 0xD0:     // RB5: Increase voltage
                if(battery_voltage < MAX_VOLTAGE)
                {
                    battery_voltage++;
                }

                if(display_enabled == 1)
                {
                    display_header();
                }
                break;

            case 0xE0:     // RB4: Display battery information
                display_enabled = 1;
                display_header();
                break;

            default:
                break;
        }

        wait_release();
    }
}
