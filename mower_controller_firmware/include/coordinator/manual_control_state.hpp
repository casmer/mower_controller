// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "coordinator/i_control_state.hpp"

namespace cotsbotics::coordinator
{
    /// @brief Passes the mower's physical controls through to its outputs.
    class ManualControlState : public IControlState
    {
    public:
        ControlMode mode() const noexcept override;
        void entry(ControlStateContext& context) override;
        bool can_apply_commands(
            const ControlStateContext& context) const override;
        ControlMode tick(ControlStateContext& context) override;

        bool commands_enabled() const noexcept
        {
            return _commands_enabled;
        }

    private:
        bool _commands_enabled{false};
    };
} // namespace cotsbotics::coordinator
