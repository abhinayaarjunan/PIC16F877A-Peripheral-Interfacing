/*
 * Project: ADC-Based Voltage Monitoring Using PIC16F877A
 * Author: Abhinaya
 *
 * ADC Configuration:
 *      Microcontroller      - PIC16F877A
 *      Oscillator Frequency - 6 MHz
 *      ADC Channel          - AN2 (RA2)
 *      ADC Clock            - FOSC/32
 *      ADC Resolution       - 10-bit
 *      ADC Result           - Right Justified
 *
 * Functionality:
 *      1. Reads analog input through ADC Channel AN2.
 *      2. Converts the 10-bit ADC result into a scaled value (0-100).
 *      3. Displays the scaled value and ADC count on a 16x2 LCD.
 *      4. Controls LED indicators according to the scaled value.
 *      5. Repeats the monitoring process every 1 second.
 *
 * LCD Configuration:
 *      Data Lines (8-bit mode) - PORTD
 *      RS                      - RC3
 *      EN                      - RC0
 *
 * LED Indication:
 *      0-25       - RB0 ON
 *      26-50      - RB1 ON
 *      51-75      - RB0, RB1 ON
 *      76-100     - RB0, RB1 OFF
 *
 * Note:
 *      ADC conversion is performed using the PIC16F877A internal 10-bit ADC module.
 *      LCD displays the scaled ADC value and raw ADC count.
 *      LED indication is controlled through software.
 */


// PIC16F877A Configuration Bit Settings

#pragma config FOSC = HS        // Oscillator Selection bits (HS oscillator)
#pragma config WDTE = OFF       // Watchdog Timer Enable bit (WDT disabled)
#pragma config PWRTE = OFF      // Power-up Timer Enable bit (PWRT disabled)
#pragma config BOREN = OFF      // Brown-out Reset Enable bit (BOR disabled)
#pragma config LVP = OFF        // Low-Voltage (Single-Supply) In-Circuit Serial Programming Enable bit (RB3 is digital I/O, HV on MCLR must be used for programming)
#pragma config CPD = OFF        // Data EEPROM Memory Code Protection bit (Data EEPROM code protection off)
#pragma config WRT = OFF        // Flash Program Memory Write Enable bits (Write protection off; all program memory may be written to by EECON control)
#pragma config CP = OFF         // Flash Program Memory Code Protection bit (Code protection off)


#include <xc.h>
#define _XTAL_FREQ 6000000

void initialization();
void command(unsigned char);
void data(unsigned char);
void output(unsigned int);
void led(unsigned int);
unsigned char n, digit_count;
unsigned char a[10];
unsigned long low,high,remaining_value;
unsigned int volt, val;

void main()
{     
    initialization();
    while(1)
    {
        __delay_us(20);     // Acquisition time
        ADCON0 = 0x91;      // AN2 CHANNEL,FOSC/32, ADC ENABLE
        ADCON0 |= 0x04;     // START CONVERSION
        while (ADCON0 & 0x04);    // WAIT UNITL CONVERSION COMPLETES
        
        // READ 10-BIT ADC RESULT FROM ADC REGISTER
        low = ADRESL;
        high = ADRESH;

        // COMBINE ADRESH AND ADRESL TO OBTAIN COMPLATE ADC VALUE
        // ADC RANGE: 0 - 1023
        val = ((unsigned int)high << 8) + ((unsigned int)low);
        volt = (val * 100ul) / 1023;
        command(0x80);
        data('V');
        data('o');
        data('l');
        data('t');
        data('a');
        data('g');
        data('e');
        data(':');
        output(volt);
        data('V');
        
        command(0xC0);
        data('A');
        data('D');
        data('C');
        data(':');
        output(val);
                
        led(volt);
        __delay_ms(1000);
    }
}

void initialization()
{
    TRISA = 0x04;     // RA2 as Input
    TRISB = 0x00;     // PORTB as Output
    TRISC = 0x00;     // PORTC as Output
    TRISD = 0x00;     // PORTD as Output
    
    ADCON0 = 0x91;    // AN2 CHANNEL,FOSC/32, ADC ENABLE
    ADCON1 = 0x82;    // Right justified
    
    __delay_ms(20);
    
    // 8-BIT LCD INITIALIZATION 
    command(0x30);
    __delay_ms(5);
    command(0x30);
    __delay_ms(150); 
    command(0x30);
    command(0x38);      // 8-Bit mode, 2 lines, 5x8 font
    command(0x06);      // Auto increment cursor
    command(0x0C);      // Display ON; Cursor ON
    command(0x01);      // CLEAR DISPLAY   
    __delay_ms(2);
}

void led(unsigned int v)
{
    if(0<=v && v<=25)
    {
        PORTB = 0x01;   // RB0 ON
    }
    else if (25<v && v<=50)
    {
        PORTB = 0x02;   // RB1 ON
    }
    else if (50<v && v<=75)
    {
        PORTB = 0x03;   // RB0, RB1 ON
    }
    else if (75<v && v<=100)
    {
        PORTB = 0x00;   // RB0, RB1 OFF
    }
}


void data(unsigned char value)
{
    PORTC |= 0x08;  // RS = 1
    PORTD = value;
    PORTC |= 0x01;  // EN = 1
    PORTC &= ~0x01; // EN = 0
    __delay_ms(100);
}

void command(unsigned char value)
{
    PORTC &= ~0x08; //RS = 0
    PORTD = value;
    PORTC |= 0x01;  // EN = 1
    PORTC &= ~0x01; // EN = 0
    __delay_ms(100);
}

void output(unsigned int value)
{
    unsigned char digit;
    
    digit_count = 1;
    remaining_value = value;
    
    
    while(remaining_value != 0)
    {
        digit = remaining_value % 10;
        a[digit_count]= digit;
        digit_count++;
        remaining_value = remaining_value / 10;
    }
    
    a[digit_count] = '\0';
    digit_count = digit_count - 1;
    
    if (a[3]>0)
    {
        n = 0x30 + a[3];
        data(n);
        n = 0x30 + a[2];
        data(n);
    }
    else if (a[2]>0)
    {
        data(0x20);
        n = 0x30 + a[2];
        data(n);
    }
    else
    {
        data(0x20);
        data(0x20);
    }
    
    n = 0x30 + a[1];
    data(n);
}