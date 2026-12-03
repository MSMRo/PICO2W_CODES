/* Microchip Technology Inc. and its subsidiaries.  You may use this software 
 * and any derivatives exclusively with Microchip products. 
 * 
 * THIS SOFTWARE IS SUPPLIED BY MICROCHIP "AS IS".  NO WARRANTIES, WHETHER 
 * EXPRESS, IMPLIED OR STATUTORY, APPLY TO THIS SOFTWARE, INCLUDING ANY IMPLIED 
 * WARRANTIES OF NON-INFRINGEMENT, MERCHANTABILITY, AND FITNESS FOR A 
 * PARTICULAR PURPOSE, OR ITS INTERACTION WITH MICROCHIP PRODUCTS, COMBINATION 
 * WITH ANY OTHER PRODUCTS, OR USE IN ANY APPLICATION. 
 *
 * IN NO EVENT WILL MICROCHIP BE LIABLE FOR ANY INDIRECT, SPECIAL, PUNITIVE, 
 * INCIDENTAL OR CONSEQUENTIAL LOSS, DAMAGE, COST OR EXPENSE OF ANY KIND 
 * WHATSOEVER RELATED TO THE SOFTWARE, HOWEVER CAUSED, EVEN IF MICROCHIP HAS 
 * BEEN ADVISED OF THE POSSIBILITY OR THE DAMAGES ARE FORESEEABLE.  TO THE 
 * FULLEST EXTENT ALLOWED BY LAW, MICROCHIP'S TOTAL LIABILITY ON ALL CLAIMS 
 * IN ANY WAY RELATED TO THIS SOFTWARE WILL NOT EXCEED THE AMOUNT OF FEES, IF 
 * ANY, THAT YOU HAVE PAID DIRECTLY TO MICROCHIP FOR THIS SOFTWARE.
 *
 * MICROCHIP PROVIDES THIS SOFTWARE CONDITIONALLY UPON YOUR ACCEPTANCE OF THESE 
 * TERMS. 
 */

/* 
 * File:   
 * Author: 
 * Comments:
 * Revision history: 
 */

// This is a guard condition so that contents of this file are not included
// more than once.  

#include <xc.h> // include processor files - each processor file is guarded.  

#ifndef OLED_I2C_H
#define OLED_I2C_H

/* Default CPU frequency if not defined in XC8 compiler macros */
#ifndef F_CPU
#define F_CPU 8000000UL
#endif

/* Display configuration */
#define OLED_I2C_ADDR   0x3CU     /* Standard 7-bit I2C address (0x3C or 0x3D) */
#define OLED_I2C_FREQ   100000UL  /* 100 kHz I2C clock (safe for 8 MHz & SimulIDE) */
#define OLED_WIDTH      128U
#define OLED_PAGES      8U        /* 64 vertical pixels / 8 pixels per page */
#define OLED_COL_OFFSET 0U        /* Set to 2 if using an SH1106 1.3" display */

/* Core control functions */
void oled_init(void);
void oled_clear(void);
void oled_clear_page(unsigned char page);
void oled_set_cursor(unsigned char page, unsigned char col);

/* Text and basic graphics */
void oled_putc(char c);
void oled_puts(const char *str);
void oled_put_uint(unsigned int value);
void oled_fill_area(unsigned char page, unsigned char col,
                    unsigned char width, unsigned char pattern);

/* Display settings */
void oled_contrast(unsigned char level);
void oled_invert(unsigned char enable);
void oled_power(unsigned char on);


#endif	/* XC_HEADER_TEMPLATE_H */

