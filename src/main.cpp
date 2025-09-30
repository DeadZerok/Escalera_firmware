#include <Arduino.h>
#include "networking/wifiConnect.h"
#include "sensors/hc04.h"
#include "firabase/firabaseData.h"
#include "Escalera/escalera.h"

// Creamos los objetos 

wifi wificonnection;
FirebaseManager firebase;
Hc04 hc04;
Escalera escalera;

void setup() {
   
  Serial.begin(115200);
  delay(2000);

  Serial.println("Iniciando programa...");

  wificonnection.init();
  firebase.init();

  hc04.init();

  escalera.init();
}

void loop() {

  // Revisa la conexión WiFi
    wificonnection.loop();

    if (WiFi.status() == WL_CONNECTED) {
    firebase.loop();
    }
    hc04.loop();
    escalera.loop();

}
