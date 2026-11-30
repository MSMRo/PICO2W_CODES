/*
El ejercicio consiste en un un semaforo que demora 5 segundos en pasar de los estados verde, amarillo y rojo.
Hay 2 botones, cada boton al ser presionado aumenta 1 seg,y el otro boton disminuye 1 seg en pasar al siguiente estado.
*/
#include <stdint.h>

#define LED_RED 15
#define LED_GREEN 14
#define LED_YELLOW LED_BUILTIN  //25
#define PIN_BACK 9
#define PIN_CONFIRM 10

enum Estados {VERDE, AMARILLO, ROJO};
Estados estado;

// # Variables para calcular el tiempo
unsigned long tiempo_trans, tiempo_actual;
uint8_t out_led_aux;
uint8_t count=0;
uint8_t top_red, top_green, top_yellow;

void setup() {
  // # Configuramos los pines 
  // ## pines de salida
  pinMode(LED_RED,OUTPUT);
  pinMode(LED_GREEN,OUTPUT);
  pinMode(LED_YELLOW,OUTPUT);

  digitalWrite(LED_RED, LOW);
  digitalWrite(LED_GREEN, LOW);
  digitalWrite(LED_YELLOW, LOW);

  // ## pines de entrada
  pinMode(PIN_BACK,INPUT);
  pinMode(PIN_CONFIRM,INPUT);

  Serial.begin(115200);
  while(!Serial);
  Serial.println("Inicio de ejercicio de Maquinas de estado\nautor: Moises Meza");

  // # Inicializamos el estado
  estado = VERDE;
  
  // # inicializamos variables
  out_led_aux=0;
  top_red=5;
  top_green=5;
  top_yellow=5;
  //delay(1000);

  tiempo_actual = millis();
  tiempo_trans=0;
}

void loop() {
  // # Gestionar el tiempo

  if((tiempo_actual - tiempo_trans) >=1000){
    tiempo_trans = tiempo_actual; // Reset timer ONLY when 1s has passed
    count++;
    
    //out_led_aux ^= 1;
    //digitalWrite(LED_RED, out_led_aux? HIGH:LOW);
    //digitalWrite(LED_GREEN, out_led_aux? HIGH:LOW);
    //digitalWrite(LED_YELLOW, out_led_aux? HIGH:LOW);
    //Serial.print(count++);
    Serial.printf("ESTADO: %s, CONTEO: %d, TOP: %d\n", estado==0?"VERDE": estado==1?"AMARILLO":"ROJO",  count, estado==0?top_green: estado==1?top_yellow:top_red);
    //Serial.printf(" %s\n", out_led_aux? "HIGH":"LOW");
    
  }

  // # Maquina de estados
  switch(estado){
    case VERDE:
      digitalWrite(LED_RED, LOW);
      digitalWrite(LED_GREEN, HIGH);
      digitalWrite(LED_YELLOW, LOW);

      if(digitalRead(PIN_BACK)!=0){
        delay(100);
        top_green--;
      }
      if(digitalRead(PIN_CONFIRM)!=0){
        delay(100);
        top_green++;
      }

      if(count>=top_green){
        estado=AMARILLO;
        count=0;
        top_green=5;
      }
      break;
    case AMARILLO:
      digitalWrite(LED_RED, LOW);
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_YELLOW, HIGH);

      if(digitalRead(PIN_BACK)!=0){
        delay(100);
        top_yellow--;
      }
      if(digitalRead(PIN_CONFIRM)!=0){
        delay(100);
        top_yellow++;
      }

      if(count>=top_yellow){
        estado=ROJO;
        count=0;
        top_yellow=5;
      }
      break;
    case ROJO:
      digitalWrite(LED_RED, HIGH);
      digitalWrite(LED_GREEN, LOW);
      digitalWrite(LED_YELLOW, LOW);

      if(digitalRead(PIN_BACK)!=0){
        delay(100);
        top_red--;
      }
      if(digitalRead(PIN_CONFIRM)!=0){
        delay(100);
        top_red++;
      }

      if(count>=top_red){
        estado=VERDE;
        count=0;
        top_red=5;
      }
      break;
  }
  tiempo_actual = millis();
}
