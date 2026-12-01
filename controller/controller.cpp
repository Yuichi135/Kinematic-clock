#include "controller.h"
#include "Wire.h"
#include "Arduino.h"

Controller::Controller() : _i2cLink(Wire), _deviceCount(0)
{
}

void Controller::init()
{
    Wire.begin(_sdaPin, _sclPin);
    scanI2C();
}

void Controller::update()
{
    while (Serial.available())
    {
        char c = Serial.read();
        switch (c)
        {
        case '0':
            sendToAll(LedCommand{0, 0});
            break;
        case '1':
            sendToAll(LedCommand{1, 0});
            break;
        case '2':
            sendToAll(TargetCommand{{0, 0}, {0, 0}, {0, 0}, {0, 0}, 5000});
            break;
        case '3':
            TargetCommand cmd;
            cmd.motor1 = motorPositions{360, -360};
            cmd.motor2 = motorPositions{360, -360};
            cmd.motor3 = motorPositions{360, -360};
            cmd.motor4 = motorPositions{360, -360};
            cmd.timeMs = 5000;

            sendToAll(cmd);
            break;
        }
    }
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
            Serial.printf("Send to 0x%02X failed\n", _addresses[i]);
    }
}