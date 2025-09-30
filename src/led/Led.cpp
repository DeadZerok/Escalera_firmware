#include "config/pines.h"
#include  "led/Led.h"
#include <Arduino.h>



void Led::init(){
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
}

void Led::loop(){

}

void Led::turnOnLED(){
  digitalWrite(pin, HIGH);
  ledOn = true;
  timerLED = millis() + TIEMPO_LED_ENCENDIDO;

}

void Led::turnOffLED(){
  digitalWrite(pin, LOW);
  ledOn = false;
}

void Led::update() {
  if (ledOn && millis() > timerLED) {
    turnOffLED();
    Serial.println("Apagado automático");
  }
}

bool Led::isOn() {
    return ledOn;
}