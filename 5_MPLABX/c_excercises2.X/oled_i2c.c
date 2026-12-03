/*
 * File:   oled_i2c.c
 * Author: User
 *
 * Created on December 2, 2026, 8:47 PM
 */


#include <avr/io.h>
#include <avr/pgmspace.h>
#include "oled_i2c.h"

/* SSD1306 I2C control bytes */
#define OLED_CTRL_CMD   0x00U
#define OLED_CTRL_DATA  0x40U
#define TWI_TIMEOUT     5000U

/* Complete printable ASCII 5x7 font (0x20 ' ' to 0x7E '~') stored in Flash */
static const unsigned char font5x7[95][5] PROGMEM = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, /* 32  ' ' */
    {0x00, 0x00, 0x5F, 0x00, 0x00}, /* 33  '!' */
    {0x00, 0x07, 0x00, 0x07, 0x00}, /* 34  '"' */
    {0x14, 0x7F, 0x14, 0x7F, 0x14}, /* 35  '#' */
    {0x24, 0x2A, 0x7F, 0x2A, 0x12}, /* 36  '$' */
    {0x23, 0x13, 0x08, 0x64, 0x62}, /* 37  '%' */
    {0x36, 0x49, 0x55, 0x22, 0x50}, /* 38  '&' */
    {0x00, 0x05, 0x03, 0x00, 0x00}, /* 39  ''' */
    {0x00, 0x1C, 0x22, 0x41, 0x00}, /* 40  '(' */
    {0x00, 0x41, 0x22, 0x1C, 0x00}, /* 41  ')' */
    {0x14, 0x08, 0x3E, 0x08, 0x14}, /* 42  '*' */
    {0x08, 0x08, 0x3E, 0x08, 0x08}, /* 43  '+' */
    {0x00, 0x50, 0x30, 0x00, 0x00}, /* 44  ',' */
    {0x08, 0x08, 0x08, 0x08, 0x08}, /* 45  '-' */
    {0x00, 0x60, 0x60, 0x00, 0x00}, /* 46  '.' */
    {0x20, 0x10, 0x08, 0x04, 0x02}, /* 47  '/' */
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, /* 48  '0' */
    {0x00, 0x42, 0x7F, 0x40, 0x00}, /* 49  '1' */
    {0x42, 0x61, 0x51, 0x49, 0x46}, /* 50  '2' */
    {0x21, 0x41, 0x45, 0x4B, 0x31}, /* 51  '3' */
    {0x18, 0x14, 0x12, 0x7F, 0x10}, /* 52  '4' */
    {0x27, 0x45, 0x45, 0x45, 0x39}, /* 53  '5' */
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, /* 54  '6' */
    {0x01, 0x71, 0x09, 0x05, 0x03}, /* 55  '7' */
    {0x36, 0x49, 0x49, 0x49, 0x36}, /* 56  '8' */
    {0x06, 0x49, 0x49, 0x29, 0x1E}, /* 57  '9' */
    {0x00, 0x36, 0x36, 0x00, 0x00}, /* 58  ':' */
    {0x00, 0x56, 0x36, 0x00, 0x00}, /* 59  ';' */
    {0x08, 0x14, 0x22, 0x41, 0x00}, /* 60  '<' */
    {0x14, 0x14, 0x14, 0x14, 0x14}, /* 61  '=' */
    {0x00, 0x41, 0x22, 0x14, 0x08}, /* 62  '>' */
    {0x02, 0x01, 0x51, 0x09, 0x06}, /* 63  '?' */
    {0x32, 0x49, 0x79, 0x41, 0x3E}, /* 64  '@' */
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, /* 65  'A' */
    {0x7F, 0x49, 0x49, 0x49, 0x36}, /* 66  'B' */
    {0x3E, 0x41, 0x41, 0x41, 0x22}, /* 67  'C' */
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, /* 68  'D' */
    {0x7F, 0x49, 0x49, 0x49, 0x41}, /* 69  'E' */
    {0x7F, 0x09, 0x09, 0x09, 0x01}, /* 70  'F' */
    {0x3E, 0x41, 0x49, 0x49, 0x7A}, /* 71  'G' */
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, /* 72  'H' */
    {0x00, 0x41, 0x7F, 0x41, 0x00}, /* 73  'I' */
    {0x20, 0x40, 0x41, 0x3F, 0x01}, /* 74  'J' */
    {0x7F, 0x08, 0x14, 0x22, 0x41}, /* 75  'K' */
    {0x7F, 0x40, 0x40, 0x40, 0x40}, /* 76  'L' */
    {0x7F, 0x02, 0x0C, 0x02, 0x7F}, /* 77  'M' */
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, /* 78  'N' */
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, /* 79  'O' */
    {0x7F, 0x09, 0x09, 0x09, 0x06}, /* 80  'P' */
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, /* 81  'Q' */
    {0x7F, 0x09, 0x19, 0x29, 0x46}, /* 82  'R' */
    {0x46, 0x49, 0x49, 0x49, 0x31}, /* 83  'S' */
    {0x01, 0x01, 0x7F, 0x01, 0x01}, /* 84  'T' */
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, /* 85  'U' */
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, /* 86  'V' */
    {0x3F, 0x40, 0x38, 0x40, 0x3F}, /* 87  'W' */
    {0x63, 0x14, 0x08, 0x14, 0x63}, /* 88  'X' */
    {0x07, 0x08, 0x70, 0x08, 0x07}, /* 89  'Y' */
    {0x61, 0x51, 0x49, 0x45, 0x43}, /* 90  'Z' */
    {0x00, 0x7F, 0x41, 0x41, 0x00}, /* 91  '[' */
    {0x02, 0x04, 0x08, 0x10, 0x20}, /* 92  '\' */
    {0x00, 0x41, 0x41, 0x7F, 0x00}, /* 93  ']' */
    {0x04, 0x02, 0x01, 0x02, 0x04}, /* 94  '^' */
    {0x40, 0x40, 0x40, 0x40, 0x40}, /* 95  '_' */
    {0x00, 0x01, 0x02, 0x04, 0x00}, /* 96  '`' */
    {0x20, 0x54, 0x54, 0x54, 0x78}, /* 97  'a' */
    {0x7F, 0x48, 0x44, 0x44, 0x38}, /* 98  'b' */
    {0x38, 0x44, 0x44, 0x44, 0x20}, /* 99  'c' */
    {0x38, 0x44, 0x44, 0x48, 0x7F}, /* 100 'd' */
    {0x38, 0x54, 0x54, 0x54, 0x18}, /* 101 'e' */
    {0x08, 0x7E, 0x09, 0x01, 0x02}, /* 102 'f' */
    {0x0C, 0x52, 0x52, 0x52, 0x3E}, /* 103 'g' */
    {0x7F, 0x08, 0x04, 0x04, 0x78}, /* 104 'h' */
    {0x00, 0x44, 0x7D, 0x40, 0x00}, /* 105 'i' */
    {0x20, 0x40, 0x44, 0x3D, 0x00}, /* 106 'j' */
    {0x7F, 0x10, 0x28, 0x44, 0x00}, /* 107 'k' */
    {0x00, 0x41, 0x7F, 0x40, 0x00}, /* 108 'l' */
    {0x7C, 0x04, 0x18, 0x04, 0x78}, /* 109 'm' */
    {0x7C, 0x08, 0x04, 0x04, 0x78}, /* 110 'n' */
    {0x38, 0x44, 0x44, 0x44, 0x38}, /* 111 'o' */
    {0x7C, 0x14, 0x14, 0x14, 0x08}, /* 112 'p' */
    {0x08, 0x14, 0x14, 0x18, 0x7C}, /* 113 'q' */
    {0x7C, 0x08, 0x04, 0x04, 0x08}, /* 114 'r' */
    {0x48, 0x54, 0x54, 0x54, 0x20}, /* 115 's' */
    {0x04, 0x3F, 0x44, 0x40, 0x20}, /* 116 't' */
    {0x3C, 0x40, 0x40, 0x20, 0x7C}, /* 117 'u' */
    {0x1C, 0x20, 0x40, 0x20, 0x1C}, /* 118 'v' */
    {0x3C, 0x40, 0x30, 0x40, 0x3C}, /* 119 'w' */
    {0x44, 0x28, 0x10, 0x28, 0x44}, /* 120 'x' */
    {0x0C, 0x50, 0x50, 0x50, 0x3C}, /* 121 'y' */
    {0x44, 0x64, 0x54, 0x4C, 0x44}, /* 122 'z' */
    {0x00, 0x08, 0x36, 0x41, 0x00}, /* 123 '{' */
    {0x00, 0x00, 0x7F, 0x00, 0x00}, /* 124 '|' */
    {0x00, 0x41, 0x36, 0x08, 0x00}, /* 125 '}' */
    {0x08, 0x04, 0x08, 0x10, 0x08}  /* 126 '~' */
};

/* SSD1306 128x64 initialization sequence stored in Flash */
static const unsigned char oled_init_seq[] PROGMEM = {
    0xAE,       /* Display OFF */
    0xD5, 0x80, /* Set display clock divide ratio */
    0xA8, 0x3F, /* Set multiplex ratio (64 rows) */
    0xD3, 0x00, /* Set display offset to 0 */
    0x40,       /* Set start line to 0 */
    0x8D, 0x14, /* Enable internal charge pump */
    0x20, 0x02, /* Set Page Addressing Mode */
    0xA1,       /* Segment remap (normal horizontal) */
    0xC8,       /* COM scan direction (normal vertical) */
    0xDA, 0x12, /* COM pins configuration for 128x64 */
    0x81, 0xCF, /* Set contrast */
    0xD9, 0xF1, /* Set pre-charge period */
    0xDB, 0x40, /* Set VCOMH deselect level */
    0xA4,       /* Output follows GDDRAM content */
    0xA6,       /* Normal (non-inverted) display */
    0xAF        /* Display ON */
};

/* --- Private Bare-Metal TWI (I2C) Layer for ATmega328P --- */

static unsigned char twi_wait(void)
{
    unsigned int timeout = TWI_TIMEOUT;

    while (!(TWCR & (1 << TWINT))) {
        if (--timeout == 0U) {
            return 0U;
        }
    }
    return 1U;
}

static void twi_init(void)
{
    /* Ensure TWI module is powered on (ATmega328P uses PRR, bit PRTWI) */
    PRR &= (unsigned char)~(1 << PRTWI);

    /* Enable internal pull-ups on PC4 (SDA) and PC5 (SCL) */
    PORTC |= (unsigned char)((1 << PORTC4) | (1 << PORTC5));

    /* Set prescaler = 1 and calculate bit rate register */
    TWSR = 0x00U;
    TWBR = (unsigned char)(((F_CPU / OLED_I2C_FREQ) - 16UL) / 2UL);

    /* Enable TWI hardware (overrides PC4/PC5 GPIO) */
    TWCR = (unsigned char)(1 << TWEN);
}

static unsigned char twi_start(unsigned char addr_write)
{
    TWCR = (unsigned char)((1 << TWINT) | (1 << TWSTA) | (1 << TWEN));
    if (!twi_wait()) {
        return 0U;
    }

    TWDR = addr_write;
    TWCR = (unsigned char)((1 << TWINT) | (1 << TWEN));
    return twi_wait();
}

static unsigned char twi_write(unsigned char data)
{
    TWDR = data;
    TWCR = (unsigned char)((1 << TWINT) | (1 << TWEN));
    return twi_wait();
}

static void twi_stop(void)
{
    unsigned int timeout = TWI_TIMEOUT;

    TWCR = (unsigned char)((1 << TWINT) | (1 << TWSTO) | (1 << TWEN));
    while (TWCR & (1 << TWSTO)) {
        if (--timeout == 0U) {
            break;
        }
    }
}

static void oled_cmd(unsigned char cmd)
{
    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_CMD);
        twi_write(cmd);
    }
    twi_stop();
}

/* --- Public OLED API --- */

void oled_init(void)
{
    unsigned char i;
    unsigned char count;

    twi_init();

    count = (unsigned char)sizeof(oled_init_seq);
    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_CMD);
        for (i = 0U; i < count; i++) {
            twi_write(pgm_read_byte(&oled_init_seq[i]));
        }
    }
    twi_stop();

    oled_clear();
}

void oled_set_cursor(unsigned char page, unsigned char col)
{
    unsigned char shifted_col;

    if (page >= OLED_PAGES) {
        page = (unsigned char)(OLED_PAGES - 1U);
    }
    if (col >= OLED_WIDTH) {
        col = (unsigned char)(OLED_WIDTH - 1U);
    }

    shifted_col = (unsigned char)(col + OLED_COL_OFFSET);

    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_CMD);
        twi_write((unsigned char)(0xB0U | (page & 0x07U)));
        twi_write((unsigned char)(0x00U | (shifted_col & 0x0FU)));
        twi_write((unsigned char)(0x10U | ((shifted_col >> 4) & 0x0FU)));
    }
    twi_stop();
}

void oled_clear_page(unsigned char page)
{
    unsigned char col;

    oled_set_cursor(page, 0U);
    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_DATA);
        for (col = 0U; col < OLED_WIDTH; col++) {
            twi_write(0x00U);
        }
    }
    twi_stop();
}

void oled_clear(void)
{
    unsigned char page;

    for (page = 0U; page < OLED_PAGES; page++) {
        oled_clear_page(page);
    }
    oled_set_cursor(0U, 0U);
}

void oled_fill_area(unsigned char page, unsigned char col,
                    unsigned char width, unsigned char pattern)
{
    unsigned char i;

    oled_set_cursor(page, col);
    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_DATA);
        for (i = 0U; i < width; i++) {
            twi_write(pattern);
        }
    }
    twi_stop();
}

void oled_putc(char c)
{
    unsigned char idx;
    unsigned char i;

    if (c < 32 || c > 126) {
        c = '?';
    }

    idx = (unsigned char)(c - 32);

    if (twi_start((unsigned char)(OLED_I2C_ADDR << 1))) {
        twi_write(OLED_CTRL_DATA);
        for (i = 0U; i < 5U; i++) {
            twi_write(pgm_read_byte(&font5x7[idx][i]));
        }
        twi_write(0x00U); /* 1-pixel horizontal spacing between characters */
    }
    twi_stop();
}

void oled_puts(const char *str)
{
    while (*str != '\0') {
        oled_putc(*str);
        str++;
    }
}

void oled_put_uint(unsigned int value)
{
    char buf[6];
    unsigned char i = 0U;

    if (value == 0U) {
        oled_putc('0');
        return;
    }

    while (value > 0U && i < 5U) {
        buf[i++] = (char)('0' + (value % 10U));
        value /= 10U;
    }

    while (i > 0U) {
        oled_putc(buf[--i]);
    }
}

void oled_contrast(unsigned char level)
{
    oled_cmd(0x81U);
    oled_cmd(level);
}

void oled_invert(unsigned char enable)
{
    oled_cmd(enable ? 0xA7U : 0xA6U);
}

void oled_power(unsigned char on)
{
    oled_cmd(on ? 0xAFU : 0xAEU);
}