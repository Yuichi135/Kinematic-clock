#include <Arduino.h>
#include <Wire.h>
#include "i2c.h"

#define SDA 21
#define SCL 22

#define MAX_DEVICES 32

using namespace Protocol;

uint8_t addresses[MAX_DEVICES];
uint8_t deviceCount = 0;
I2CLink i2cLink(Wire);

void scanI2C();
template <typename T>
void sendToAll(const T &msg);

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
        char c = Serial.read();
        switch (c)
        {
        case '0':
            sendToAll(LedCommand{0, 0});
            break;
        case '1':
            sendToAll(LedCommand{1, 0});
            break;
        case '2':
            sendToAll(TargetCommand{{0, 0}, {0, 0}, {0, 0}, {0, 0}, 5000});
            break;
        case '3':
            TargetCommand cmd;
            cmd.motor1 = motorPositions{360, -360};
            cmd.motor2 = motorPositions{360, -360};
            cmd.motor3 = motorPositions{360, -360};
            cmd.motor4 = motorPositions{360, -360};
            cmd.timeMs = 5000;

            sendToAll(cmd);
            break;
        }
    }
}

void scanI2C()
{
    Serial.println("Scanning...");
    deviceCount = 0;
    addresses[MAX_DEVICES];

    for (uint8_t addr = 0x08; addr < 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
        {
            if (deviceCount > MAX_DEVICES)
                continue;

            addresses[deviceCount++] = addr;
            Serial.printf("Found 0x%02X\n", addr);
        }
        else if (err != 2)
            Serial.printf("Error %u at 0x%02X\n", err, addr);
    }
    Serial.printf("Found %d devices\n", deviceCount);
}

template <typename T>
void sendToAll(const T &msg)
{
    for (uint8_t i = 0; i < deviceCount; i++)
    {
        if (!i2cLink.send(addresses[i], msg))
            Serial.printf("Send to 0x%02X failed\n", addresses[i]);
    }
}