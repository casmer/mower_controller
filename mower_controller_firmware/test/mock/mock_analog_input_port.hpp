// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "physical_io/i_analog_input_port.hpp"

#include <gmock/gmock.h>

namespace cotsbotics::mower_controller
{

class MockAnalogInputPort : public IAnalogInputPort {
public:
    MOCK_METHOD(int, read,(), (const));
    MOCK_METHOD(void, setup,(), ());
};

}; // cotsbotics::mower_controller