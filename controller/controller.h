#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "i2c.h"
#include "time.h"

using namespace Protocol;

class Controller
{
public:
    enum DisplayMode
    {
        DIGITAL_CLOCK,
        ANALOG_CLOCK,
        MANUAL
    };

    static constexpr uint microsteps = 12;

    Controller();
    void init();
    void update();

    template <typename T>
    void sendToAll(const T &msg);
    void scanI2C();

    void showDigit(uint8_t digit, uint8_t position);
    void setMode(DisplayMode mode);

private:
    static constexpr uint8_t _maxDevices = 6;
    static constexpr uint8_t _sdaPin = 21;
    static constexpr uint8_t _sclPin = 22;

    I2CLink _i2cLink;
    uint8_t _deviceCount;
    uint8_t _addresses[_maxDevices];

    DisplayMode _mode;
    tm _lastDisplayTime;
};

#endif // CONTROLLER_H