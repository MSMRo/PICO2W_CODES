void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(22, OUTPUT);
}

// the loop function runs over and over again forever
void loop() {
  digitalWrite(22, HIGH);  // change state of the LED by setting the pin to the HIGH voltage level
  delay(100);                      // wait for a second
  digitalWrite(22, LOW);   // change state of the LED by setting the pin to the LOW voltage level
  delay(100);                      // wait for a second
}
