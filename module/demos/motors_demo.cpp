#include <Arduino.h>
#include "../pins.h"
#include "../BKA30D.h"

// While designing the PCB I forgot that in the final product the PCB would be flipped.
// That is why the pins are sort of reversed.

BKA30D bka30d_1{Pins::BKA30D_G_PINS, Pins::BKA30D_H_PINS};
BKA30D bka30d_2{Pins::BKA30D_E_PINS, Pins::BKA30D_F_PINS};
BKA30D bka30d_3{Pins::BKA30D_C_PINS, Pins::BKA30D_D_PINS};
BKA30D bka30d_4{Pins::BKA30D_A_PINS, Pins::BKA30D_B_PINS};

void setup()
{
    Serial.begin(115200);

    // Mandatory
    pinMode(Pins::AX12017_RESET1_PIN, OUTPUT);
    pinMode(Pins::AX12017_RESET2_PIN, OUTPUT);
    digitalWrite(Pins::AX12017_RESET1_PIN, HIGH);
    digitalWrite(Pins::AX12017_RESET2_PIN, HIGH);

    bka30d_1.moveTo(360);
    bka30d_2.moveTo(360);
    bka30d_3.moveTo(360);
    bka30d_4.moveTo(360);
}

uint16_t count = 0;

void loop()
{
    while (Serial.available() > 0)
    {
        char c = Serial.read();
        switch (c)
        {
        case '0':
            bka30d_1.moveTo(static_cast<long>(0));
            bka30d_2.moveTo(static_cast<long>(0));
            bka30d_3.moveTo(static_cast<long>(0));
            bka30d_4.moveTo(static_cast<long>(0));
            Serial.println("Moving to 0");
            break;
        case '1':
            bka30d_1.moveTo(90);
            bka30d_2.moveTo(180);
            bka30d_3.moveTo(270);
            bka30d_4.moveTo(360);
            Serial.println("Moving +");
            break;
        case '2':
            bka30d_1.moveTo(-90);
            bka30d_2.moveTo(-180);
            bka30d_3.moveTo(-270);
            bka30d_4.moveTo(-360);
            Serial.println("Moving -");
            break;
        case '\t':
            bka30d_1.moveTimed(0, 5000);
            bka30d_2.moveTimed(0, 5000);
            bka30d_3.moveTimed(0, 5000);
            bka30d_4.moveTimed(0, 5000);
            Serial.println("Moving to 0 in 5s");
            break;
        case 'q':
            bka30d_1.moveTimed(90, 5000);
            bka30d_2.moveTimed(180, 5000);
            bka30d_3.moveTimed(270, 5000);
            bka30d_4.moveTimed(360, 5000);
            Serial.println("Moving + in 5s");
            break;
        case 'w':
            bka30d_1.moveTimed(-90, 5000);
            bka30d_2.moveTimed(-180, 5000);
            bka30d_3.moveTimed(-270, 5000);
            bka30d_4.moveTimed(-360, 5000);
            Serial.println("Moving - in 5s");
            break;
        case 'e':
            bka30d_1.moveTimed(360, 5000);
            bka30d_2.moveTimed(720, 5000);
            bka30d_3.moveTimed(1080, 5000);
            bka30d_4.moveTimed(1440, 5000);
            Serial.println("Moving +++ in 5s");
            break;
        default:
            break;
        }
    }

    bka30d_1.run();
    bka30d_2.run();
    bka30d_3.run();
    bka30d_4.run();
}