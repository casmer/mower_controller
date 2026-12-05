// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include "radio_control/radio_controller.hpp"
#include "mower_controller/mower_control_output.hpp"
#include "mower_controller/mower_manual_control_input.hpp"
#include "physical_io/i_digital_input_port.hpp"
#include "coordinator/control_mode.hpp"
#include "physical_io/adc_manager.hpp"
#include "coordinator/control_interlock.hpp"
#include "coordinator/fault_manager.hpp"
#include "coordinator/i_control_state.hpp"
#include "coordinator/manual_control_state.hpp"
#include "coordinator/remote_control_state.hpp"
#include "coordinator/robotic_control_state.hpp"

namespace cotsbotics::coordinator
{
    class ControlCoordinator
    {
    public:
        ControlCoordinator(
            AdcManager& adc_manager,
            radio_control::RadioController &radio_controller,
            mower_controller::MowerManualControlInputManager &manual_control_input_manager,
            mower_controller::MowerControlOutputManager &control_output_manager,
            ControlInterlock& remote_control_interlock,
            FaultManager& fault_manager);

        /// @brief Run periodic tasks for the control coordinator
        void tick();

        /// @brief Determine if the remote control interlock is engaged (allowing radio or robotic takeover)
        void determineControlInterlock();

        bool isInARoboticOrRemoteControlMode() const
        {
            return _current_state->mode() != ControlMode::Manual;
        }

        ControlMode currentControlMode() const
        {
            return _current_state->mode();
        }

        /// @brief Check whether the active state permits command pass-through.
        bool commands_enabled();

        static inline mower_controller::MowerSwitch fromRadioSwitch(cotsbotics::radio_control::RadioSwitch radio_switch);

    private:
        void set_state(ControlMode mode);

        AdcManager& _adc_manager;
        radio_control::RadioController &_radio_controller;
        mower_controller::MowerManualControlInputManager &_manual_control_input_manager;
        mower_controller::MowerControlOutputManager &_control_output_manager;
        ControlInterlock& _remote_control_interlock;
        FaultManager& _fault_manager;

        ManualControlState _manual_control_state;
        RemoteControlState _remote_control_state;
        RoboticControlState _robotic_control_state;
        IControlState* _current_state{&_manual_control_state};
        bool _state_needs_entry{true};
    };

}; // namespace cotsbotics::coordinator