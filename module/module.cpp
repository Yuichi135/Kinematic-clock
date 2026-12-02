#include "module.h"
#include "i2c.h"

using namespace Protocol;

Module *Module::_instance = nullptr;

Module::Module()
    : _dip(Pins::SWITCH_PINS, sizeof(Pins::SWITCH_PINS)),
      _led(Pins::LED_PIN),
      _bka30d_1(Pins::BKA30D_G_PINS, Pins::BKA30D_H_PINS),
      _bka30d_2(Pins::BKA30D_E_PINS, Pins::BKA30D_F_PINS),
      _bka30d_3(Pins::BKA30D_C_PINS, Pins::BKA30D_D_PINS),
      _bka30d_4(Pins::BKA30D_A_PINS, Pins::BKA30D_B_PINS),
      _connected(false),
      _link(Wire1)
{
    _dip.begin();
    _led.begin();

    _led.pulse(250);
}

void Module::init()
{
    _address = _dip.readValue() + 16; // Switches range from 0 - 31, I2C addresses below 0x08 are reserved

    pinMode(Pins::AX12017_RESET1_PIN, OUTPUT);
    pinMode(Pins::AX12017_RESET2_PIN, OUTPUT);
    digitalWrite(Pins::AX12017_RESET1_PIN, HIGH);
    digitalWrite(Pins::AX12017_RESET2_PIN, HIGH);

    setupI2C();
}

void Module::update()
{
    _bka30d_1.run();
    _bka30d_2.run();
    _bka30d_3.run();
    _bka30d_4.run();
}

void Module::setupI2C()
{
    _instance = this;
    delay(10);

    // Set I2C pins & address
    Wire1.setSDA(Pins::I2C_SDA_PIN);
    Wire1.setSCL(Pins::I2C_SCL_PIN);
    Wire1.begin(_address);
    Wire1.onReceive(onReceiveStatic);
}

void Module::onReceiveStatic(int bytes)
{
    if (!_instance)
        return;

    _instance->onReceive(bytes);
}

void Module::onReceive(int bytes)
{
    if (bytes < 1)
        return;

    if (!_connected)
    {
        _connected = true;
        _led.off();
    }

    switch (_link.receiveType())
    {
    case MessageType::Led:
    {
        LedCommand msg;
        if (!_link.receive(msg))
            break;

        handleLed(msg);
        break;
    }
    case MessageType::Targets:
    {
        TargetCommand msg;
        if (!_link.receive(msg))
            break;

        handleTarget(msg);
        break;
    }
    case MessageType::SingleTarget:
    {
        SingleTargetCommand msg;
        if (!_link.receive(msg))
            break;

        handleSingleTarget(msg);
        break;
    };
    case MessageType::Limits:
    {
        LimitsCommand msg;
        if (!_link.receive(msg))
            break;
        handleLimits(msg);
        break;
    }
    }
}

void Module::handleLed(LedCommand cmd)
{
    if (!cmd.on)
    {
        _led.off();
        return;
    }

    if (cmd.pulseTime != 0)
        _led.pulse(cmd.pulseTime);
    else
        _led.on();
}

void Module::handleTarget(TargetCommand cmd)
{
    if (cmd.timeMs > 0)
    {
        _bka30d_1.moveTimed(cmd.motor1.positionA, cmd.motor1.positionB, cmd.timeMs);
        _bka30d_2.moveTimed(cmd.motor2.positionA, cmd.motor2.positionB, cmd.timeMs);
        _bka30d_3.moveTimed(cmd.motor3.positionA, cmd.motor3.positionB, cmd.timeMs);
        _bka30d_4.moveTimed(cmd.motor4.positionA, cmd.motor4.positionB, cmd.timeMs);
    }
    else
    {
        _bka30d_1.moveTo(cmd.motor1.positionA, cmd.motor1.positionB);
        _bka30d_2.moveTo(cmd.motor2.positionA, cmd.motor2.positionB);
        _bka30d_3.moveTo(cmd.motor3.positionA, cmd.motor3.positionB);
        _bka30d_4.moveTo(cmd.motor4.positionA, cmd.motor4.positionB);
    }
}

void Module::handleSingleTarget(SingleTargetCommand cmd)
{
    BKA30D &motor = getMotorByIndex(cmd.motorIndex);

    Serial.printf("Single target command: motorIndex=%d, positionA=%d, positionB=%d, timeMs=%d\n",
                  cmd.motorIndex, cmd.target.positionA, cmd.target.positionB, cmd.timeMs);

    if (cmd.timeMs > 0)
        motor.moveTimed(cmd.target.positionA, cmd.target.positionB, cmd.timeMs);
    else
        motor.moveTo(cmd.target.positionA, cmd.target.positionB);
}

void Module::handleLimits(LimitsCommand cmd)
{
    BKA30D &motor = getMotorByIndex(cmd.motorIndex);
    motor.setLimits(cmd.speed, cmd.acceleration);
}

BKA30D &Module::getMotorByIndex(uint8_t index)
{
    switch (index)
    {
    case 0:
        return _bka30d_1;
    case 1:
        return _bka30d_2;
    case 2:
        return _bka30d_3;
    case 3:
        return _bka30d_4;
    default:
        return _bka30d_1; // out of range
    }
}