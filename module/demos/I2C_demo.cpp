#include <Wire.h>
#include "../pins.h"

void onReceive(int len)
{
    while (Wire1.available())
        Wire1.read();
}

void onRequest()
{
    Wire1.write(0x42);
}

void setup()
{
    Serial.begin(115200);
    pinMode(LED_BUILTIN, OUTPUT);
    Wire1.setSDA(Pins::I2C_SDA_PIN);
    Wire1.setSCL(Pins::I2C_SCL_PIN);
    Wire1.begin(0x10);
    Wire1.onReceive(onReceive);
    Wire1.onRequest(onRequest);
}

void loop()
{
    digitalWrite(LED_BUILTIN, !digitalRead(LED_BUILTIN));
    delay(500);
}