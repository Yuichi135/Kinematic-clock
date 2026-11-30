#include <Arduino.h>
#include <Wire.h>

void setup()
{
    Serial.begin(115200);
    Wire.begin(21, 22);
    delay(2000);
}

void loop()
{
    Serial.println("Scanning...");
    for (uint8_t addr = 0x08; addr < 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
            Serial.printf("Found 0x%02X\n", addr);
        else if (err != 2)
            Serial.printf("Error %u at 0x%02X\n", err, addr);
    }
    delay(3000);
}