// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "coordinator/robotic_control_state.hpp"

namespace cotsbotics::coordinator
{
    ControlMode RoboticControlState::mode() const noexcept
    {
        return ControlMode::Robotic;
    }

    void RoboticControlState::entry(ControlStateContext& context)
    {
        context.output_state = mower_controller::make_safe_state();
    }

    bool RoboticControlState::can_apply_commands(
        const ControlStateContext&) const
    {
        return false;
    }

    ControlMode RoboticControlState::tick(ControlStateContext& context)
    {
        context.fault_manager.report_fault(
            FaultCode::ROBOTIC_CONTROL_NOT_IMPLEMENTED);
        context.output_state = mower_controller::make_safe_state();
        return ControlMode::Manual;
    }
} // namespace cotsbotics::coordinator
