#include "oled_i2c.h"
#include "keypad.h"

int main(void)
{
    char key;
    unsigned char col = 0U;

    oled_init();
    keypad_init();

    oled_set_cursor(0U, 0U);
    oled_puts("Teclado 4x3:");
    oled_fill_area(1U, 0U, 128U, 0x08U);
    oled_set_cursor(3U, 0U);

    while (1) {
        key = keypad_get_key();

        if (key != KEYPAD_NO_KEY) {
            if (key == '*') {
                /* Limpiar linea de entrada */
                oled_clear_page(3U);
                col = 0U;
                oled_set_cursor(3U, col);
            } else if (key == '#') {
                /* Confirmar entrada */
                oled_clear_page(5U);
                oled_set_cursor(5U, 0U);
                oled_puts("OK!");
            } else {
                /* Mostrar caracter presionado (max 21 caracteres de 6 px) */
                if (col <= 120U) {
                    oled_set_cursor(3U, col);
                    oled_putc(key);
                    col = (unsigned char)(col + 6U);
                }
            }
        }
    }

    return 0;
}