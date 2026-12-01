#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "protocol.h"
#include "i2c.h"

using namespace Protocol;

class Controller
{
public:
    Controller();
    void init();
    void update();

private:
    static constexpr uint8_t _maxDevices = 32;
    static constexpr uint8_t _sdaPin = 21;
    static constexpr uint8_t _sclPin = 22;

    I2CLink _i2cLink;
    uint8_t _deviceCount;
    uint8_t _addresses[_maxDevices];

    void scanI2C();

    template <typename T>
    void sendToAll(const T &msg);
};

#endif // CONTROLLER_H