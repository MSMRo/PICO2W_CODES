#ifndef KEYPAD_H
#define KEYPAD_H

/* Frecuencia por defecto si no esta definida en las macros de XC8 */
#ifndef F_CPU
#define F_CPU 8000000UL
#endif

/* Dimensiones del teclado 4x3 */
#define KEYPAD_ROWS        4U
#define KEYPAD_COLS        3U
#define KEYPAD_NO_KEY      '\0'
#define KEYPAD_DEBOUNCE_MS 20U

/* --- Configuracion de pines: 4 Filas (lateral derecho del teclado) --- */
#define KP_ROW0_DDR   DDRD
#define KP_ROW0_PORT  PORTD
#define KP_ROW0_BIT   PORTD2   /* Fila 0: 1, 2, 3 */

#define KP_ROW1_DDR   DDRD
#define KP_ROW1_PORT  PORTD
#define KP_ROW1_BIT   PORTD3   /* Fila 1: 4, 5, 6 */

#define KP_ROW2_DDR   DDRD
#define KP_ROW2_PORT  PORTD
#define KP_ROW2_BIT   PORTD4   /* Fila 2: 7, 8, 9 */

#define KP_ROW3_DDR   DDRD
#define KP_ROW3_PORT  PORTD
#define KP_ROW3_BIT   PORTD5   /* Fila 3: *, 0, # */

/* --- Configuracion de pines: 3 Columnas (parte inferior del teclado) --- */
#define KP_COL0_DDR   DDRB
#define KP_COL0_PORT  PORTB
#define KP_COL0_PIN   PINB
#define KP_COL0_BIT   PORTB0   /* Columna 0: 1, 4, 7, * */

#define KP_COL1_DDR   DDRB
#define KP_COL1_PORT  PORTB
#define KP_COL1_PIN   PINB
#define KP_COL1_BIT   PORTB1   /* Columna 1: 2, 5, 8, 0 */

#define KP_COL2_DDR   DDRB
#define KP_COL2_PORT  PORTB
#define KP_COL2_PIN   PINB
#define KP_COL2_BIT   PORTB2   /* Columna 2: 3, 6, 9, # */

/* Funciones publicas */
void keypad_init(void);
char keypad_scan(void);
char keypad_get_key(void);
char keypad_wait_key(void);

#endif /* KEYPAD_H */