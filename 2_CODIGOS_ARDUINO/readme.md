# Códigos usando arduino IDE

Como hardware tenemos una raspberry pi pico 2w + un modulo HW-787AB que es un módulo que contiene una pantalla OLEC i2c (0x3C), un encoder y 2 botones.

![](https://manuals.plus/ae/3256812024178410/images/S61466a915fd64d3c9fc65d74bd649d7bW.jpg)

![](./imgs/tabla_oled_encoder.png)

## Librerias para su uso

- Adafruit SSD1306 Library: For controlling the OLED display.
- Adafruit GFX Library: A core graphics library required by SSD1306.
- Rotary Encoder Library: For reading the rotary encoder

```cpp
// ======================== Pin Definitions ========================
constexpr uint I2C_SDA_PIN     = 4;
constexpr uint I2C_SCL_PIN     = 5;
constexpr uint ENC_A_PIN       = 6;
constexpr uint ENC_B_PIN       = 7;
constexpr uint ENC_PUSH_PIN    = 8;
constexpr uint BTN_CONFIRM_PIN = 9;
constexpr uint BTN_BACK_PIN    = 10;
```