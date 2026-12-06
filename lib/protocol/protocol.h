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
        Behaviour,
        Led,
    };

    enum class TransitionTime : uint8_t
    {
        FIXED,
        ASAP,
        TIMED,
    };

    enum class TransitionDirection : uint8_t
    {
        FIXED,
        CLOSEST,
        RANDOM,
        CW,
        CCW,
    };

    struct MotorPositions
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
        TransitionTime transition;
    };

    struct __attribute__((packed)) LimitsCommand
    {
        static constexpr MessageType ID = MessageType::Limits;

        float acceleration;
        uint16_t speed;
        uint16_t timeMs;
    };

    struct __attribute__((packed)) BehaviourCommand
    {
        static constexpr MessageType ID = MessageType::Behaviour;

        TransitionTime transition;
        TransitionDirection transitionDirection;
        bool shuffleHands;
    };

    struct __attribute__((packed)) TargetCommand
    {
        static constexpr MessageType ID = MessageType::Targets;

        MotorPositions positions[4];
    };

    struct __attribute__((packed)) SingleTargetCommand
    {
        static constexpr MessageType ID = MessageType::SingleTarget;

        uint8_t motorIndex;
        MotorPositions target;
    };

    struct __attribute__((packed)) LedCommand
    {
        static constexpr MessageType ID = MessageType::Led;
        bool on;
        uint16_t pulseTime;
    };

};

#endif // PROTOCOL_H