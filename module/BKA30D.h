#ifndef BKA30D_H
#define BKA30D_H

#include <AccelStepper.h>
#include "pins.h"

class BKA30D
{
public:
    BKA30D(const MotorPins internalPins, const MotorPins externalPins);

    void setLimits(long speed, float acceleration);

    void moveTo(long *positions);
    void moveTo(long position);
    void moveTo(long positionA, long positionB);

    bool moveTimed(long position, long timeMs);
    bool moveTimed(long positionA, long positionB, long timeMs);

    void run();

private:
    AccelStepper stepperA;
    AccelStepper stepperB;

    const uint microsteps = 12;
    const uint defaultSpeed = 1500;
    const float defaultAcceleration = 500;

    const float V = 4000;
    const float A = 20000;

    uint _speed = defaultSpeed;
    float _acceleration = defaultAcceleration;

    void setupMotor(AccelStepper &stepper, const MotorPins motorPins);
    void resetLimits(AccelStepper &stepper);

    bool moveTimed(AccelStepper &stepper, long target, long ms);
    float moveTime(float d, float u, float a, float vm);
};

#endif // BKA30D_H