// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <Arduino.h>

#include "push_button/push_button_toggle.hpp"

using cotsbotics::test_harness::PushButtonToggle;

namespace
{
    PushButtonToggle button_toggle_1(2, 4);
    PushButtonToggle button_toggle_2(3, 5);

    void button_toggle_1_pinchange()
    {
        button_toggle_1.pinchange();
    }

    void button_toggle_2_pinchange()
    {
        button_toggle_2.pinchange();
    }
}

void setup()
{
    button_toggle_1.setup();
    button_toggle_2.setup();

    attachInterrupt(
        digitalPinToInterrupt(2),
        button_toggle_1_pinchange,
        RISING);
    attachInterrupt(
        digitalPinToInterrupt(3),
        button_toggle_2_pinchange,
        RISING);
}

void loop()
{
    button_toggle_1.tick();
    button_toggle_2.tick();
}
