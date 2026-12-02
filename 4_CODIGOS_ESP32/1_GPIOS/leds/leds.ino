#include <Arduino.h>
#include <math.h>

const uint8_t DAC_PIN = 25;         // GPIO 25 (DAC1) o GPIO 26 (DAC2)
const uint16_t NUM_MUESTRAS = 200;  // Resolución horizontal (muestras por ciclo)
const float FRECUENCIA_HZ = 1.0;    // Frecuencia deseada en Hz

// Intervalo entre muestras en microsegundos: (1,000,000 us / 1 Hz) / 200 = 5000 us
const unsigned long INTERVALO_US = (unsigned long)(1000000.0 / (FRECUENCIA_HZ * NUM_MUESTRAS));

uint8_t tablaSeno[NUM_MUESTRAS];
uint16_t indice = 0;
unsigned long ultimoTiempoUs = 0;

void setup() {
  // Precalcular la tabla de 8 bits (0 a 255 -> 0V a 3.3V)
  for (uint16_t i = 0; i < NUM_MUESTRAS; i++) {
    float angulo = (2.0f * PI * i) / NUM_MUESTRAS;
    tablaSeno[i] = (uint8_t)roundf(127.5f + 127.5f * sinf(angulo));
  }

  ultimoTiempoUs = micros();
}

void loop() {
  unsigned long ahoraUs = micros();

  if (ahoraUs - ultimoTiempoUs >= INTERVALO_US) {
    ultimoTiempoUs += INTERVALO_US;      // Evita deriva acumulada
    dacWrite(DAC_PIN, tablaSeno[indice]);

    indice++;
    if (indice >= NUM_MUESTRAS) {
      indice = 0;
    }
  }
}