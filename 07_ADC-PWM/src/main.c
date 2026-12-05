/*
 * Project: ADC-Based Voltage Monitoring with LCD and PWM Control
 * Author: Abhinaya
 *
 * Microcontroller: PIC16F877A
 *
 * ADC Configuration:
 *      ADC Channel           - AN2/RA2
 *      ADC Resolution        - 10-bit
 *      ADC Clock             - FOSC/32
 *      ADC Result Range      - 0 to 1023
 *      ADC Result Format     - Right Justified
 *
 * Voltage Scaling:
 *      ADC Input Range       - 0V to 5V
 *      Display Voltage Range - 0V to 100V
 *
 *      ADC Value 0    -> 0V
 *      ADC Value 512  -> Approximately 50V
 *      ADC Value 1023 -> 100V
 *
 * PWM Configuration:
 *      CCP1 PWM Output       - RC2
 *      PWM Frequency         - Approximately 2 kHz
 *      Timer2 Prescaler      - 1:16
 *      PR2 Value             - 46 (0x2E)
 *      Duty Cycle Control    - Based on ADC-derived voltage percentage
 *
 * LCD Configuration:
 *      Display                 - 16x2 LCD
 *      First Line              - Scaled Voltage
 *      Second Line             - ADC Digital Value
 *      Data Lines (8-bit mode) - PORTD
 *      RS                      - RC3
 *      EN                      - RC0
 *
 * LED Indication:
 *      0-25                 - RB0 ON
 *      26-50                - RB1 ON
 *      51-75                - RB0 and RB1 ON
 *      76-100               - Both LEDs OFF
 *
 * Working Principle:
 *      Analog input is acquired through ADC Channel AN2.
 *      The 10-bit ADC result is scaled to the desired oV to 100V.
 *      The scaled voltage value is displayed on the LCD.
 *      LED indicators respond to the voltage range.
 *      CCP1 PWM duty cycle is updated according to the ADC-derived percentage.
 */

// PIC16F877A Configuration Bit Settings

#pragma config FOSC = HS     // Oscillator Selection bits (RC oscillator)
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
        
        CCPR1L = volt >> 2;      
        CCP1CON = (CCP1CON & 0x0C) + ((volt & 0x03) << 4); 
        __delay_ms(1);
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
    
    // Initialize PWM configuration: 20% duty cycle
    CCPR1L = 0x2E;
    CCP1CON = 0x3C;   // PWM mode, DC1B bits = 10
    PR2 = 0x2E;    // PR2 = 46 with PWM frequency 2KHz, TMR2_PRESCALER 16
    T2CON = 0x06;     // Timer2 ON, PRESCALER 1:16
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