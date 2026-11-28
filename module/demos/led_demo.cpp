#include <Arduino.h>
#include "../led.h"
#include "../pins.h"

Led led = Led(Pins::LED_PIN);

void setup()
{
    Serial.begin(115200);

    led.begin();
    led.pulse(500);
}

void loop()
{
    while (Serial.available() > 0)
    {
        char c = Serial.read();
        switch (c)
        {
        case '0':
            led.off();
            Serial.println("LED off");
            break;
        case '1':
            led.on();
            Serial.println("LED on");
            break;
        case '2':
            led.pulse(500);
            Serial.println("LED pulse");
            break;
        default:
            break;
        }
    }
}