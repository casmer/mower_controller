// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "coordinator/control_mode.hpp"
#include "coordinator/fault_manager.hpp"
#include "mower_controller/mower_control_state.hpp"
#include "radio_control/radio_control_state.hpp"

namespace cotsbotics::coordinator
{
    /// @brief Dependencies and state available to a control mode.
    struct ControlStateContext
    {
        mower_controller::MowerControlState& output_state;
        const mower_controller::MowerControlState& manual_state;
        const radio_control::RadioControlState& radio_state;
        FaultManager& fault_manager;
    };

    /// @brief State interface for mower control modes.
    class IControlState
    {
    public:
        virtual ~IControlState() = default;

        /// @brief Get the mode represented by this state.
        virtual ControlMode mode() const noexcept = 0;

        /// @brief Apply safe state defaults once when this mode becomes active.
        virtual void entry(ControlStateContext& context) = 0;

        /// @brief Check whether this mode may apply non-safe command values.
        virtual bool can_apply_commands(
            const ControlStateContext& context) const = 0;

        /// @brief Apply this mode for one coordinator tick.
        /// @return The mode to use for the next tick.
        virtual ControlMode tick(ControlStateContext& context) = 0;
    };
} // namespace cotsbotics::coordinator
