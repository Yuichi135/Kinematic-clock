#include <Arduino.h>
#include <Wire.h>
#include "i2c.h"

#define SDA 21
#define SCL 22

#define MAX_DEVICES 32

using namespace Protocol;

uint8_t addresses[MAX_DEVICES];
I2CLink i2cLink(Wire);

void scanI2C();

void setup()
{
    Serial.begin(115200);
    Wire.begin(SDA, SCL);
    delay(2000);
    scanI2C();
}

void loop()
{
    while (Serial.available())
    {
        int c = Serial.read();
        if (c != '0' && c != '1')
            continue;

        LedCommand msg{c == '1', 0};

        for (uint8_t i = 0; i < MAX_DEVICES; i++)
        {
            if (!i2cLink.send(addresses[i], msg))
                Serial.printf("Send to 0x%02X failed\n", addresses[i]);
        }
    }
}

void scanI2C()
{
    Serial.println("Scanning...");
    uint8_t found = 0;
    addresses[MAX_DEVICES];

    for (uint8_t addr = 0x08; addr < 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
        {
            if (found > MAX_DEVICES)
                continue;

            addresses[found++] = addr;
            Serial.printf("Found 0x%02X\n", addr);
        }
        else if (err != 2)
            Serial.printf("Error %u at 0x%02X\n", err, addr);
    }
    Serial.printf("Found %d devices\n", found);
}