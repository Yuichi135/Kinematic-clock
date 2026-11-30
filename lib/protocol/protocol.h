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
        Limit,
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

    struct __attribute__((packed)) TargetCommand
    {
        static constexpr MessageType ID = MessageType::Targets;
        int32_t positionA;
        int32_t positionB;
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