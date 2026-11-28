#ifndef MODULE_H
#define MODULE_H

#include "dipswitch.h"
#include "led.h"
#include "BKA30D.h"

class Module
{
public:
    Module();
    void init();
    void update();

private:
    Dipswitch _dip;
    Led _led;

    BKA30D _bka30d_1;
    BKA30D _bka30d_2;
    BKA30D _bka30d_3;
    BKA30D _bka30d_4;

    uint _Address;

    void setupI2C();
    void onReceive();
    void processCommand();
};

#endif // MODULE_H