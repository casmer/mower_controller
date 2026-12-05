// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include <stdint.h>

namespace cotsbotics::test_harness
{
    class IPushButtonPort
    {
    public:
        virtual ~IPushButtonPort() = default;

        virtual void configure_input(uint8_t pin) = 0;
        virtual void configure_output(uint8_t pin) = 0;
        virtual bool read_input(uint8_t pin) const = 0;
        virtual void write_output(uint8_t pin, bool value) = 0;
        virtual uint32_t milliseconds() const = 0;
        virtual void disable_interrupts() = 0;
        virtual void enable_interrupts() = 0;
    };
} // namespace cotsbotics::test_harness
