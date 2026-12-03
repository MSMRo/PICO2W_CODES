 /*
 * MAIN Generated Driver File
 * 
 * @file main.c
 * 
 * @defgroup main MAIN
 * 
 * @brief This is the generated driver implementation file for the MAIN driver.
 *
 * @version MAIN Driver Version 1.0.2
 *
 * @version Package Version: 3.1.2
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
#include "mcc_generated_files/system/system.h"
#define F_CPU 8000000UL
#include <util/delay.h>
#include <stdio.h>
#include <stdint.h>
#include "ssd1306.h"
/*
    Main application
*/

/* Uncomment if using MCC Melody in your project:
 * #include "mcc_generated_files/system/system.h"
 */
#include "oled_i2c.h"
#include <util/delay.h>

int main(void)
{
    SYSTEM_Initialize();
    unsigned int counter = 0U;

    /* SYSTEM_Initialize(); */
    oled_init();

    /* Page 0: Title text */
    oled_set_cursor(0U, 10U);
    oled_puts("ATmega328P OLED");

    /* Page 1: Horizontal divider line across all 128 pixels */
    oled_fill_area(1U, 0U, 128U, 0x08U);

    /* Page 3: Static label */
    oled_set_cursor(3U, 0U);
    oled_puts("Counter: ");

    while (1) {
        /* Overwrite only the number area (page 3, column 54) */
        oled_set_cursor(3U, 54U);
        oled_put_uint(counter);
        oled_puts("     "); /* Erase leftover digits on wrap */

        counter++;
        _delay_ms(500);
    }

    return 0;
}

//int main(void)
//{
    //SYSTEM_Initialize();
    
    //ssd1306_128x64_i2c_init();
    //ssd1306_setFixedFont(ssd1306xled_font6x8);
    //ssd1306_clearScreen();

    //char buffer[24];
   
    //while(1)
    //{
        
        //uint16_t val_pot1 = ADC_ChannelSelectAndConvert(0);
        //printf("ADC0: %d\r\n", val_pot1);
        //ssd1306_printFixed(0, 16, buffer, STYLE_NORMAL);
        //_delay_ms(500);
        
        /*
        led_verde_SetHigh();
        led_amarillo_SetHigh();
        led_rojo_SetHigh();
        _delay_ms(500);

        led_verde_SetLow();
        led_amarillo_SetLow();
        led_rojo_SetLow();
        _delay_ms(500);
        */
    //}    
//}