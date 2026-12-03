/**
 * Generated Pins Header File
 * 
 * @file pins.h
 * 
 * @defgroup  pinsdriver Pins Driver
 * 
 * @brief This file contains the API prototypes and function macros for the Pins driver.
 *
 * @version Driver Version  1.0.0
*/ 

/*
© [2026] Microchip Technology Inc. and its subsidiaries.

    Subject to your compliance with these terms, you may use Microchip 
    software and any derivatives exclusively with Microchip products. 
    You are responsible for complying with 3rd party license terms  
    applicable to your use of 3rd party software (including open source  
    software) that may accompany Microchip software. SOFTWARE IS ?AS IS.? 
    NO WARRANTIES, WHETHER EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS 
    SOFTWARE, INCLUDING ANY IMPLIED WARRANTIES OF NON-INFRINGEMENT,  
    MERCHANTABILITY, OR FITNESS FOR A PARTICULAR PURPOSE. IN NO EVENT 
    WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
    INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY 
    KIND WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF 
    MICROCHIP HAS BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE 
    FORESEEABLE. TO THE FULLEST EXTENT ALLOWED BY LAW, MICROCHIP?S 
    TOTAL LIABILITY ON ALL CLAIMS RELATED TO THE SOFTWARE WILL NOT 
    EXCEED AMOUNT OF FEES, IF ANY, YOU PAID DIRECTLY TO MICROCHIP FOR 
    THIS SOFTWARE.
*/

#ifndef PINS_H_INCLUDED
#define PINS_H_INCLUDED

#include <avr/io.h>
#include "./port.h"
/**  
 * @ingroup  pinsdriver
 * @name Pin Function Macros
 * Macros for the individual pin functions.
 * @note These sets of macros are generated for all the selected pins in the Pins module.
 */
 ///@{

//get/set pot1 aliases
#define pot1_SetHigh() do { PORTC |= 0x1; } while(0)
#define pot1_SetLow() do { PORTC &= ~0x1; } while(0)
#define pot1_Toggle() do { PINC |= 0x1; } while(0)
#define pot1_GetValue() (PINC & (0x1 << 0))
#define pot1_SetDigitalInput() do { DDRC &= ~0x1; } while(0)
#define pot1_SetDigitalOutput() do { DDRC |= 0x1; } while(0)
#define pot1_SetPullUp() do { PORTC |= 0x1; } while(0)
#define pot1_ResetPullUp() do { PORTC &= ~0x1; } while(0)

//get/set pot2 aliases
#define pot2_SetHigh() do { PORTC |= 0x2; } while(0)
#define pot2_SetLow() do { PORTC &= ~0x2; } while(0)
#define pot2_Toggle() do { PINC |= 0x2; } while(0)
#define pot2_GetValue() (PINC & (0x1 << 1))
#define pot2_SetDigitalInput() do { DDRC &= ~0x2; } while(0)
#define pot2_SetDigitalOutput() do { DDRC |= 0x2; } while(0)
#define pot2_SetPullUp() do { PORTC |= 0x2; } while(0)
#define pot2_ResetPullUp() do { PORTC &= ~0x2; } while(0)

//get/set IO_PD0 aliases
#define IO_PD0_SetHigh() do { PORTD |= 0x1; } while(0)
#define IO_PD0_SetLow() do { PORTD &= ~0x1; } while(0)
#define IO_PD0_Toggle() do { PIND |= 0x1; } while(0)
#define IO_PD0_GetValue() (PIND & (0x1 << 0))
#define IO_PD0_SetDigitalInput() do { DDRD &= ~0x1; } while(0)
#define IO_PD0_SetDigitalOutput() do { DDRD |= 0x1; } while(0)
#define IO_PD0_SetPullUp() do { PORTD |= 0x1; } while(0)
#define IO_PD0_ResetPullUp() do { PORTD &= ~0x1; } while(0)

//get/set IO_PD1 aliases
#define IO_PD1_SetHigh() do { PORTD |= 0x2; } while(0)
#define IO_PD1_SetLow() do { PORTD &= ~0x2; } while(0)
#define IO_PD1_Toggle() do { PIND |= 0x2; } while(0)
#define IO_PD1_GetValue() (PIND & (0x1 << 1))
#define IO_PD1_SetDigitalInput() do { DDRD &= ~0x2; } while(0)
#define IO_PD1_SetDigitalOutput() do { DDRD |= 0x2; } while(0)
#define IO_PD1_SetPullUp() do { PORTD |= 0x2; } while(0)
#define IO_PD1_ResetPullUp() do { PORTD &= ~0x2; } while(0)

//get/set led_verde aliases
#define led_verde_SetHigh() do { PORTB |= 0x1; } while(0)
#define led_verde_SetLow() do { PORTB &= ~0x1; } while(0)
#define led_verde_Toggle() do { PINB |= 0x1; } while(0)
#define led_verde_GetValue() (PINB & (0x1 << 0))
#define led_verde_SetDigitalInput() do { DDRB &= ~0x1; } while(0)
#define led_verde_SetDigitalOutput() do { DDRB |= 0x1; } while(0)
#define led_verde_SetPullUp() do { PORTB |= 0x1; } while(0)
#define led_verde_ResetPullUp() do { PORTB &= ~0x1; } while(0)

//get/set led_amarillo aliases
#define led_amarillo_SetHigh() do { PORTB |= 0x2; } while(0)
#define led_amarillo_SetLow() do { PORTB &= ~0x2; } while(0)
#define led_amarillo_Toggle() do { PINB |= 0x2; } while(0)
#define led_amarillo_GetValue() (PINB & (0x1 << 1))
#define led_amarillo_SetDigitalInput() do { DDRB &= ~0x2; } while(0)
#define led_amarillo_SetDigitalOutput() do { DDRB |= 0x2; } while(0)
#define led_amarillo_SetPullUp() do { PORTB |= 0x2; } while(0)
#define led_amarillo_ResetPullUp() do { PORTB &= ~0x2; } while(0)

//get/set led_rojo aliases
#define led_rojo_SetHigh() do { PORTB |= 0x4; } while(0)
#define led_rojo_SetLow() do { PORTB &= ~0x4; } while(0)
#define led_rojo_Toggle() do { PINB |= 0x4; } while(0)
#define led_rojo_GetValue() (PINB & (0x1 << 2))
#define led_rojo_SetDigitalInput() do { DDRB &= ~0x4; } while(0)
#define led_rojo_SetDigitalOutput() do { DDRB |= 0x4; } while(0)
#define led_rojo_SetPullUp() do { PORTB |= 0x4; } while(0)
#define led_rojo_ResetPullUp() do { PORTB &= ~0x4; } while(0)
///@}

/**
 * @ingroup  pinsdriver
 * @brief Initializes the General Purpose Input/Output (GPIO), peripheral I/O pins and related registers.
 * @param None.
 * @return None.
 */
void PIN_MANAGER_Initialize();

#endif /* PINS_H_INCLUDED */
