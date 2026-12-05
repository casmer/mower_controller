// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "mower_controller/enum/mower_switch.hpp"

namespace cotsbotics::mower_controller
{

    struct MowerDriveMotorState
    {
        int throttle_position{4095/2};
        MowerSwitch zero_switch{MowerSwitch::OPEN};
        int zero_switch_position{-1};
        
        bool operator==(MowerDriveMotorState const &o) const noexcept
        {
            return throttle_position == o.throttle_position
                && zero_switch == o.zero_switch
                && zero_switch_position == o.zero_switch_position;
        }

        bool operator!=(MowerDriveMotorState const &o) const noexcept
        {
            return !(*this == o);
        }
    };

    struct MowerControlState
    {
        /// @brief Left drive motor state
        MowerDriveMotorState left_motor;
        /// @brief Right drive motor state
        MowerDriveMotorState right_motor;
        /// @brief Seat Switch State for Drive Control Module
        MowerSwitch seat_switch_drive{MowerSwitch::OPEN};
        /// @brief Seat Switch State for Blade Control Module
        MowerSwitch seat_switch_blade{MowerSwitch::OPEN};
        /// @brief Low Speed Drive Enabled
        MowerSwitch low_speed_drive{MowerSwitch::OPEN};
        /// @brief Low Speed Cut Enabled
        MowerSwitch low_speed_cut{MowerSwitch::OPEN};
        /// @brief Blade Run Enable (PTO)
        MowerSwitch blades_enabled{MowerSwitch::OPEN};
        /// @brief Brake Engaged
        MowerSwitch brake_engaged{MowerSwitch::OPEN};
        
        bool operator==(MowerControlState const &o) const noexcept
        {
            return left_motor == o.left_motor
                && right_motor == o.right_motor
                && seat_switch_drive == o.seat_switch_drive
                && seat_switch_blade == o.seat_switch_blade
                && low_speed_drive == o.low_speed_drive
                && low_speed_cut == o.low_speed_cut
                && blades_enabled == o.blades_enabled
                && brake_engaged == o.brake_engaged;
        }

        bool operator!=(MowerControlState const &o) const noexcept
        {
            return !(*this == o);
        }
    };

    /// @brief Create a command state that cannot request drive or blade motion.
    inline MowerControlState make_safe_state()
    {
        MowerControlState state;
        state.left_motor.throttle_position = 4095 / 2;
        state.right_motor.throttle_position = 4095 / 2;
        state.left_motor.zero_switch = MowerSwitch::CLOSED;
        state.right_motor.zero_switch = MowerSwitch::CLOSED;
        state.left_motor.zero_switch_position = -1;
        state.right_motor.zero_switch_position = -1;
        state.seat_switch_drive = MowerSwitch::OPEN;
        state.seat_switch_blade = MowerSwitch::OPEN;
        state.low_speed_drive = MowerSwitch::OPEN;
        state.low_speed_cut = MowerSwitch::OPEN;
        state.blades_enabled = MowerSwitch::OPEN;
        state.brake_engaged = MowerSwitch::OPEN;
        return state;
    }

}; // cotsbotics::mower_controller