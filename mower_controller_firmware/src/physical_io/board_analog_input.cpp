// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <Arduino.h> // or appropriate header for your platform
#include "physical_io/board_analog_input.hpp"


namespace cotsbotics::mower_controller
{
    BoardAnalogInput::BoardAnalogInput(int pin_number)
        : _pin_number(pin_number)
    {}

    int BoardAnalogInput::read() const
    {
        return analogRead(_pin_number);
    }

    void BoardAnalogInput::setup()
    {
        pinMode(_pin_number, INPUT); 
    }

}; // cotsbotics::mower_controller