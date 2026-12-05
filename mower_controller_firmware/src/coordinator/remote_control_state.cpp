// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "coordinator/remote_control_state.hpp"

namespace cotsbotics::coordinator
{
    namespace
    {
        mower_controller::MowerSwitch from_radio_switch(
            radio_control::RadioSwitch radio_switch)
        {
            return radio_switch == radio_control::RadioSwitch::RS_LOW
                ? mower_controller::MowerSwitch::CLOSED
                : mower_controller::MowerSwitch::OPEN;
        }
    } // namespace

    ControlMode RemoteControlState::mode() const noexcept
    {
        return ControlMode::Remote;
    }

    void RemoteControlState::entry(ControlStateContext& context)
    {
        _commands_enabled = false;
        context.output_state = mower_controller::make_safe_state();
    }

    bool RemoteControlState::can_apply_commands(
        const ControlStateContext& context) const
    {
        return !_commands_enabled
            ? context.radio_state.zero_switch
                    == radio_control::RadioSwitch::RS_LOW
                && context.radio_state.blades_enabled
                    == radio_control::RadioSwitch::RS_HIGH
                && context.manual_state.seat_switch_drive
                    == mower_controller::MowerSwitch::OPEN
                && context.manual_state.seat_switch_blade
                    == mower_controller::MowerSwitch::OPEN
                && context.manual_state.brake_engaged
                    == mower_controller::MowerSwitch::OPEN
            : true;
    }

    ControlMode RemoteControlState::tick(ControlStateContext& context)
    {
        if (context.radio_state.failsafe
            || context.manual_state.seat_switch_drive
                == mower_controller::MowerSwitch::CLOSED
            || context.manual_state.seat_switch_blade
                == mower_controller::MowerSwitch::CLOSED
            || context.manual_state.brake_engaged
                == mower_controller::MowerSwitch::CLOSED)
        {
            context.output_state = mower_controller::make_safe_state();
            return ControlMode::Manual;
        }

        if (!_commands_enabled && can_apply_commands(context))
        {
            _commands_enabled = true;
        }

        if (!_commands_enabled)
        {
            context.output_state = mower_controller::make_safe_state();
            return ControlMode::Remote;
        }

        context.output_state.left_motor.throttle_position =
            context.radio_state.left_throttle_position;
        context.output_state.right_motor.throttle_position =
            context.radio_state.right_throttle_position;
        context.output_state.left_motor.zero_switch =
            from_radio_switch(context.radio_state.zero_switch);
        context.output_state.right_motor.zero_switch =
            from_radio_switch(context.radio_state.zero_switch);
        context.output_state.seat_switch_drive =
            from_radio_switch(context.radio_state.seat_switch_drive);
        context.output_state.seat_switch_blade =
            from_radio_switch(context.radio_state.seat_switch_blade);
        context.output_state.low_speed_drive =
            from_radio_switch(context.radio_state.low_speed_drive);
        context.output_state.low_speed_cut =
            from_radio_switch(context.radio_state.low_speed_cut);
        context.output_state.blades_enabled =
            from_radio_switch(context.radio_state.blades_enabled);
        context.output_state.brake_engaged =
            context.manual_state.brake_engaged;
        return ControlMode::Remote;
    }
} // namespace cotsbotics::coordinator
