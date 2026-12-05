/*
 * Project: LED Control Using Push Buttons
 * Author: Abhinaya
 * 
 *RC0 pressed - RD2 LED ON, RD1 LED OFF
 *RC1 pressed - RD2 LED OFF, RD1 LED ON
 *RC2 pressed - RD2 LED OFF, RD1 LED OFF
 *RC3 pressed - RD2 LED ON, RD1 LED ON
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

#define __XTAL_FREQ 6000000

void main(void)
{
    unsigned char val;
    
    TRISC = 0x0F;  // RC0-RC3 as Inputs, RC4-RC7 as Outputs
    TRISD = 0x00;  // PORTD as Output
    
    PORTD = 0x00;  // Initialize LED outputs to LOW
    
    while(1)
    {
        val = PORTC & 0x0F;     // Read only RC0-RC3
        
        switch(val)
        {
            case 0x0E : PORTD = 0x04;   // RC0 pressed: RD2 ON, RD1 OFF  
            break;

            case 0x0D : PORTD = 0x02;   // RC1 pressed: RD2 OFF, RD1 ON  
            break;
            
            case 0x0B : PORTD = 0x00;   // RC2 pressed: Both LEDs OFF
            break;
            
            case 0x07 : PORTD = 0x06;   // RC3 pressed: Both LEDs ON
            break;
            
            default: PORTD = 0x00;      // No or multiple switches
            break;
        }
    }
   
}


