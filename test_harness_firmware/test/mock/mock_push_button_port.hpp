// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include <gmock/gmock.h>

#include "push_button/i_push_button_port.hpp"

namespace cotsbotics::test_harness
{
    class MockPushButtonPort : public IPushButtonPort
    {
    public:
        MOCK_METHOD(void, configure_input, (uint8_t pin), (override));
        MOCK_METHOD(void, configure_output, (uint8_t pin), (override));
        MOCK_METHOD(bool, read_input, (uint8_t pin), (const, override));
        MOCK_METHOD(void, write_output, (uint8_t pin, bool value), (override));
        MOCK_METHOD(uint32_t, milliseconds, (), (const, override));
        MOCK_METHOD(void, disable_interrupts, (), (override));
        MOCK_METHOD(void, enable_interrupts, (), (override));
    };
} // namespace cotsbotics::test_harness
