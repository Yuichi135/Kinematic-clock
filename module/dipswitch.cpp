#include "dipswitch.h"

Dipswitch::Dipswitch(const uint8_t *switchPins, uint8_t count)
{
    numPins = count > 5 ? 5 : count;
    for (uint8_t i = 0; i < numPins; i++)
    {
        pins[i] = switchPins[i];
    }
}

void Dipswitch::begin()
{
    for (uint8_t i = 0; i < numPins; i++)
    {
        pinMode(pins[i], INPUT_PULLUP);
    }
}

uint8_t Dipswitch::readValue()
{
    uint8_t value = 0;
    for (uint8_t i = 0; i < numPins; i++)
    {
        if (digitalRead(pins[i]) == LOW)
        {
            value |= (1 << i);
        }
    }
    return value;
}