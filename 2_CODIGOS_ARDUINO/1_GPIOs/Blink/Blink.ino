#include <stdint.h>

constexpr uint8_t BTN_CONFIRM_PIN = 9;
constexpr uint8_t BTN_BACK_PIN    = 10;

char msg[50];
// the setup function runs once when you press reset or power the board
void setup() {
  Serial.begin(115200);
  while(!Serial);
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BTN_CONFIRM_PIN, INPUT);
  pinMode(BTN_BACK_PIN, INPUT);
}

// the loop function runs over and over again forever
void loop() {

  sprintf(msg, "Valores de los botones:\r\n\tCONFIRM: %d, BACK: %d", digitalRead(BTN_CONFIRM_PIN), digitalRead(BTN_BACK_PIN));
  Serial.println(msg);

  delay(500);
}
