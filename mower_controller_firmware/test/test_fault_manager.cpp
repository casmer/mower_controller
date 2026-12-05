// Copyright (c) 2026 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <gtest/gtest.h>

#include "coordinator/fault_configuration.hpp"
#include "coordinator/fault_manager.hpp"

namespace cotsbotics::coordinator
{
    TEST(fault_manager, setup_resets_fault_state)
    {
        FaultManager manager;
        const FaultCode fault_code = FaultCode::INTERLOC_MISMATCH_ERROR;
        for (uint8_t count = 0; count < 10; count++)
        {
            manager.report_fault(fault_code);
        }

        manager.setup();

        EXPECT_FALSE(manager.is_fault_active(fault_code));
        EXPECT_FALSE(manager.has_active_faults());
        EXPECT_EQ(manager.get_fault_maturity_count(fault_code), 0);
        EXPECT_EQ(manager.get_fault_recovery_count(fault_code), 0);
        EXPECT_EQ(manager.get_fault_occurrence_count(fault_code), 0);
    }

    TEST(fault_manager, report_fault_matures_and_records_one_occurrence)
    {
        FaultManager manager;
        const FaultCode fault_code = FaultCode::INTERLOC_MISMATCH_ERROR;
        const FaultConfig& config =
            FaultConfiguration::get_fault_config(fault_code);

        for (uint8_t count = 0; count < config.maturity_count - 1; count++)
        {
            manager.report_fault(fault_code);
        }

        EXPECT_FALSE(manager.is_fault_active(fault_code));
        EXPECT_EQ(
            manager.get_fault_maturity_count(fault_code),
            config.maturity_count - 1);

        manager.report_fault(fault_code);
        manager.report_fault(fault_code);

        EXPECT_TRUE(manager.is_fault_active(fault_code));
        EXPECT_TRUE(manager.has_active_faults());
        EXPECT_EQ(manager.get_fault_maturity_count(fault_code), 0);
        EXPECT_EQ(manager.get_fault_recovery_count(fault_code), config.recovery_count);
        EXPECT_EQ(manager.get_fault_occurrence_count(fault_code), 1);
    }

    TEST(fault_manager, clear_fault_resets_current_state)
    {
        FaultManager manager;
        const FaultCode fault_code = FaultCode::INTERLOC_MISMATCH_ERROR;
        for (uint8_t count = 0; count < 10; count++)
        {
            manager.report_fault(fault_code);
        }

        manager.clear_fault(fault_code);

        EXPECT_FALSE(manager.is_fault_active(fault_code));
        EXPECT_EQ(manager.get_fault_maturity_count(fault_code), 0);
        EXPECT_EQ(manager.get_fault_recovery_count(fault_code), 0);
        EXPECT_EQ(manager.get_fault_occurrence_count(fault_code), 1);
    }

    TEST(fault_manager, ignores_no_fault_and_invalid_fault_codes)
    {
        FaultManager manager;

        manager.report_fault(FaultCode::NO_FAULT);
        manager.report_fault(FaultCode::MAX_FAULT_CODE);
        manager.clear_fault(FaultCode::NO_FAULT);
        manager.clear_fault(FaultCode::MAX_FAULT_CODE);
        manager.tick();

        EXPECT_FALSE(manager.has_active_faults());
        EXPECT_EQ(
            manager.get_fault_occurrence_count(FaultCode::MAX_FAULT_CODE),
            0);
        EXPECT_EQ(
            FaultManager::fault_count(),
            static_cast<size_t>(FaultCode::MAX_FAULT_CODE));
        EXPECT_FALSE(
            manager.get_fault_state(FaultCode::MAX_FAULT_CODE).is_active);
        EXPECT_EQ(
            manager.get_fault_state(FaultCode::INTERLOC_MISMATCH_ERROR)
                .total_occurrence_count,
            0);
    }
} // namespace cotsbotics::coordinator
