#include <Wire.h>
#include "../pins.h"
#include "i2c.h"

using namespace Protocol;

I2CLink link(Wire1);

void onReceive(int len)
{
    if (len < 1)
        return;

    switch (link.receiveType())
    {
    case MessageType::Led:
    {
        LedCommand msg;
        if (!link.receive(msg))
            break;

        Serial.println("Received LED command: " + msg.on);
        digitalWrite(LED_BUILTIN, (msg.on) ? HIGH : LOW);
        break;
    };
    };
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);
    Wire1.setSDA(Pins::I2C_SDA_PIN);
    Wire1.setSCL(Pins::I2C_SCL_PIN);
    Wire1.begin(0x10);
    Wire1.onReceive(onReceive);
}

void loop()
{
}