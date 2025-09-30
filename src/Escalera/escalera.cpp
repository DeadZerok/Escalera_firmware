#include "config/pines.h"
#include "Escalera/escalera.h"
#include "led/Led.h"
#include <Arduino.h>


Escalera::Escalera(): ledArriba(LED_ARRIBA), ledAbajo(LED_ABAJO){}


void Escalera::init(){
    ledAbajo.init();
    ledArriba.init();
};

void Escalera::loop(){
    controlLuzEscalera();
    
};



void Escalera::controlLuzEscalera(){
   // long distAbajo = sensor.readDistance(TRIG_ABAJO, ECHO_ABAJO);
    long distArriba = sensor.readDistance(TRIG_ARRIBA, ECHO_ARRIBA);

    // if (distAbajo < UMBRAL_ABAJO) {
    //     ledAbajo.turnOnLED();
    // }else{
    //     ledAbajo.turnOffLED();
    // }
    if (distArriba < UMBRAL_ARRIBA) {
    if (!ledArriba.isOn()) {  // ahora verificamos con un método
        ledArriba.turnOnLED();
        Serial.println("Encendido");
    }
}

ledArriba.update(); // 👈 se encarga de apagar cuando corresponda

};

