// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "coordinator/i_control_state.hpp"

namespace cotsbotics::coordinator
{
    /// @brief Maps radio-controller commands to mower outputs.
    class RemoteControlState : public IControlState
    {
    public:
        ControlMode mode() const noexcept override;
        void entry(ControlStateContext& context) override;
        bool can_apply_commands(
            const ControlStateContext& context) const override;
        ControlMode tick(ControlStateContext& context) override;

    private:
        bool _commands_enabled{false};
    };
} // namespace cotsbotics::coordinator
