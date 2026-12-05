/*
 * Project: LCD Interfacing using PIC16F877A
 * Author: Abhinaya
 * 
 * LCD Connections:
 *      RS - RC3
 *      EN - RC0
 *      D0-D7 - PORTD
 * 
 * Display Operation:
 *    First row - Print MOM & DAD from left to right
 *                Starting address: 0x82
 *    Second row - Print MOM & DAD from right to left
 *                Starting address: 0xCD
 */


// PIC16F877A Configuration Bit Settings

#pragma config FOSC = EXTRC    // Oscillator Selection bits (RC oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)


#include <xc.h>

#define _XTAL_FREQ 6000000

void LCD_init(void);
void disp_cursor(unsigned char mode);
void LCD_Command(unsigned char command);
void LCD_Data(unsigned char data);

unsigned char arr[] = {"MOM & DAD"};

void main(void)
{
    unsigned char x;
    
    LCD_init();       // Initialize LCD
    
    //First row: Left-to-right display
    LCD_Command(0x82);      // Set cursor to row 1, column 3
    disp_cursor(0x06);      // Increment cursor after each character
    
    for(x=0; arr[x]!='\0'; x++)
    {
        LCD_Data(arr[x]);       // Send character to LCD
    }
    
    // Second row: Right-to-left display
    LCD_Command(0xCD);      // Set cursor to row 2, column 14
    disp_cursor(0x04);      // Decrement cursor after each character
    
    for(x=0; arr[x]!='\0'; x++)
    {
        LCD_Data(arr[x]);       // Send character to LCD
    }
    
    while(1);
}

// LCD initialization
void LCD_init(void)
{
    TRISC = 0x00;       // PORTC as Output
    TRISD = 0x00;       // PORTD as Output

    PORTC = 0x00;       // Initialize LCD control pins
    PORTD = 0x00;       // Initialize LCD data pins
    
    __delay_ms(20);     // Wait for LCD power-up

    // 8-Bit LCD initialization sequence
    LCD_Command(0x30);
    __delay_ms(5);
    
    LCD_Command(0x30);
    __delay_ms(100); 
    
    LCD_Command(0x30);
    __delay_ms(100);
    
    LCD_Command(0x38);      // 8-Bit mode, 2 lines, 5x8 font
    LCD_Command(0x0C);      // Display ON, Cursor OFF, Blink OFF
    LCD_Command(0x01);      // CLEAR DISPLAY 

}

void disp_cursor(unsigned char mode)
{
    LCD_Command(mode);      
}

void LCD_Command(unsigned char command)      //RS=RC3, EN=RC0 and Data pins(D0-D7)=PORTD
{
    PORTC &= ~0x08;     // RS = 0 (Command mode)
    PORTC &= ~0x01;     // EN = 0
    
    PORTD = command;    // Send command through PORTD
    __delay_us(1);

    PORTC |= 0x01;      // EN = 1
    __delay_ms(2);
    PORTC &= ~0x01;     // EN = 0
    
    // Wait for LCD command execution
    if(command == 0x01 || command == 0x02)
    {
        __delay_ms(2);      // Clear display / return home
    }
    else
    {
        __delay_us(50);     // Normal command execution time
    }
}

void LCD_Data(unsigned char data)
{
    PORTC |= 0x08;      // RS = 1 (Data mode)
    PORTC &= ~0x01;     // EN = 0

    PORTD = data;       // Send character through PORTD
    __delay_us(1);

    PORTC |= 0x01;      // EN = 1
    __delay_ms(2);
    PORTC &= ~0x01;     // EN = 0

    __delay_ms(50);    // Character execution time
}