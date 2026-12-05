/* 
 * File:   LED2_Blink.c
 * Author: Abhinaya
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

void main(void)
{
    TRISC = 0x00;       // PORTC as output
    PORTC = 0x00;       // Initialize PORTC as LOW
    
    while(1)
    {
        PORTC = 0x02;        // RC1 ON, RC2 OFF
        __delay_ms(300);
        
        PORTC = 0x06;        // RC1 ON, RC2 ON
        __delay_ms(300);
        
        PORTC = 0x04;        // RC1 OFF, RC2 ON
        __delay_ms(300);
        
        PORTC = 0x00;        // RC1 OFF, RC6 OFF
        __delay_ms(300);
    }
}
