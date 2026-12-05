// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "push_button/i_push_button_port.hpp"

namespace cotsbotics::test_harness
{
    class ArduinoPushButtonPort : public IPushButtonPort
    {
    public:
        void configure_input(uint8_t pin) override;
        void configure_output(uint8_t pin) override;
        bool read_input(uint8_t pin) const override;
        void write_output(uint8_t pin, bool value) override;
        uint32_t milliseconds() const override;
        void disable_interrupts() override;
        void enable_interrupts() override;

        static ArduinoPushButtonPort& instance();
    };
} // namespace cotsbotics::test_harness
