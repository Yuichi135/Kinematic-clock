#include <Arduino.h>
#include "module.h"

Module module;

void setup()
{
    Serial.begin(115200);

    module.init();
}

void loop()
{
    module.update();
}