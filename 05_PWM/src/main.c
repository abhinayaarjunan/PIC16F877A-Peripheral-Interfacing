 /*
  * Project: PWM Generation Using PIC16F877A
  * Author: Abhinaya
  *
  * PWM Output: 
  *      RC2 - CCP1 PWM Output
  *
  * PWM Configuration:
  *      Microcontroller      - PIC16F877A
  *      Oscillator Frequency - 6 MHz
  *      PWM Frequency        - Approximately 2 kHz
  *      Timer2 Prescaler     - 1:16
  *      PR2 Value            - 46 (0x2E)
  * 
  * Duty Cycle Sequence:
  *      20% - 2 seconds
  *      60% - 2 seconds
  *      90% - 2 seconds
  *      Repeat continuously
  *
  * Note:
  *      PWM signal is generated using the CCP1 hardware module.
  *      Timer2 provides the PWM time base.
  *      Duty cycle is updated through software.
  *      The project is simulated using Proteus.
  *      No physical hardware testing has been performed.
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

void PWM_Initialize(void);
void PWM_Control(void);

// PWM Duty Cycle Values
unsigned char high20, low20;
unsigned char high60, low60;
unsigned char high90, low90;

void main(void)
{     
    PWM_Initialize();

    while(1)
    {
        PWM_Control();
    }
}

// Initialize CCP1 PWM Module
void PWM_Initialize(void)
{
    TRISC &= 0xFB;     // RC2/CCP1 as output
    
    PR2 = 0x2E;       // PR2 = 46 with PWM frequency 2KHz, TMR2_PRESCALER 16
    
    // 20% duty cycle: 38/188
    high20 = 0x09;    // Upper 8 bits (D9:D2)
    low20 = 0x20;     // Lower 2 bits (D1:D0)

    // 60% duty cycle: 113/188
    high60 = 0x1C;    // Upper 8 bits (D9:D2)
    low60 = 0x10;     // Lower 2 bits (D1:D0)

    // 90% duty cycle: 169/188
    high90 = 0x2A;    // Upper 8 bits (D9:D2)
    low90 = 0x10;     // Lower 2 bits (D1:D0)
    
    // Initialize PWM configuration: 20% duty cycle
    CCPR1L = high20;
    CCP1CON = 0x2C;   // PWM mode, DC1B bits = 10
    
    T2CON = 0x06;     // Timer2 ON, PRESCALER 1:16
    
}

// Control PWM Duty Cycle
void PWM_Control(void)
{
    // 20% duty cycle
    CCPR1L = high20;
    CCP1CON = (CCP1CON & 0xCF) | low20;
    __delay_ms(2000);

    // 60% duty cycle
    CCPR1L = high60;
    CCP1CON = (CCP1CON & 0xCF) | low60;
    __delay_ms(2000);

    // 90% duty cycle
    CCPR1L = high90;
    CCP1CON = (CCP1CON & 0xCF) | low90;
    __delay_ms(2000);
}