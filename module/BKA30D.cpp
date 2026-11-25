#include "BKA30D.h"

BKA30D::BKA30D(const MotorPins internalPins, const MotorPins externalPins)
{
    setupMotor(stepperA, internalPins);
    setupMotor(stepperB, externalPins);
}

void BKA30D::setupMotor(AccelStepper &stepper, const MotorPins motorPins)
{
    stepper = AccelStepper(AccelStepper::DRIVER, motorPins.stepPin, motorPins.dirPin);
    stepper.setMaxSpeed(2500);
    stepper.setAcceleration(500);
}

void BKA30D::moveTo(long *positions)
{
    moveTo(positions[0], positions[1]);
}

void BKA30D::moveTo(long position)
{
    moveTo(position, position);
}

void BKA30D::moveTo(long positionA, long positionB)
{
    stepperA.moveTo(positionA * 12);
    stepperB.moveTo(-positionB * 12); // External motor is reversed
}

void BKA30D::run()
{
    stepperA.run();
    stepperB.run();
}