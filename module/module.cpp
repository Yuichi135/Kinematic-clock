#include "module.h"
#include "i2c.h"

using namespace Protocol;

Module *Module::_instance = nullptr;

Module::Module()
    : _dip(Pins::SWITCH_PINS, sizeof(Pins::SWITCH_PINS)),
      _led(Pins::LED_PIN),
      _motors{
          BKA30D(Pins::BKA30D_G_PINS, Pins::BKA30D_H_PINS),
          BKA30D(Pins::BKA30D_E_PINS, Pins::BKA30D_F_PINS),
          BKA30D(Pins::BKA30D_C_PINS, Pins::BKA30D_D_PINS),
          BKA30D(Pins::BKA30D_A_PINS, Pins::BKA30D_B_PINS)},
      _connected(false),
      _link(Wire1)
{
    randomSeed(rp2040.hwrand32());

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
    for (BKA30D &motor : _motors)
    {
        motor.run();
    }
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
    if (_transitionMode == Protocol::TransitionTime::TIMED)
    {
        for (int i = 0; i < MOTOR_COUNT; i++)
        {
            _motors[i].moveTimed(cmd.positions[i].positionA, cmd.positions[i].positionB, _transitionTime);
        }
    }
    else
    {
        for (int i = 0; i < MOTOR_COUNT; i++)
        {
            _motors[i].moveTo(cmd.positions[i].positionA, cmd.positions[i].positionB);
        }
    }
}

void Module::handleSingleTarget(SingleTargetCommand cmd)
{
    // Serial.printf("Single target command: motorIndex=%d, positionA=%d, positionB=%d\n",
    //               cmd.motorIndex, cmd.target.positionA, cmd.target.positionB);

    if (_transitionMode == Protocol::TransitionTime::TIMED)
        _motors[cmd.motorIndex].moveTimed(cmd.target.positionA, cmd.target.positionB, _transitionTime);
    else
        _motors[cmd.motorIndex].moveTo(cmd.target.positionA, cmd.target.positionB);
}

void Module::handleLimits(LimitsCommand cmd)
{
    _transitionTime = cmd.timeMs;

    for (BKA30D &motor : _motors)
    {
        motor.setLimits(cmd.speed, cmd.acceleration);
    }
}

void Module::handleBehaviour(BehaviourCommand cmd)
{
    _transitionMode = cmd.transition;

    for (BKA30D &motor : _motors)
    {
        motor.setDirection(cmd.transitionDirection, cmd.shuffleHands);
    }
}