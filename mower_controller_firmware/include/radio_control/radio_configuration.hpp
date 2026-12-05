// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include <stdint.h>

namespace cotsbotics::radio_control
{
    constexpr int8_t channel_index(int8_t channel_number)
    {
        return static_cast<int8_t>(channel_number - 1);
    }

    class RadioConfiguration
    {
    public:
        class Channels
        {
        public:
            static int8_t constexpr RIGHT_STICK_X = channel_index(1);
            static int8_t constexpr RIGHT_STICK_Y = channel_index(2);
            static int8_t constexpr LEFT_STICK_X = channel_index(4);
            static int8_t constexpr LEFT_STICK_Y = channel_index(3);

            static int8_t constexpr ZERO_SWITCH = channel_index(5);
            static int8_t constexpr BLADE_ENABLE = channel_index(10);
            static int8_t constexpr LOW_SPEED_DRIVE = channel_index(12);
            static int8_t constexpr LOW_SPEED_CUT = channel_index(9);

            static int8_t constexpr SEAT_SWITCH = channel_index(11);

            static int8_t constexpr CONTROL_MODE = channel_index(6);


            
        };

        class  ChannelRanges
        {
        public:
            static int32_t constexpr MIN_INPUT = 325;
            static int32_t constexpr MAX_INPUT = 1690;
            static int32_t constexpr NEUTRAL_INPUT = (MIN_INPUT + MAX_INPUT) / 2;
            static int32_t constexpr TRI_STATE_LOW_INPUT = (MIN_INPUT + NEUTRAL_INPUT) / 2;
            static int32_t constexpr TRI_STATE_HIGH_INPUT = (NEUTRAL_INPUT + MAX_INPUT) / 2;
            static int32_t constexpr DEADBAND = 50;
        };

        class  OutputRanges
        {
        public:
            static int32_t constexpr MIN_OUTPUT = 0;
            static int32_t constexpr MAX_OUTPUT = 4095;
            static int32_t constexpr NEUTRAL_OUTPUT = (MIN_OUTPUT + MAX_OUTPUT) / 2;
        };

    };
}; // namespace cotsbotics::mower_controller