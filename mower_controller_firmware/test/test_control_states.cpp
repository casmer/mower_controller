// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <gtest/gtest.h>

#include "coordinator/manual_control_state.hpp"
#include "coordinator/remote_control_state.hpp"
#include "coordinator/robotic_control_state.hpp"

namespace cotsbotics::coordinator
{
    TEST(manual_control_state, identifies_and_applies_manual_mode)
    {
        ManualControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.left_motor.throttle_position = 1234;
        manual_state.left_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.right_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.blades_enabled = mower_controller::MowerSwitch::OPEN;
        fault_manager.report_fault(
            FaultCode::ROBOTIC_CONTROL_NOT_IMPLEMENTED);
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        EXPECT_EQ(output_state, mower_controller::make_safe_state());

        const ControlMode next_mode = state.tick(context);

        EXPECT_EQ(state.mode(), ControlMode::Manual);
        EXPECT_EQ(next_mode, ControlMode::Manual);
        EXPECT_EQ(output_state, manual_state);
        EXPECT_TRUE(fault_manager.is_fault_active(
            FaultCode::ROBOTIC_CONTROL_NOT_IMPLEMENTED));
        EXPECT_TRUE(state.can_apply_commands(context));
    }

    TEST(manual_control_state, remains_safe_until_entry_interlocks_are_met)
    {
        ManualControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.left_motor.zero_switch =
            mower_controller::MowerSwitch::OPEN;
        manual_state.right_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.blades_enabled = mower_controller::MowerSwitch::CLOSED;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        state.tick(context);

        EXPECT_FALSE(state.can_apply_commands(context));
        EXPECT_EQ(output_state, mower_controller::make_safe_state());

        manual_state.left_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.blades_enabled = mower_controller::MowerSwitch::OPEN;
        state.tick(context);

        EXPECT_TRUE(state.can_apply_commands(context));
        EXPECT_EQ(output_state, manual_state);
    }

    TEST(manual_control_state, entry_interlock_stays_latched)
    {
        ManualControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.left_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.right_motor.zero_switch =
            mower_controller::MowerSwitch::CLOSED;
        manual_state.blades_enabled = mower_controller::MowerSwitch::OPEN;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        state.tick(context);
        manual_state.blades_enabled = mower_controller::MowerSwitch::CLOSED;
        state.tick(context);

        EXPECT_TRUE(state.can_apply_commands(context));
        EXPECT_EQ(output_state.blades_enabled, mower_controller::MowerSwitch::CLOSED);

        state.entry(context);
        state.tick(context);

        EXPECT_FALSE(state.can_apply_commands(context));
        EXPECT_EQ(output_state, mower_controller::make_safe_state());
    }

    TEST(remote_control_state, maps_radio_state_and_preserves_manual_brake)
    {
        RemoteControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.seat_switch_drive = mower_controller::MowerSwitch::OPEN;
        manual_state.seat_switch_blade = mower_controller::MowerSwitch::OPEN;
        manual_state.brake_engaged = mower_controller::MowerSwitch::OPEN;
        radio_state.failsafe = false;
        radio_state.left_throttle_position = 100;
        radio_state.right_throttle_position = 200;
        radio_state.zero_switch = radio_control::RadioSwitch::RS_LOW;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_HIGH;
        radio_state.low_speed_cut = radio_control::RadioSwitch::RS_HIGH;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        const ControlMode next_mode = state.tick(context);

        EXPECT_EQ(state.mode(), ControlMode::Remote);
        EXPECT_EQ(next_mode, ControlMode::Remote);
        EXPECT_EQ(output_state.left_motor.throttle_position, 100);
        EXPECT_EQ(output_state.right_motor.throttle_position, 200);
        EXPECT_EQ(
            output_state.left_motor.zero_switch,
            mower_controller::MowerSwitch::CLOSED);
        EXPECT_EQ(
            output_state.blades_enabled,
            mower_controller::MowerSwitch::OPEN);
        EXPECT_EQ(
            output_state.low_speed_cut,
            mower_controller::MowerSwitch::OPEN);
        EXPECT_EQ(
            output_state.brake_engaged,
            manual_state.brake_engaged);
        EXPECT_TRUE(state.can_apply_commands(context));
    }

    TEST(remote_control_state, falls_back_to_manual_on_manual_takeover)
    {
        RemoteControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.seat_switch_drive = mower_controller::MowerSwitch::CLOSED;
        radio_state.failsafe = false;
        radio_state.zero_switch = radio_control::RadioSwitch::RS_LOW;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_HIGH;
        radio_state.left_throttle_position = 100;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        const ControlMode next_mode = state.tick(context);

        EXPECT_EQ(next_mode, ControlMode::Manual);
        EXPECT_EQ(output_state, mower_controller::make_safe_state());
        EXPECT_FALSE(state.can_apply_commands(context));
    }

    TEST(remote_control_state, remains_safe_until_radio_entry_interlocks_are_met)
    {
        RemoteControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.seat_switch_drive = mower_controller::MowerSwitch::OPEN;
        manual_state.seat_switch_blade = mower_controller::MowerSwitch::OPEN;
        manual_state.brake_engaged = mower_controller::MowerSwitch::OPEN;
        radio_state.failsafe = false;
        radio_state.zero_switch = radio_control::RadioSwitch::RS_HIGH;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_LOW;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        EXPECT_EQ(state.tick(context), ControlMode::Remote);
        EXPECT_FALSE(state.can_apply_commands(context));
        EXPECT_EQ(output_state, mower_controller::make_safe_state());

        radio_state.zero_switch = radio_control::RadioSwitch::RS_LOW;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_HIGH;
        EXPECT_EQ(state.tick(context), ControlMode::Remote);

        EXPECT_TRUE(state.can_apply_commands(context));
    }

    TEST(remote_control_state, radio_entry_interlock_stays_latched)
    {
        RemoteControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.seat_switch_drive = mower_controller::MowerSwitch::OPEN;
        manual_state.seat_switch_blade = mower_controller::MowerSwitch::OPEN;
        manual_state.brake_engaged = mower_controller::MowerSwitch::OPEN;
        radio_state.failsafe = false;
        radio_state.zero_switch = radio_control::RadioSwitch::RS_LOW;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_HIGH;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        state.tick(context);
        radio_state.zero_switch = radio_control::RadioSwitch::RS_HIGH;
        radio_state.blades_enabled = radio_control::RadioSwitch::RS_LOW;

        state.tick(context);

        EXPECT_TRUE(state.can_apply_commands(context));

        state.entry(context);
        state.tick(context);

        EXPECT_FALSE(state.can_apply_commands(context));
        EXPECT_EQ(output_state, mower_controller::make_safe_state());
    }

    TEST(robotic_control_state, reports_fault_and_falls_back_to_manual)
    {
        RoboticControlState state;
        FaultManager fault_manager;
        mower_controller::MowerControlState manual_state;
        mower_controller::MowerControlState output_state;
        radio_control::RadioControlState radio_state;
        manual_state.right_motor.throttle_position = 2345;
        ControlStateContext context{
            output_state,
            manual_state,
            radio_state,
            fault_manager
        };

        state.entry(context);
        const ControlMode next_mode = state.tick(context);

        EXPECT_EQ(state.mode(), ControlMode::Robotic);
        EXPECT_EQ(next_mode, ControlMode::Manual);
        EXPECT_EQ(output_state, mower_controller::make_safe_state());
        EXPECT_FALSE(state.can_apply_commands(context));
        EXPECT_TRUE(fault_manager.is_fault_active(
            FaultCode::ROBOTIC_CONTROL_NOT_IMPLEMENTED));
        EXPECT_EQ(
            fault_manager.get_fault_occurrence_count(
                FaultCode::ROBOTIC_CONTROL_NOT_IMPLEMENTED),
            1);
    }

    TEST(mower_control_state, make_safe_state_disables_motion_and_blades)
    {
        const mower_controller::MowerControlState state =
            mower_controller::make_safe_state();

        EXPECT_EQ(state.left_motor.throttle_position, 4095 / 2);
        EXPECT_EQ(state.right_motor.throttle_position, 4095 / 2);
        EXPECT_EQ(
            state.left_motor.zero_switch,
            mower_controller::MowerSwitch::CLOSED);
        EXPECT_EQ(
            state.right_motor.zero_switch,
            mower_controller::MowerSwitch::CLOSED);
        EXPECT_EQ(
            state.blades_enabled,
            mower_controller::MowerSwitch::OPEN);
        EXPECT_EQ(
            state.seat_switch_drive,
            mower_controller::MowerSwitch::OPEN);
        EXPECT_EQ(
            state.seat_switch_blade,
            mower_controller::MowerSwitch::OPEN);
    }
} // namespace cotsbotics::coordinator
