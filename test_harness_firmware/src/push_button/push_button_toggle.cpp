// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "push_button/push_button_toggle.hpp"

namespace cotsbotics::test_harness
{
    PushButtonToggle::PushButtonToggle(
        uint8_t input_pin,
        uint8_t output_pin,
        IPushButtonPort& port)
        : _input_pin(input_pin),
          _output_pin(output_pin),
          _port(port)
    {
    }

    void PushButtonToggle::setup()
    {
        _port.configure_input(_input_pin);
        _port.configure_output(_output_pin);
        _port.write_output(_output_pin, false);
        _output_state = false;
        _edge_pending = false;
    }

    void PushButtonToggle::pinchange()
    {
        _edge_time_ms = _port.milliseconds();
        _edge_pending = true;
    }

    void PushButtonToggle::tick()
    {
        _port.disable_interrupts();
        const bool pending = _edge_pending;
        const uint32_t edge_time = _edge_time_ms;
        _port.enable_interrupts();

        if (!pending
            || static_cast<uint32_t>(_port.milliseconds() - edge_time)
                < DEBOUNCE_DELAY_MS)
        {
            return;
        }

        const bool input_is_high = _port.read_input(_input_pin);
        bool should_toggle = false;

        _port.disable_interrupts();
        if (_edge_pending && _edge_time_ms == edge_time)
        {
            _edge_pending = false;
            should_toggle = input_is_high;
        }
        _port.enable_interrupts();

        if (should_toggle)
        {
            _output_state = !_output_state;
            _port.write_output(_output_pin, _output_state);
        }
    }
} // namespace cotsbotics::test_harness
