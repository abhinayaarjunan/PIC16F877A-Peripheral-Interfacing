
/*
 * Project: PORTB Change Interrupt Using PIC16F877A
 * Author: Abhinaya
 *
 * Microcontroller: PIC16F877A
 *
 * Input Configuration:
 *      RB4-RB7: Push Buttons
 *
 * Output Configuration:
 *      RC1 - LED 1
 *      RC2 - LED 2
 *
 *      RD0 - LED Sequence 1
 *      RD1 - LED Sequence 2
 *      RD2 - LED Sequence 3
 *
 * Interrupt Configuration:
 *      Oscillator Frequency - 20 MHz
 *      Interrupt Type       - PORTB Change Interrupt
 *      Interrupt Pins       - RB4, RB5, RB6, RB7
 *      Internal Pull-ups    - Enabled
 *
 * Working Principle:
 *      PORTD LEDs continuously execute a sequence.
 *      PORTB change interrupt detects push-button inputs.
 *
 *      RB4 LOW - RC1 ON
 *      RB5 LOW - RC2 ON
 *      RB6 LOW - RC1 and RC2 ON
 *      RB7 LOW - RC1 and RC2 OFF
 *
 * Note:
 *      PORTB change interrupt is enabled through RBIE.
 *      Global interrupt is enabled through GIE.
 *      RBIF is cleared after servicing the interrupt.
 *      PORTB is read to clear the mismatch condition.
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
#define _XTAL_FREQ 20000000

volatile unsigned char val;

void main(void) {
    TRISB = 0xF0;    // RB7-RB4 as inputs; RB3-RB0 as outputs
    TRISC = 0x00;    // PORTC as outputs
    TRISD = 0x00;    // PORTD as outputs

    PORTB = 0x00;
    PORTC = 0x00;
    PORTD = 0x00;

    OPTION_REG &= 0x7F;   // Enable PORTB weak pull-ups (RBPU=0)
    INTCON |= 0x88;       // Enable PORTB change interrupt (RBIE) and Global Interrupt (GIE)
    
    while(1)
    {
        PORTD = 0x01;       // RD0 ON
        __delay_ms(500);

        PORTD = 0x02;       // RD1 ON
        __delay_ms(500);

        PORTD = 0x04;       // RD2 ON
        __delay_ms(500);
    }
}



void __interrupt() ISR() 
{
    if (INTCON & 0x01)     // Check PORTB change interrupt flag (RBIF)
    {
        val = PORTB;       // Read PORTB to clear mismatch condition
        
        if (val == 0xE0)          // RB4 LOW
        {
            PORTC = 0x02;         // RC1 ON
        }
        else if (val == 0xD0)     // RB5 LOW
        {
            PORTC = 0x04;         // RC2 ON
        }
        else if (val == 0xB0)     // RB6 LOW
        {
            PORTC = 0x06;         // RC1 and RC2 ON
        }
        else if (val == 0x70)     // RB7 LOW
        {
            PORTC = 0x00;         // LEDs OFF
        }
    }
    INTCON &= 0xFE;    // Clear PORTB change interrupt flag (RBIF)
} 
