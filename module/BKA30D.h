#ifndef BKA30D_H
#define BKA30D_H

#include <AccelStepper.h>
#include "pins.h"

class BKA30D
{
public:
    BKA30D(const MotorPins internalPins, const MotorPins externalPins);

    void moveTo(long *positions);
    void moveTo(long position);
    void moveTo(long positionA, long positionB);

    void run();

private:
    AccelStepper stepperA;
    AccelStepper stepperB;

    void setupMotor(AccelStepper &stepper, const MotorPins motorPins);
};

#endif // BKA30D_H