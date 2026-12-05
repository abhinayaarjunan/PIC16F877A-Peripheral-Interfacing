/*
 * Project: Timer1 Interrupt Using PIC16F877A
 * Author: Abhinaya
 *
 * Microcontroller: PIC16F877A
 *
 * LED Outputs:
 *      RC0 - LED controlled by Timer1 interrupt
 *      RD0 - LED controlled by Main Loop
 *
 * Timer1 Configuration:
 *      Oscillator Frequency - 6 MHz
 *      Instruction Frequency - 1.5 MHz
 *      Timer1 Clock Source  - Internal Clock (Fosc/4)
 *      Timer1 Prescaler     - 1:1
 *
 * LED Operation:
 *      RC0 toggles after 23 Timer1 overflows.
 *      RD0 blinks with a 500 ms ON/OFF delay.
 *
 * Note:
 *      Timer1 generates periodic overflow interrupts.
 *      An interrupt counter is used to control RC0.
 *      RD0 is controlled independently by the main loop.
 *      Timer1 interrupt is enabled through PIE1 and PEIE.
 *      Global interrupts are enabled through GIE.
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

unsigned char count;
void main(void) 
{
    TRISC = 0x00;
    TRISD = 0x00;

    PORTC = 0X00;
    PORTD = 0x00;

    INTCON |= 0xC0;   // Enable GIE and PEIE
    PIE1 |= 0x01;     // Enable TMR1 Interrupt
    T1CON |= 0x01;    // TIMER1 ON, PRESCAL=1:1

    while(1)
    {
        PORTD = 0x01;
        __delay_ms(500);
        
        PORTD = 0x00;
        __delay_ms(500);
    }
}

void __interrupt() ISR()
{
    if(PIR1 & 0x01)   // If TIMER1 Interrupt flag bit is set
    {
        count++;
        if(count == 23)   // Toggles every 1 second
        {
            PORTC ^= 0x01;
            count = 0;
        }        
    }
    PIR1 &= 0xFE;   // Clear TIMER1 Interrupt flag
}
