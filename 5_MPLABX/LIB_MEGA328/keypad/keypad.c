#include <avr/io.h>
#include "keypad.h"
#include <util/delay.h>

/* Mapa de teclas 4x3 */
static const char keymap[KEYPAD_ROWS][KEYPAD_COLS] = {
    {'1', '2', '3'},
    {'4', '5', '6'},
    {'7', '8', '9'},
    {'*', '0', '#'}
};

/* Estado previo para detectar una sola pulsacion por tecla */
static char last_stable_key = KEYPAD_NO_KEY;

/* --- Funciones privadas de control de hardware --- */

static void row_set_low(unsigned char row)
{
    switch (row) {
        case 0U:
            KP_ROW0_PORT &= (unsigned char)~(1 << KP_ROW0_BIT);
            KP_ROW0_DDR  |= (unsigned char)(1 << KP_ROW0_BIT);
            break;
        case 1U:
            KP_ROW1_PORT &= (unsigned char)~(1 << KP_ROW1_BIT);
            KP_ROW1_DDR  |= (unsigned char)(1 << KP_ROW1_BIT);
            break;
        case 2U:
            KP_ROW2_PORT &= (unsigned char)~(1 << KP_ROW2_BIT);
            KP_ROW2_DDR  |= (unsigned char)(1 << KP_ROW2_BIT);
            break;
        case 3U:
            KP_ROW3_PORT &= (unsigned char)~(1 << KP_ROW3_BIT);
            KP_ROW3_DDR  |= (unsigned char)(1 << KP_ROW3_BIT);
            break;
        default:
            break;
    }
}

static void row_set_hiz(unsigned char row)
{
    switch (row) {
        case 0U:
            KP_ROW0_DDR  &= (unsigned char)~(1 << KP_ROW0_BIT);
            KP_ROW0_PORT &= (unsigned char)~(1 << KP_ROW0_BIT);
            break;
        case 1U:
            KP_ROW1_DDR  &= (unsigned char)~(1 << KP_ROW1_BIT);
            KP_ROW1_PORT &= (unsigned char)~(1 << KP_ROW1_BIT);
            break;
        case 2U:
            KP_ROW2_DDR  &= (unsigned char)~(1 << KP_ROW2_BIT);
            KP_ROW2_PORT &= (unsigned char)~(1 << KP_ROW2_BIT);
            break;
        case 3U:
            KP_ROW3_DDR  &= (unsigned char)~(1 << KP_ROW3_BIT);
            KP_ROW3_PORT &= (unsigned char)~(1 << KP_ROW3_BIT);
            break;
        default:
            break;
    }
}

static unsigned char col_is_low(unsigned char col)
{
    switch (col) {
        case 0U:
            return (unsigned char)((KP_COL0_PIN & (1 << KP_COL0_BIT)) == 0U);
        case 1U:
            return (unsigned char)((KP_COL1_PIN & (1 << KP_COL1_BIT)) == 0U);
        case 2U:
            return (unsigned char)((KP_COL2_PIN & (1 << KP_COL2_BIT)) == 0U);
        default:
            return 0U;
    }
}

/* --- API Publica --- */

void keypad_init(void)
{
    unsigned char r;

    /* Todas las filas en alta impedancia (entrada sin pull-up) */
    for (r = 0U; r < KEYPAD_ROWS; r++) {
        row_set_hiz(r);
    }

    /* Columnas como entrada con resistencia pull-up interna activada */
    KP_COL0_DDR  &= (unsigned char)~(1 << KP_COL0_BIT);
    KP_COL0_PORT |= (unsigned char)(1 << KP_COL0_BIT);

    KP_COL1_DDR  &= (unsigned char)~(1 << KP_COL1_BIT);
    KP_COL1_PORT |= (unsigned char)(1 << KP_COL1_BIT);

    KP_COL2_DDR  &= (unsigned char)~(1 << KP_COL2_BIT);
    KP_COL2_PORT |= (unsigned char)(1 << KP_COL2_BIT);

    last_stable_key = KEYPAD_NO_KEY;
}

char keypad_scan(void)
{
    unsigned char r;
    unsigned char c;
    char detected = KEYPAD_NO_KEY;

    for (r = 0U; r < KEYPAD_ROWS; r++) {
        row_set_low(r);
        _delay_us(5); /* Estabilizacion electrica y sincronizador de entrada AVR */

        for (c = 0U; c < KEYPAD_COLS; c++) {
            if (col_is_low(c)) {
                detected = keymap[r][c];
                break;
            }
        }

        row_set_hiz(r);

        if (detected != KEYPAD_NO_KEY) {
            break;
        }
    }

    return detected;
}

char keypad_get_key(void)
{
    char raw_key;
    char confirm_key;

    raw_key = keypad_scan();

    if (raw_key != last_stable_key) {
        _delay_ms(KEYPAD_DEBOUNCE_MS);
        confirm_key = keypad_scan();

        if (confirm_key == raw_key) {
            last_stable_key = confirm_key;
            if (confirm_key != KEYPAD_NO_KEY) {
                return confirm_key;
            }
        }
    }

    return KEYPAD_NO_KEY;
}

char keypad_wait_key(void)
{
    char key;

    do {
        key = keypad_get_key();
    } while (key == KEYPAD_NO_KEY);

    return key;
}