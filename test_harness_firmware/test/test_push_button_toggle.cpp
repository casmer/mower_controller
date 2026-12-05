// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <gmock/gmock.h>

#include "mock/mock_push_button_port.hpp"
#include "push_button/push_button_toggle.hpp"

using testing::Return;

namespace cotsbotics::test_harness
{
    TEST(push_button_toggle, setup_configures_pins_and_resets_output)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, configure_input(2));
        EXPECT_CALL(port, configure_output(4));
        EXPECT_CALL(port, write_output(4, false));

        toggle.setup();
    }

    TEST(push_button_toggle, setup_resets_a_previously_toggled_output)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(1000))
            .WillOnce(Return(1250))
            .WillOnce(Return(2000))
            .WillOnce(Return(2250));
        EXPECT_CALL(port, configure_input(2)).Times(1);
        EXPECT_CALL(port, configure_output(4)).Times(1);
        EXPECT_CALL(port, disable_interrupts()).Times(4);
        EXPECT_CALL(port, enable_interrupts()).Times(4);
        EXPECT_CALL(port, read_input(2)).Times(2).WillRepeatedly(Return(true));
        EXPECT_CALL(port, write_output(4, false));
        EXPECT_CALL(port, write_output(4, true)).Times(2);

        toggle.pinchange();
        toggle.tick();

        toggle.setup();

        toggle.pinchange();
        toggle.tick();
    }

    TEST(push_button_toggle, tick_does_nothing_without_a_pending_edge)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, disable_interrupts());
        EXPECT_CALL(port, enable_interrupts());
        EXPECT_CALL(port, milliseconds()).Times(0);
        EXPECT_CALL(port, read_input(2)).Times(0);
        EXPECT_CALL(port, write_output(4, true)).Times(0);

        toggle.tick();
    }

    TEST(push_button_toggle, tick_waits_for_full_debounce_interval)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(1000))
            .WillOnce(Return(1249));
        EXPECT_CALL(port, disable_interrupts());
        EXPECT_CALL(port, enable_interrupts());
        EXPECT_CALL(port, read_input(2)).Times(0);
        EXPECT_CALL(port, write_output(4, true)).Times(0);

        toggle.pinchange();
        toggle.tick();
    }

    TEST(push_button_toggle, tick_toggles_output_at_debounce_boundary)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(1000))
            .WillOnce(Return(1250));
        EXPECT_CALL(port, disable_interrupts()).Times(2);
        EXPECT_CALL(port, enable_interrupts()).Times(2);
        EXPECT_CALL(port, read_input(2)).WillOnce(Return(true));
        EXPECT_CALL(port, write_output(4, true));

        toggle.pinchange();
        toggle.tick();
    }

    TEST(push_button_toggle, tick_ignores_edge_when_input_returns_low)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(1000))
            .WillOnce(Return(1250));
        EXPECT_CALL(port, disable_interrupts()).Times(2);
        EXPECT_CALL(port, enable_interrupts()).Times(2);
        EXPECT_CALL(port, read_input(2)).WillOnce(Return(false));
        EXPECT_CALL(port, write_output(4, true)).Times(0);

        toggle.pinchange();
        toggle.tick();
    }

    TEST(push_button_toggle, successive_stable_edges_toggle_output_back)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(1000))
            .WillOnce(Return(1250))
            .WillOnce(Return(2000))
            .WillOnce(Return(2250));
        EXPECT_CALL(port, disable_interrupts()).Times(4);
        EXPECT_CALL(port, enable_interrupts()).Times(4);
        EXPECT_CALL(port, read_input(2)).Times(2).WillRepeatedly(Return(true));
        EXPECT_CALL(port, write_output(4, true));
        EXPECT_CALL(port, write_output(4, false));

        toggle.pinchange();
        toggle.tick();
        toggle.pinchange();
        toggle.tick();
    }

    TEST(push_button_toggle, elapsed_time_wraps_without_losing_debounce)
    {
        MockPushButtonPort port;
        PushButtonToggle toggle(2, 4, port);

        EXPECT_CALL(port, milliseconds())
            .WillOnce(Return(0xFFFFFF00))
            .WillOnce(Return(0x0000000C));
        EXPECT_CALL(port, disable_interrupts()).Times(2);
        EXPECT_CALL(port, enable_interrupts()).Times(2);
        EXPECT_CALL(port, read_input(2)).WillOnce(Return(true));
        EXPECT_CALL(port, write_output(4, true));

        toggle.pinchange();
        toggle.tick();
    }
} // namespace cotsbotics::test_harness
