#include "controller.h"
#include "Wire.h"
#include "Arduino.h"
#include "i2c.h"
#include "digit.h"

Controller::Controller() : _i2cLink(Wire), _deviceCount(0), _mode(MANUAL), _lastDisplayTime({0, 0, 0, 0, 0, 0, 0, 0, 0})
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
    if (_mode == MANUAL)
        return;

    tm now;
    if (!getLocalTime(&now, 100))
    {
        Serial.println("Failed to obtain time");
        return;
    }

    int hour = now.tm_hour;
    int minute = now.tm_min;
    int second = now.tm_sec;

    switch (_mode)
    {
    case DIGITAL_CLOCK:

        if (now.tm_hour == _lastDisplayTime.tm_hour && now.tm_min == _lastDisplayTime.tm_min)
            return;

        Serial.println("Updating display for digital clock mode");

        showDigit(hour, 0);
        showDigit(minute, 1);
        break;
    case ANALOG_CLOCK: // NO SWAPPING !!!

        if (now.tm_hour == _lastDisplayTime.tm_hour && now.tm_min == _lastDisplayTime.tm_min && now.tm_sec == _lastDisplayTime.tm_sec)
            return;

        int hourPos = ((hour % 12) * 3600 + minute * 60 + second) / 10;
        int minutePos = ((minute * 60 + second) * 6) / 5;

        Protocol::MotorPositions motorPos{minutePos, hourPos};
        sendToAll(Protocol::TargetCommand{motorPos, motorPos, motorPos, motorPos});
    }

    _lastDisplayTime = now;
}

void Controller::scanI2C()
{
    Serial.println("Scanning...");
    _deviceCount = 0;
    for (uint8_t i = 0; i < _maxDevices; ++i)
    {
        _addresses[i] = 0;
    }

    for (uint8_t addr = 0x10; addr <= 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
        {
            Serial.printf("Found 0x%02X", addr);
            // I only have 6 modules as of now, addresses SHOULD be 0x10-0x16 (0-6 on dip)
            if (_deviceCount >= _maxDevices)
                continue;

            _addresses[_deviceCount++] = addr;
            Serial.printf(" (added to list, total %d)\n", _deviceCount);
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
template void Controller::sendToAll<Protocol::BehaviourCommand>(const Protocol::BehaviourCommand &);
template void Controller::sendToAll<Protocol::LedCommand>(const Protocol::LedCommand &);
template void Controller::sendToAll<Protocol::SingleTargetCommand>(const Protocol::SingleTargetCommand &);
template void Controller::sendToAll<Protocol::TargetCommand>(const Protocol::TargetCommand &);

// position 0 = left half, position 1 = right half
void Controller::showDigit(uint8_t digit, uint8_t position)
{
    uint8_t firstDigit = digit / 10;
    uint8_t lastDigit = digit % 10;

    // THIS ASSUMES ADDRESSES ARE IN ORDER
    // 0x10 - 0x13 (front view)
    // 0x11 - 0x14
    // 0x12 - 0x15
    for (uint8_t i = 0; i < 6; i++)
    {
        uint8_t moduleAddress = (position == 0) ? _addresses[i / 2] : _addresses[i / 2 + 3];

        Protocol::SingleTargetCommand cmd;
        cmd.motorIndex = i % 2;
        cmd.target.positionA = digits[firstDigit][i][0] * microsteps;
        cmd.target.positionB = digits[firstDigit][i][1] * microsteps;

        Serial.printf("Sending digit %d to motor %d on address 0x%02X: A=%d, B=%d\n", firstDigit, i, moduleAddress, cmd.target.positionA, cmd.target.positionB);
        _i2cLink.send(moduleAddress, cmd);

        cmd.motorIndex = i % 2 + 2;
        cmd.target.positionA = digits[lastDigit][i][0] * microsteps;
        cmd.target.positionB = digits[lastDigit][i][1] * microsteps;

        Serial.printf("Sending digit %d to motor %d on address 0x%02X: A=%d, B=%d\n", lastDigit, i, moduleAddress, cmd.target.positionA, cmd.target.positionB);
        _i2cLink.send(moduleAddress, cmd);
    }
}

void Controller::setMode(DisplayMode mode)
{
    _mode = mode;

    switch (mode)
    {
    case DisplayMode::ANALOG_CLOCK:
        sendToAll(Protocol::BehaviourCommand{TransitionTime::ASAP, TransitionDirection::CLOSEST, false});
    case DisplayMode::DIGITAL_CLOCK:
        // Force fresh display update
        _lastDisplayTime = {0, 0, 0, 0, 0, 0, 0, 0, 0};
        break;
    default:
        break;
    }
}