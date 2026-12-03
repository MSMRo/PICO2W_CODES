# ATmega328P I2C OLED (128x64) ANSI C Library

A lightweight, bare-metal **ANSI C (C89)** driver for **128x64 I2C OLED** displays (SSD1306 / SH1106) designed for the **ATmega328P** in **MPLAB X IDE (XC8)**.

---

## 1. Key Features & Architecture

* **Zero-Framebuffer Design:** Uses the SSD1306 **Page Addressing Mode** to stream pixels directly to the display's GDDRAM, avoiding the 1,024-byte SRAM framebuffer overhead (crucial on the ATmega328P's 2 KB SRAM).
* **Flash-Stored Assets:** The full printable ASCII $5 \times 7$ font (`0x20` to `0x7E`) and initialization sequence are stored in Flash memory (`PROGMEM`).
* **Bare-Metal TWI (I2C):** Directly drives the ATmega328P hardware TWI registers (`PRR`, `TWBR`, `TWSR`, `TWCR`, `TWDR`) with built-in timeouts to prevent bus lockups if the display is disconnected.
* **Strict ANSI C (C89):** Uses standard C types (`unsigned char`, `unsigned int`), top-of-block declarations, and `/* ... */` comments for maximum compatibility with XC8.

---

## 2. Hardware Wiring (ATmega328P)

Connect the 4-pin I2C OLED module to the ATmega328P hardware TWI pins:

| OLED Pin | ATmega328P Pin | DIP-28 Pin # | Notes |
| :--- | :--- | :--- | :--- |
| **VCC** | 5V or 3.3V | Pin 7 | Check your OLED module's voltage rating |
| **GND** | GND | Pin 8 / 22 | Common ground |
| **SDA** | PC4 | Pin 27 | Requires $4.7\text{ k}\Omega$ pull-up to VCC |
| **SCL** | PC5 | Pin 28 | Requires $4.7\text{ k}\Omega$ pull-up to VCC |

---

## 3. Setup in MPLAB X IDE (XC8)

1. **Add Files:** Place `oled_i2c.h` and `oled_i2c.c` in your project directory.
   * Right-click **Header Files → Add Existing Item...** and select `oled_i2c.h`.
   * Right-click **Source Files → Add Existing Item...** and select `oled_i2c.c`.
2. **Define `F_CPU`:** Go to **Project Properties → XC8 Global Options → XC8 Compiler → Preprocessing and messages → Define macros** and add:
   ```text
   F_CPU=8000000UL
   ```
   *(Use `16000000UL` if running on a 16 MHz crystal.)*
3. **MCC Melody Compatibility:** If you use MCC Melody for other peripherals (e.g., ADC, Timers, UART), keep the MCC I2C/TWI driver **disabled** and ensure **PC4** and **PC5** are not configured as GPIO outputs in Pin Grid View.

---

## 4. Configuration Macros (`oled_i2c.h`)

You can customize the driver behavior by editing these `#define` values in `oled_i2c.h`:

| Macro | Default Value | Description |
| :--- | :--- | :--- |
| `F_CPU` | `8000000UL` | System clock frequency in Hz (used to calculate `TWBR`). |
| `OLED_I2C_ADDR` | `0x3CU` | 7-bit I2C slave address (`0x3C` or `0x3D`). |
| `OLED_I2C_FREQ` | `100000UL` | I2C SCL clock frequency in Hz ($100\text{ kHz}$ standard). |
| `OLED_WIDTH` | `128U` | Display width in pixels (columns `0` to `127`). |
| `OLED_PAGES` | `8U` | Number of 8-pixel-tall horizontal bands (pages `0` to `7`). |
| `OLED_COL_OFFSET` | `0U` | Column offset. Keep `0U` for **SSD1306**; set to `2U` for **SH1106** 1.3" displays. |

---

## 5. Display Coordinate System

Because the driver uses **Page Addressing Mode**:
* **Pages (`0` to `7`):** Divide the 64-pixel height into 8 horizontal rows, each 8 pixels tall.
* **Columns (`0` to `127`):** Represent the 128 horizontal pixel positions across each page.
* Each character rendered by `oled_putc()` is **6 pixels wide** (5 pixels for the glyph + 1 pixel of spacing), allowing up to **21 characters per line**.

---

## 6. API & Methods Reference

### Core Control Functions

#### `void oled_init(void)`
Initializes the ATmega328P TWI hardware, sends the SSD1306 startup sequence (enabling the internal charge pump and Page Addressing Mode), and clears the screen.
* **Parameters:** None.
* **Usage:** Call once at the start of `main()` before any other OLED function.

#### `void oled_clear(void)`
Clears all 8 pages of the display (writes `0x00` to all 1,024 bytes of GDDRAM) and resets the cursor to `(0, 0)`.
* **Parameters:** None.

#### `void oled_clear_page(unsigned char page)`
Clears a single 8-pixel-tall horizontal page across all 128 columns. Useful for updating one line of text without flickering the entire screen.
* **Parameters:**
  * `page`: Page index (`0` to `7`).

#### `void oled_set_cursor(unsigned char page, unsigned char col)`
Moves the OLED's internal write pointer to a specific page and column.
* **Parameters:**
  * `page`: Vertical page (`0` to `7`). Out-of-range values are clamped to `7`.
  * `col`: Horizontal pixel column (`0` to `127`). Out-of-range values are clamped to `127`.

---

### Text & Basic Graphics Functions

#### `void oled_putc(char c)`
Draws a single $5 \times 7$ ASCII character at the current cursor position, followed by a 1-pixel blank column. The cursor automatically advances by 6 columns.
* **Parameters:**
  * `c`: Printable ASCII character (`' '` to `'~'`). Unsupported characters are rendered as `'?'`.

#### `void oled_puts(const char *str)`
Draws a null-terminated C string starting at the current cursor position.
* **Parameters:**
  * `str`: Pointer to a null-terminated string (e.g., `"Temp: 25 C"`).
* **Note:** Does not automatically wrap to the next page; position the cursor with `oled_set_cursor()` before each line.

#### `void oled_put_uint(unsigned int value)`
Converts an unsigned 16-bit integer (`0` to `65535`) to decimal ASCII digits and prints it at the current cursor position without requiring `stdio.h` or `sprintf()`.
* **Parameters:**
  * `value`: Unsigned integer to display.
* **Tip:** When updating a changing number in place, print trailing spaces (e.g., `oled_puts("   ");`) to erase leftover digits when the number shrinks.

#### `void oled_fill_area(unsigned char page, unsigned char col, unsigned char width, unsigned char pattern)`
Fills a horizontal strip on a given page with a repeating 8-bit vertical pixel pattern. Ideal for drawing horizontal divider lines, progress bars, or clearing specific rectangular regions.
* **Parameters:**
  * `page`: Target page (`0` to `7`).
  * `col`: Starting column (`0` to `127`).
  * `width`: Number of columns to fill.
  * `pattern`: 8-bit vertical bitmask (`Bit 0` = top pixel of page, `Bit 7` = bottom pixel of page).
    * `0x00` = Erase area (all pixels OFF)
    * `0xFF` = Solid 8-pixel-tall bar (all pixels ON)
    * `0x08` = Thin 1-pixel horizontal line through the middle of the page

---

### Display Settings Functions

#### `void oled_contrast(unsigned char level)`
Adjusts the display brightness/contrast.
* **Parameters:**
  * `level`: Brightness value from `0x00` (dimmest) to `0xFF` (brightest). Default at startup is `0xCF`.

#### `void oled_invert(unsigned char enable)`
Toggles display pixel inversion.
* **Parameters:**
  * `enable`: `1` for inverted mode (lit background, dark text), `0` for normal mode (dark background, lit text).

#### `void oled_power(unsigned char on)`
Turns the OLED panel on or puts it into low-power sleep mode without losing GDDRAM contents.
* **Parameters:**
  * `on`: `1` to turn display ON, `0` to turn display OFF (sleep).

---

## 7. Complete Usage Example (`main.c`)

```c
#include "oled_i2c.h"
#include <util/delay.h>

int main(void)
{
    unsigned int reading = 0U;

    /* Initialize OLED and TWI */
    oled_init();

    /* Draw header and divider line */
    oled_set_cursor(0U, 16U);
    oled_puts("SENSOR MONITOR");
    oled_fill_area(1U, 0U, 128U, 0x08U);

    /* Static label on Page 3 */
    oled_set_cursor(3U, 0U);
    oled_puts("Value: ");

    while (1) {
        /* Update numeric value in place */
        oled_set_cursor(3U, 42U);
        oled_put_uint(reading);
        oled_puts("    ");

        /* Simple progress bar on Page 5 (width 0..100) */
        oled_fill_area(5U, 0U, (unsigned char)(reading % 101U), 0xFFU);
        oled_fill_area(5U, (unsigned char)(reading % 101U),
                       (unsigned char)(100U - (reading % 101U)), 0x00U);

        reading++;
        _delay_ms(200);
    }

    return 0;
}
```

---

## 8. Troubleshooting

* **Screen stays completely blank:**
  * Verify the OLED I2C address (`0x3C` vs `0x3D`) in `oled_i2c.h`.
  * Confirm `SDA` is on **PC4** and `SCL` is on **PC5** with pull-up resistors.
  * Check that `F_CPU` in XC8 matches your actual microcontroller/SimulIDE clock frequency.
* **Shifted or garbled pixels at the edges:**
  * If using a 1.3" **SH1106** display instead of a 0.96" **SSD1306**, change `OLED_COL_OFFSET` from `0U` to `2U` in `oled_i2c.h`.