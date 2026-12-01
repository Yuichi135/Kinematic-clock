#include <cstdint>
#ifndef PROTOCOL_H
#define PROTOCOL_H

namespace Protocol
{

    enum class MessageType : uint8_t
    {
        Ping,
        Mode,
        Targets,
        SingleTarget,
        Limits,
        Led,
    };

    enum class TransitionMode : uint8_t
    {
        FIXED,
        ASAP,
        TIMED,
        CC,
        CW,
    };

    struct motorPositions
    {
        int16_t positionA;
        int16_t positionB;
    };

    struct __attribute__((packed)) PingCommand
    {
        static constexpr MessageType ID = MessageType::Ping;
        uint8_t unused;
    };

    struct __attribute__((packed)) ModeCommand
    {
        static constexpr MessageType ID = MessageType::Mode;
        TransitionMode transition;
    };

    struct __attribute__((packed)) LimitsCommand
    {
        static constexpr MessageType ID = MessageType::Limits;
        float accelerationA;
        uint16_t speedA;
        float accelerationB;
        uint16_t speedB;
    };

    struct __attribute__((packed)) TargetCommand
    {
        static constexpr MessageType ID = MessageType::Targets;

        motorPositions motor1;
        motorPositions motor2;
        motorPositions motor3;
        motorPositions motor4;
        int32_t timeMs;
    };

    struct __attribute__((packed)) SingleTargetCommand
    {
        static constexpr MessageType ID = MessageType::SingleTarget;

        uint8_t motorIndex;
        motorPositions target;
        int32_t timeMs;
    };

    struct __attribute__((packed)) LedCommand
    {
        static constexpr MessageType ID = MessageType::Led;
        bool on;
        uint16_t pulseTime;
    };

};

#endif // PROTOCOL_H