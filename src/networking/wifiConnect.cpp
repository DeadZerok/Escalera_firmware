#include "networking/wifiConnect.h"
#include "config/conexiones.h"
#include <WiFi.h>


// hace el llamado a la conexion
void wifi::init(){
    connectWifi();
}

// Si la conexión se pierde, intentar reconectar.
void wifi::loop(){
    if(WiFi.status() != WL_CONNECTED){
        Serial.println("Se esta intentado estableser la conexion wifi nuevamente");
        connectWifi();
    }
}

void wifi::connectWifi(){
    Serial.print("Conectando a la red WiFi: ");
    Serial.println(WIFI_SSID);

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);    

 unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 10000) {
        delay(500);
        Serial.print(".");
    }

if (WiFi.status() == WL_CONNECTED) {
    Serial.println("");
    Serial.println("Wifi conectado correctamente");
    Serial.println("Direccion IP: ");
    Serial.println(WiFi.localIP());
     } else {
        Serial.println("");
        Serial.println("Error: no se pudo conectar a la red WiFi");
    }
    
}
