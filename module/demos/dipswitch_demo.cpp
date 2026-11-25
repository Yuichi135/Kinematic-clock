#include <Arduino.h>
#include "../dipswitch.h"
#include "../pins.h"

Dipswitch dipswitch = Dipswitch(Pins::SWITCH_PINS, sizeof(Pins::SWITCH_PINS));

void setup()
{
    Serial.begin(115200);
    dipswitch.begin();
}

void loop()
{
    uint8_t switchState = dipswitch.readValue();
    Serial.print("Switch state: ");
    Serial.print(switchState, BIN);
    Serial.println(" (" + String(switchState) + ")");
    delay(1000);
}