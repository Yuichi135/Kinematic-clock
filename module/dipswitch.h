#ifndef DIPSWITCH_H
#define DIPSWITCH_H

#include <Arduino.h>

// Only supports up to a 5 position dip switch.

class Dipswitch
{
private:
    uint8_t pins[5];
    uint8_t numPins;

public:
    Dipswitch(const uint8_t *switchPins, uint8_t count);
    void begin();
    uint8_t readValue();
};

#endif