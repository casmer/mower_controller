// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "coordinator/control_coordinator.hpp"

namespace cotsbotics
{
    namespace coordinator
    {

        ControlCoordinator::ControlCoordinator(
            AdcManager &adc_manager,
            radio_control::RadioController &radio_controller,
            mower_controller::MowerManualControlInputManager &manual_control_input_manager,
            mower_controller::MowerControlOutputManager &control_output_manager,
            ControlInterlock &remote_control_interlock,
            FaultManager &fault_manager) : _adc_manager(adc_manager),
                                           _radio_controller(radio_controller),
                                           _manual_control_input_manager(manual_control_input_manager),
                                           _control_output_manager(control_output_manager),
                                           _remote_control_interlock(remote_control_interlock),
                                           _fault_manager(fault_manager) {
                                                          };

        mower_controller::MowerSwitch ControlCoordinator::fromRadioSwitch(
            cotsbotics::radio_control::RadioSwitch radio_switch)
        {
            return radio_switch == radio_control::RadioSwitch::RS_LOW
                ? mower_controller::MowerSwitch::CLOSED
                : mower_controller::MowerSwitch::OPEN;
        }

        ControlMode controlModeFromRadioSwitch(cotsbotics::radio_control::RadioSwitch radio_switch)
        {
            ControlMode mode = ControlMode::Manual;

            switch (radio_switch)
            {
            case radio_control::RadioSwitch::RS_LOW:
                mode = ControlMode::Robotic;
                break;
            case radio_control::RadioSwitch::RS_MIDDLE:
                mode = ControlMode::Remote;
                break;
            case radio_control::RadioSwitch::RS_HIGH:
                mode = ControlMode::Manual;
                break;
            }
            return mode;
        }

        void ControlCoordinator::tick()
        {
            _remote_control_interlock.tick();
            _manual_control_input_manager.tick();
            _adc_manager.tick();
            _radio_controller.tick();

            determineControlInterlock();

            ControlStateContext context{
                _control_output_manager.getState(),
                _manual_control_input_manager.getState(),
                _radio_controller.getState(),
                _fault_manager
            };
            if (_state_needs_entry)
            {
                _current_state->entry(context);
                _state_needs_entry = false;
            }
            set_state(_current_state->tick(context));
            _control_output_manager.tick();
        }

        bool ControlCoordinator::commands_enabled()
        {
            ControlStateContext context{
                _control_output_manager.getState(),
                _manual_control_input_manager.getState(),
                _radio_controller.getState(),
                _fault_manager
            };
            return _current_state->can_apply_commands(context);
        }

        void ControlCoordinator::determineControlInterlock()
        {

            switch (_remote_control_interlock.interlockState())
            {
            case InterlockState::Disengaged:
                set_state(ControlMode::Manual);
                _fault_manager.clear_fault(FaultCode::INTERLOC_MISMATCH_ERROR);
                break;  
            case InterlockState::Engaged:
                _fault_manager.clear_fault(FaultCode::INTERLOC_MISMATCH_ERROR);
                // let radio control decide
                if (_radio_controller.getState().failsafe)
                {
                    set_state(ControlMode::Manual);
                }
                else
                {
                    set_state(controlModeFromRadioSwitch(
                        _radio_controller.getState().control_mode));
                }
                break;
            case InterlockState::Fault:
                set_state(ControlMode::Manual);
                _fault_manager.report_fault(FaultCode::INTERLOC_MISMATCH_ERROR);
                break;
            case InterlockState::Unknown:
                set_state(ControlMode::Manual);
                _fault_manager.clear_fault(FaultCode::INTERLOC_MISMATCH_ERROR);
                break;
            }

        };

        void ControlCoordinator::set_state(ControlMode mode)
        {
            IControlState* next_state = &_manual_control_state;
            switch (mode)
            {
            case ControlMode::Remote:
                next_state = &_remote_control_state;
                break;
            case ControlMode::Robotic:
                next_state = &_robotic_control_state;
                break;
            case ControlMode::Manual:
            default:
                break;
            }

            if (_current_state != next_state)
            {
                _current_state = next_state;
                _state_needs_entry = true;
            }
        }
    } // namespace coordinator
} // namespace cotsbotics