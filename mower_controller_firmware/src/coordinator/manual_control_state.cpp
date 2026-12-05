// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "coordinator/manual_control_state.hpp"

namespace cotsbotics::coordinator
{
    ControlMode ManualControlState::mode() const noexcept
    {
        return ControlMode::Manual;
    }

    void ManualControlState::entry(ControlStateContext& context)
    {
        _commands_enabled = false;
        context.output_state = mower_controller::make_safe_state();
    }

    bool ManualControlState::can_apply_commands(
        const ControlStateContext&) const
    {
        return _commands_enabled;
    }

    ControlMode ManualControlState::tick(ControlStateContext& context)
    {
        if (!_commands_enabled
            && context.manual_state.left_motor.zero_switch
                == mower_controller::MowerSwitch::CLOSED
            && context.manual_state.right_motor.zero_switch
                == mower_controller::MowerSwitch::CLOSED
            && context.manual_state.blades_enabled
                == mower_controller::MowerSwitch::OPEN)
        {
            _commands_enabled = true;
        }

        if (_commands_enabled)
        {
            context.output_state = context.manual_state;
        }
        else
        {
            context.output_state = mower_controller::make_safe_state();
        }
        return ControlMode::Manual;
    }
} // namespace cotsbotics::coordinator
