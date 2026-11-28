#include "module.h"

Module::Module()
    : _dip(Pins::SWITCH_PINS, sizeof(Pins::SWITCH_PINS)),
      _led(Pins::LED_PIN),
      _bka30d_1(Pins::BKA30D_G_PINS, Pins::BKA30D_H_PINS),
      _bka30d_2(Pins::BKA30D_E_PINS, Pins::BKA30D_F_PINS),
      _bka30d_3(Pins::BKA30D_C_PINS, Pins::BKA30D_D_PINS),
      _bka30d_4(Pins::BKA30D_A_PINS, Pins::BKA30D_B_PINS)
{
    _dip.begin();
    _led.begin();

    _led.pulse(250);
}

void Module::init()
{
    _Address = _dip.readValue();

    pinMode(Pins::AX12017_RESET1_PIN, OUTPUT);
    pinMode(Pins::AX12017_RESET2_PIN, OUTPUT);
    digitalWrite(Pins::AX12017_RESET1_PIN, HIGH);
    digitalWrite(Pins::AX12017_RESET2_PIN, HIGH);

    return;
    setupI2C();

    // Wait for controller connection
    _led.off();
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
    // Set I2C pins & address
    return;
}

void Module::onReceive()
{
    // Callback
    return;
}

void Module::processCommand()
{
    // Go to positions
    return;
}