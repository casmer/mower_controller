// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "coordinator/i_control_state.hpp"

namespace cotsbotics::coordinator
{
    /// @brief Falls back to manual control until robotic control is implemented.
    class RoboticControlState : public IControlState
    {
    public:
        ControlMode mode() const noexcept override;
        void entry(ControlStateContext& context) override;
        bool can_apply_commands(
            const ControlStateContext& context) const override;
        ControlMode tick(ControlStateContext& context) override;
    };
} // namespace cotsbotics::coordinator
