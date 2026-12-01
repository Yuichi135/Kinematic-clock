#include "BKA30D.h"

BKA30D::BKA30D(const MotorPins internalPins, const MotorPins externalPins)
{
    setupMotor(stepperA, internalPins);
    setupMotor(stepperB, externalPins);

    stepperB.setPinsInverted(true, false, false); // External motor is reversed
}

void BKA30D::setupMotor(AccelStepper &stepper, const MotorPins motorPins)
{
    stepper = AccelStepper(AccelStepper::DRIVER, motorPins.stepPin, motorPins.dirPin);
    resetLimits(stepper);
}

void BKA30D::setLimits(long speed, float acceleration)
{
    _speed = speed;
    _acceleration = acceleration;
}

void BKA30D::resetLimits(AccelStepper &stepper)
{
    stepper.setMaxSpeed(_speed);
    stepper.setAcceleration(_acceleration);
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
    resetLimits(stepperA);
    resetLimits(stepperB);

    stepperA.moveTo(positionA * microsteps);
    stepperB.moveTo(positionB * microsteps);
}

bool BKA30D::moveTimed(long position, long timeMs)
{
    return moveTimed(position, position, timeMs);
}

bool BKA30D::moveTimed(long positionA, long positionB, long timeMs)
{
    return (moveTimed(stepperA, positionA, timeMs) | moveTimed(stepperB, positionB, timeMs));
}

// shoutout Claude
float BKA30D::moveTime(float d, float u, float a, float vm)
{
    if (d < u * fabsf(u) / (2 * a))
    {
        d = -d;
        u = -u;
    }
    float peak = sqrtf(fmaxf(0, a * d + u * u / 2));
    float vp = fminf(vm, peak);
    float t = (fabsf(vp - u) + vp) / a;

    if (peak > vm)
    {
        float cruise = d - (2 * vp * vp - u * u) / (2 * a);
        t += fmaxf(0, cruise) / vp;
    }
    return t;
}

bool BKA30D::moveTimed(AccelStepper &stepper, long target, long ms)
{
    target = target * microsteps;
    float dist = target - stepper.currentPosition();
    float d = fabsf(dist);
    float v = stepper.speed();
    float u = d == 0 ? fabsf(v) : (dist > 0 ? v : -v);
    float T = fmaxf(ms, 0) / 1000.0f;

    if (d == 0 && v == 0)
    {
        stepper.moveTo(target);
        return true;
    }

    float acc = A, speed = V;
    bool inTime = moveTime(d, u, A, V) <= T + 0.001f;

    if (inTime)
    {
        float lo = 0, hi = A;
        for (int i = 0; i < 16; i++)
        {
            float mid = (lo + hi) / 2;
            if (moveTime(d, u, mid, V) <= T)
                hi = mid;
            else
                lo = mid;
        }
        acc = fminf(A, fmaxf(1, 1.125f * hi));

        lo = fminf(V, fmaxf(fabsf(v), 1));
        hi = V;
        for (int i = 0; i < 16; i++)
        {
            float mid = (lo + hi) / 2;
            if (moveTime(d, u, acc, mid) <= T + 0.0005f)
                hi = mid;
            else
                lo = mid;
        }
        speed = hi;
    }
    speed = fminf(V, fmaxf(speed, fmaxf(fabsf(v), 1)));

    stepper.setAcceleration(acc);
    stepper.setMaxSpeed(speed);
    stepper.moveTo(target);
    return inTime;
}

void BKA30D::run()
{
    stepperA.run();
    stepperB.run();
}