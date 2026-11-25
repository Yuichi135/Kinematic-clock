#ifndef BKA30D_H
#define BKA30D_H

#include <FastAccelStepper.h>
#include "pins.h"

class BKA30D
{
public:
    BKA30D(FastAccelStepperEngine *engine);

    void setInternalMotorPins(const MotorPins motorPins);
    void setExternalMotorPins(const MotorPins motorPins);

    void moveTo(long *positions);
    void moveTo(long position);
    void moveTo(long positionA, long positionB);

private:
    FastAccelStepperEngine *_engine;
    FastAccelStepper *stepperA;
    FastAccelStepper *stepperB;

    void setMotorPins(FastAccelStepper *&stepper, const MotorPins motorPins);
};

#endif // BKA30D_H