#include <Arduino.h>
const int TRIG_PIN = 5;   // GPIO5 (D1 en algunos boards)
const int ECHO_PIN = 18;  // GPIO18 (D18)
const char ledPinRed = 12; // GPIO2 (D4) para el LED rojo
const char ledPinBlue = 14; // GPIO27 (D27) para el LED azul
const char ledPinGreen = 27; // GPIO14 (D5) para el LED verde

const float SOUND_SPEED = 0.034;  // cm/µs
const unsigned long TIMEOUT = 30000;  // microsegundos

void setup() {
  Serial.begin(115200);   //Borrable para pruebas
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(ledPinRed, OUTPUT);
  pinMode(ledPinBlue, OUTPUT);
  pinMode(ledPinGreen, OUTPUT);
}

float medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  unsigned long duracion = pulseIn(ECHO_PIN, HIGH, TIMEOUT);
  float distancia = duracion * SOUND_SPEED / 2.0;
  return distancia;
}

void loop() {
  // Medir distancia
  float distancia = medirDistancia(); 
  Serial.print("Distancia: "); //Borrable para pruebas
  Serial.print(distancia);//Borrable para pruebas
  Serial.println(" cm");  //Borrable para pruebas

  
  if(distancia < 10) {
    digitalWrite(ledPinRed, HIGH);   // Enciende el LED rojo
    digitalWrite(ledPinBlue, LOW);   // Apaga el LED azul
    digitalWrite(ledPinGreen, LOW);  // Apaga el LED verde
  }else if(distancia >= 10 && distancia < 20) {
    digitalWrite(ledPinBlue, HIGH);  // Enciende el LED azul
    digitalWrite(ledPinRed, LOW);    // Apaga el LED rojo
    digitalWrite(ledPinGreen, LOW);  // Apaga el LED verde
  }else if(distancia >= 20 && distancia < 30) {
    digitalWrite(ledPinGreen, HIGH); // Enciende el LED verde
    digitalWrite(ledPinRed, LOW);    // Apaga el LED rojo
    digitalWrite(ledPinBlue, LOW);   // Apaga el LED azul
  }else {
    digitalWrite(ledPinRed, LOW);    // Apaga el LED rojo
    digitalWrite(ledPinBlue, LOW);   // Apaga el LED azul
    digitalWrite(ledPinGreen, LOW);  // Apaga el LED verde
  }
  delay(500);  // Espera medio segundo entre mediciones
}

