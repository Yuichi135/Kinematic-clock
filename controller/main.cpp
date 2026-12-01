#include <Arduino.h>
#include <Wire.h>
#include "i2c.h"
#include "controller.h"

Controller controller;

void setup()
{
    Serial.begin(115200);
    controller.init();
}

void loop()
{
    controller.update();
}