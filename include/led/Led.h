#ifndef LED_H
#define LED_H

class Led
{
private:
    int pin;
    unsigned long timerLED = 0;
    bool ledOn = false;


public:

    Led(int pinNumber) : pin(pinNumber) {}
    void init();
    void loop();

    void turnOnLED();
    void turnOffLED();
    void update();  
    
     bool isOn();

};



#endif