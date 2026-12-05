// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "push_button/i_push_button_port.hpp"

namespace cotsbotics::test_harness
{
    class PushButtonToggle
    {
    public:
        /// @brief Construct a debounced rising-edge output toggle.
        /// @param input_pin Input pin that receives the button transition.
        /// @param output_pin Output pin toggled after a stable rising edge.
        PushButtonToggle(uint8_t input_pin, uint8_t output_pin);

        /// @brief Construct the toggle with an injectable hardware port.
        /// @param input_pin Input pin that receives the button transition.
        /// @param output_pin Output pin toggled after a stable rising edge.
        /// @param port Hardware and timing port used by the toggle.
        PushButtonToggle(
            uint8_t input_pin,
            uint8_t output_pin,
            IPushButtonPort& port);

        /// @brief Configure the input and output pins.
        void setup();

        /// @brief Record a rising-edge interrupt from the input pin.
        void pinchange();

        /// @brief Debounce pending edges and update the output.
        void tick();

    private:
        static constexpr uint32_t DEBOUNCE_DELAY_MS = 250;

        uint8_t _input_pin;
        uint8_t _output_pin;
        IPushButtonPort& _port;
        volatile bool _edge_pending{false};
        volatile uint32_t _edge_time_ms{0};
        bool _output_state{false};
    };
} // namespace cotsbotics::test_harness
