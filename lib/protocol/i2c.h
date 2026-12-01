#ifndef I2C_H
#define I2C_H

#include <Wire.h>
#include "protocol.h"

namespace Protocol
{
    class I2CLink
    {
        // upon receive checkType first, then receive in the correct struct

    public:
        explicit I2CLink(TwoWire &bus) : _bus(bus) {} // Controller & Module do not use the same bus, so that had to be captured here.

        template <typename T>
        bool send(uint8_t address, const T &msg)
        {
            static_assert(sizeof(T) <= 31, "message too big for Wire buffer");

            _bus.beginTransmission(address);
            _bus.write(static_cast<uint8_t>(T::ID));
            _bus.write(reinterpret_cast<const uint8_t *>(&msg), sizeof(T));
            return _bus.endTransmission() == 0;
        }

        inline MessageType receiveType()
        {
            return static_cast<MessageType>(_bus.read());
        }

        template <typename T>
        bool receive(T &msg)
        {
            if (_bus.available() != static_cast<int>(sizeof(T)))
                return false;
            _bus.readBytes(reinterpret_cast<uint8_t *>(&msg), sizeof(T));
            return true;
        }

    private:
        TwoWire &_bus;
    };

}

#endif // I2C_H