#ifndef MODULE_H
#define MODULE_H

#include "dipswitch.h"
#include "led.h"
#include "BKA30D.h"
#include "i2c.h"
#include "protocol.h"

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

    uint _address;
    bool _connected;

    Protocol::I2CLink _link;
    static Module *_instance;
    static void onReceiveStatic(int bytes);

    void setupI2C();
    void onReceive(int bytes);
    void handleLed(Protocol::LedCommand cmd);
    void handleTarget(Protocol::TargetCommand cmd);
    void handleSingleTarget(Protocol::SingleTargetCommand cmd);
    void handleLimits(Protocol::LimitsCommand cmd);

    BKA30D &getMotorByIndex(uint8_t index);
};

#endif // MODULE_H