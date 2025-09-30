#ifndef DATABASEFIRE_H
#define DATABASEFIRE_H

#define ENABLE_USER_AUTH
#define ENABLE_DATABASE

#include <Arduino.h>
#include <WiFiClientSecure.h>
#include <FirebaseClient.h>

// Declarar el tipo AsyncClient
using AsyncClient = AsyncClientClass;

// Declaraciones externas
extern WiFiClientSecure ssl_client;
extern WiFiClientSecure stream_ssl_client;
extern AsyncClient aClient;
extern AsyncClient streamClient;
extern UserAuth user_auth;
extern FirebaseApp app;
extern RealtimeDatabase Database;

class FirebaseManager
{
public:
    void init();
    void loop();
    
private:
    static void processStreamData(AsyncResult &aResult);
};

#endif