#ifndef ESCALERA_H
#define ESCALERA_H
#include "led/Led.h"
#include "sensors/hc04.h"

class Escalera
{
private:
    Led ledAbajo;
    Led ledArriba;
    Hc04 sensor;
   
public:
   
     Escalera();
    void init();
    void loop();

    void controlLuzEscalera();
    void controlConDistancia(long distArriba, long distAbajo);
};




#endif