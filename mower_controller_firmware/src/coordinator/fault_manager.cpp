// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include "coordinator/fault_manager.hpp"
#include "coordinator/fault_configuration.hpp"

namespace cotsbotics::coordinator
{
    FaultManager::FaultManager()
    {
        reset_all_faults();
    }

    FaultManager::~FaultManager()
    {
    }

    void FaultManager::setup()
    {
        reset_all_faults();
    }

    void FaultManager::tick()
    {
        
    }

    void FaultManager::report_fault(FaultCode fault_code)
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return;
        }

        FaultState& fault = _faults[index];
        FaultConfig const& config = FaultConfiguration::get_fault_config(fault_code);
        if (fault.is_active)
        {
            return;
        }

        fault.maturity_count++;
        if (fault.maturity_count >= config.maturity_count)
        {
            fault.total_occurrence_count++;
            fault.recovery_count = config.recovery_count;
            fault.maturity_count = 0;
            fault.is_active = true;
        }
    }

    void FaultManager::clear_fault(FaultCode fault_code)
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return;
        }

        FaultState& fault = _faults[index];
        fault.is_active = false;
        fault.maturity_count = 0;  // Reset maturity on recovery
        fault.recovery_count = 0;  // Reset recovery count
    }

    bool FaultManager::is_fault_active(FaultCode fault_code) const
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return false;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return false;
        }

        return _faults[index].is_active;
    }

    uint8_t FaultManager::get_fault_maturity_count(FaultCode fault_code) const
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return 0;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return 0;
        }

        return _faults[index].maturity_count;
    }

    uint8_t FaultManager::get_fault_recovery_count(FaultCode fault_code) const
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return 0;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return 0;
        }

        return _faults[index].recovery_count;
    }

    uint16_t FaultManager::get_fault_occurrence_count(FaultCode fault_code) const
    {
        if (fault_code == FaultCode::NO_FAULT)
        {
            return 0;
        }

        uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return 0;
        }

        return _faults[index].total_occurrence_count;
    }

    bool FaultManager::has_active_faults() const
    {
        for (uint8_t index = 0; index < fault_count(); index++)
        {
            if (_faults[index].is_active)
            {
                return true;
            }
        }
        return false;
    }

    const FaultState& FaultManager::get_fault_state(FaultCode fault_code) const
    {
        const uint8_t index = fault_code_to_index(fault_code);
        if (index >= fault_count())
        {
            return _faults[static_cast<uint8_t>(FaultCode::NO_FAULT)];
        }
        return _faults[index];
    }

    void FaultManager::reset_all_faults()
    {
        for (uint8_t index = 0; index < fault_count(); index++)
        {
            _faults[index] = FaultState{};
        }
    }

    uint8_t FaultManager::fault_code_to_index(FaultCode fault_code) const
    {
        return static_cast<uint8_t>(fault_code);
    }

}  // namespace cotsbotics::coordinator
