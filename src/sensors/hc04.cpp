#include "sensors/hc04.h"
#include "config/pines.h"
#include <esp32-hal-gpio.h>
#include <Arduino.h>

void Hc04::init(){
    
    pinMode(TRIG_ABAJO, OUTPUT);
    pinMode(ECHO_ABAJO, INPUT);
    pinMode(TRIG_ARRIBA, OUTPUT);
    pinMode(ECHO_ARRIBA, INPUT);
}

void Hc04::loop(){
    monitor();
    delay(1000);
}

long Hc04::readDistance(int trigPin, int echopin){
    digitalWrite(trigPin, LOW);
    delayMicroseconds(5);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(20);
    digitalWrite(trigPin, LOW);
    long duration = pulseIn(echopin, HIGH, 30000);
    long distance = duration * 0.034 / 2;
    return distance;

}

void Hc04::monitor(){
    // long distAbajo = Hc04::readDistance(TRIG_ABAJO, ECHO_ABAJO);
    long distArriba = readDistance(TRIG_ARRIBA, ECHO_ARRIBA);

    // Serial.print("Distancia Abajo: ");
    // Serial.print(distAbajo);
    // Serial.print(" cm | ");
    Serial.print("Distancia Arriba: ");
    Serial.print(distArriba);
    Serial.println(" cm");
}