#include "DHTesp.h"
#include <Wire.h>
// verificar em qual porta ligou o DHT
const int DHT_PIN = 15;


DHTesp dhtSensor;

const int TRIG_PIN = 2;   // escolha o pino do ESP32 onde ligou o TRIG
const int ECHO_PIN = 4;  // escolha o pino do ESP32 onde ligou o ECHO

void setup() {
  Serial.begin(115200);
  dhtSensor.setup(DHT_PIN, DHTesp::DHT11);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  TempAndHumidity data = dhtSensor.getTempAndHumidity();

  
  Serial.print("Umidade: ");  
  Serial.println(data.humidity, 1); 
  Serial.print("Temp: ");  
  Serial.println(data.temperature, 0);  

  // ---------- Sensor Ultrassônico ----------
  long duration;
  float distanceCm;

  // Envia pulso TRIG
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Mede o tempo do pulso no ECHO
  duration = pulseIn(ECHO_PIN, HIGH);

  // Calcula distância em cm
  distanceCm = duration * 0.034 / 2;

  Serial.print("Distancia: ");
  Serial.print(distanceCm);
  Serial.println(" cm");

  Serial.println("-------------------");

  delay(2000);  
}



