#include "BKA30D.h"

BKA30D::BKA30D(FastAccelStepperEngine *engine)
{
    _engine = engine;
}

void BKA30D::setInternalMotorPins(const MotorPins motorPins)
{
    setMotorPins(stepperA, motorPins);
}

void BKA30D::setExternalMotorPins(const MotorPins motorPins)
{
    setMotorPins(stepperB, motorPins);
}

void BKA30D::setMotorPins(FastAccelStepper *&stepper, const MotorPins motorPins)
{
    stepper = _engine->stepperConnectToPin(motorPins.stepPin);
    if (stepper)
    {
        stepper->setDirectionPin(motorPins.dirPin);

        stepper->setSpeedInHz(10000);
        stepper->setAcceleration(1000);
    }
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
    stepperA->moveTo(positionA * 12);
    stepperB->moveTo(-positionB * 12); // External motor is reversed
}