#include "config/conexiones.h"
#include "firabase/firabaseData.h"
#include "config/pines.h"

// --- Cliente SSL + AsyncClient ---
WiFiClientSecure ssl_client;
WiFiClientSecure stream_ssl_client;

// CORRECCIÓN: Definir el tipo AsyncClient primero
using AsyncClient = AsyncClientClass;

// Ahora sí crear las instancias
AsyncClient aClient(ssl_client);
AsyncClient streamClient(stream_ssl_client);

// --- Firebase ---
UserAuth user_auth(WEB_API_KEY, USER_EMAIL, USER_PASS, 3000);
FirebaseApp app;
RealtimeDatabase Database;

// Variable local para evitar escrituras redundantes
bool ultimoEstado = false;

void FirebaseManager::init()
{
    // Configurar clientes SSL
    ssl_client.setInsecure();
    stream_ssl_client.setInsecure();
    
    // Inicializar app
    initializeApp(aClient, app, getAuth(user_auth));
    
    // Esperar autenticación
    while (!app.ready())
    {
        app.loop();
        delay(200);
    }
    
    // Configurar database
    app.getApp<RealtimeDatabase>(Database);
    Database.url(DATABASE_URL);
    
    // Iniciar stream - SOLO escucha cambios (put, patch)
    streamClient.setSSEFilters("put,patch");
    Database.get(streamClient, "/led/estado", processStreamData, true, "ledStream");
    
    // Estado inicial DEL LED (hardware), sin escribir a Firebase
    digitalWrite(LED_ARRIBA, LOW);
    ultimoEstado = false;
}

void FirebaseManager::processStreamData(AsyncResult &aResult)
{
    // Sale si no hay resultado
    if (!aResult.isResult() || !aResult.available())
        return;

    RealtimeDatabaseResult &stream = aResult.to<RealtimeDatabaseResult>();
    
    // Solo procesa eventos de stream
    if (stream.isStream())
    {
        bool nuevoEstado = stream.to<bool>();
        
        // SOLO cambia el LED si el estado es DIFERENTE
        if (nuevoEstado != ultimoEstado)
        {
            digitalWrite(LED_ARRIBA, nuevoEstado ? HIGH : LOW);
            ultimoEstado = nuevoEstado;
            
            Serial.printf("LED cambiado a: %s\n", nuevoEstado ? "ON" : "OFF");
        }
        // Si el estado es igual, NO HACE NADA (eficiencia)
    }
}

void FirebaseManager::loop()
{
    // Solo mantiene la conexión
    app.loop();
}