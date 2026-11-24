#ifndef PINS_H
#define PINS_H

#include <stdint.h>

namespace Pins
{
    // Dip switch
    constexpr uint8_t SWITCH_PINS[] = {22, 21, 20, 19, 18};

    // LED
    constexpr uint8_t LED_PIN = 28;
}

#endif // PINS_H