#include "controller.h"
#include "Wire.h"
#include "Arduino.h"
#include "i2c.h"

Controller::Controller() : _i2cLink(Wire), _deviceCount(0)
{
    Serial.println("Controller created");
}

void Controller::init()
{
    Serial.println("Initializing controller...");
    Wire.begin(_sdaPin, _sclPin);
    scanI2C();
}

void Controller::update()
{
}

void Controller::scanI2C()
{
    Serial.println("Scanning...");
    _deviceCount = 0;
    for (uint8_t i = 0; i < _maxDevices; ++i)
    {
        _addresses[i] = 0;
    }

    for (uint8_t addr = 0x08; addr < 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
        {
            if (_deviceCount > _maxDevices)
                continue;

            _addresses[_deviceCount++] = addr;
            Serial.printf("Found 0x%02X\n", addr);
        }
        else if (err != 2)
            Serial.printf("Error %u at 0x%02X\n", err, addr);
    }
    Serial.printf("Found %d devices\n", _deviceCount);
}

template <typename T>
void Controller::sendToAll(const T &msg)
{
    for (uint8_t i = 0; i < _deviceCount; i++)
    {
        if (!_i2cLink.send(_addresses[i], msg))
            Serial.printf("Failed to send message to device 0x%02X\n", _addresses[i]);
    }
}

template void Controller::sendToAll<Protocol::LimitsCommand>(const Protocol::LimitsCommand &);
template void Controller::sendToAll<Protocol::LedCommand>(const Protocol::LedCommand &);
template void Controller::sendToAll<Protocol::SingleTargetCommand>(const Protocol::SingleTargetCommand &);