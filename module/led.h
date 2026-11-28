#ifndef LED_H
#define LED_H

#include "pico/stdlib.h"

class Led
{
public:
    Led(const uint8_t pin)
    {
        _pin = pin;
        _alarm = 0;
    };

    void begin()
    {
        pinMode(_pin, OUTPUT);
        off();
    };

    void on()
    {
        stopPulsing();
        digitalWrite(_pin, HIGH);
    };

    void off()
    {
        stopPulsing();
        digitalWrite(_pin, LOW);
    };

    void pulse(uint32_t duration_ms)
    {
        if (_alarm != 0)
            cancel_alarm(_alarm);

        _intervalMs = duration_ms;
        on();
        _alarm = add_alarm_in_ms(_intervalMs, Led::alarmCallback, this, true);
    };

    bool isPulsing()
    {
        return (_alarm != 0);
    };

private:
    static int64_t alarmCallback(alarm_id_t id, void *self)
    {
        Led *led = static_cast<Led *>(self);
        led->toggle();

        return (int64_t)led->_intervalMs * 1000;
    }

    void toggle()
    {
        digitalWrite(_pin, !digitalRead(_pin));
    };

    void stopPulsing()
    {
        if (_alarm == 0)
            return;

        cancel_alarm(_alarm);
        _alarm = 0;
    }

    uint8_t _pin;
    uint32_t _intervalMs;
    alarm_id_t _alarm;
};

#endif // LED_H