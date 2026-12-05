// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <Arduino.h>

#include "push_button/arduino_push_button_port.hpp"
#include "push_button/push_button_toggle.hpp"

namespace cotsbotics::test_harness
{
    PushButtonToggle::PushButtonToggle(uint8_t input_pin, uint8_t output_pin)
        : PushButtonToggle(
            input_pin,
            output_pin,
            ArduinoPushButtonPort::instance())
    {
    }

    void ArduinoPushButtonPort::configure_input(uint8_t pin)
    {
        pinMode(pin, INPUT);
    }

    void ArduinoPushButtonPort::configure_output(uint8_t pin)
    {
        pinMode(pin, OUTPUT);
    }

    bool ArduinoPushButtonPort::read_input(uint8_t pin) const
    {
        return digitalRead(pin) == HIGH;
    }

    void ArduinoPushButtonPort::write_output(uint8_t pin, bool value)
    {
        digitalWrite(pin, value ? HIGH : LOW);
    }

    uint32_t ArduinoPushButtonPort::milliseconds() const
    {
        return millis();
    }

    void ArduinoPushButtonPort::disable_interrupts()
    {
        noInterrupts();
    }

    void ArduinoPushButtonPort::enable_interrupts()
    {
        interrupts();
    }

    ArduinoPushButtonPort& ArduinoPushButtonPort::instance()
    {
        static ArduinoPushButtonPort port;
        return port;
    }
} // namespace cotsbotics::test_harness
