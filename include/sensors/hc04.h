#ifndef HC04_H
#define HC04_H

class Hc04{
    private:

    public:
        long readDistance(int trigPin, int echopin);
        void init();
        void loop();
        void monitor();
};


#endif