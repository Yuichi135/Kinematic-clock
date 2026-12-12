#ifndef BKA30D_H
#define BKA30D_H

#include <AccelStepper.h>
#include "pins.h"
#include "protocol.h"

using namespace Protocol;

class BKA30D
{
public:
    BKA30D(const MotorPins internalPins, const MotorPins externalPins);

    void setLimits(long speed, float acceleration);
    void setDirection(TransitionDirection direction, bool shuffleHands);
    void normalizePositions();
    void setRamp(bool useRamp);

    void moveTo(long *positions);
    void moveTo(long position);
    void moveTo(long positionA, long positionB);

    bool moveTimed(long position, long timeMs);
    bool moveTimed(long positionA, long positionB, long timeMs);

    void run();

private:
    AccelStepper stepperA;
    AccelStepper stepperB;

    static constexpr long stepsPerRev = 4320;

    const uint defaultSpeed = 1500;
    const float defaultAcceleration = 500;

    const float V = 4000;
    const float A = 20000;

    uint _speed = defaultSpeed;
    float _acceleration = defaultAcceleration;

    TransitionDirection _direction = TransitionDirection::CLOSEST;
    bool _shuffleHands = false;
    bool _useRamp = true;

    void setupMotor(AccelStepper &stepper, const MotorPins motorPins);
    void resetLimits(AccelStepper &stepper);

    bool moveTimed(AccelStepper &stepper, long target, long ms);
    float moveTime(float d, float u, float a, float vm);

    void preprocessMove(long &positionA, long &positionB);
    long recalculateTarget(AccelStepper &stepper, long target);
};

#endif // BKA30D_H