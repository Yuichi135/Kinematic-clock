#ifndef PINS_H
#define PINS_H

#include <stdint.h>

struct MotorPins
{
    uint8_t stepPin;
    uint8_t dirPin;
};

namespace Pins
{
    // Dip switch
    constexpr uint8_t SWITCH_PINS[] = {22, 21, 20, 19, 18};

    // LED
    constexpr uint8_t LED_PIN = 28;

    // I2C
    constexpr uint8_t I2C_SDA_PIN = 26;
    constexpr uint8_t I2C_SCL_PIN = 27;

    // BKA30D
    constexpr MotorPins BKA30D_A_PINS = {0, 1};
    constexpr MotorPins BKA30D_B_PINS = {2, 3};
    constexpr MotorPins BKA30D_C_PINS = {4, 5};
    constexpr MotorPins BKA30D_D_PINS = {6, 7};

    constexpr uint8_t AX12017_RESET1_PIN = 16;
    constexpr uint8_t AX12017_RESET2_PIN = 17;
}

#endif // PINS_H