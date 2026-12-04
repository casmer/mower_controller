// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#pragma once

#include <Adafruit_ADS1X15.h>
#include "millisDelay.h"

namespace cotsbotics::mower_controller
{
    class MotorRpmAngleMonitor 
    {
    public:
        /// @brief constructor
        /// @param adc instance of Adafruit ADS1115 ADC
        /// @param channel_a ADC channel number for hall sensor A
        /// @param channel_b ADC channel number for hall sensor B
        /// @param channel_c ADC channel number for hall sensor C
        explicit MotorRpmAngleMonitor(Adafruit_ADS1115& adc, uint8_t channel_a, uint8_t channel_b, uint8_t channel_c);
        /// @brief Virtual destructor
        ~MotorRpmAngleMonitor() = default;

        /// @brief Gets the current motor angle in degrees (0-360)
        float getAngle() const;

        /// @brief Gets the current motor RPM
        float getRpm() const;

        /// @brief Gets the raw ADC value from a specific hall sensor
        int16_t getRawHallValue(uint8_t sensor_index) const;

        /// @brief Gets the digital state of a hall sensor (high/low based on threshold)
        bool getHallState(uint8_t sensor_index) const;

        void setup();
        void tick();

        static constexpr uint8_t NUM_SENSORS = 3;
        static constexpr int16_t HALL_THRESHOLD = 2048;

    private:
        /// @brief Adafruit ADS1115 ADC instance
        Adafruit_ADS1115& _adc; 
        
        /// @brief ADC channel numbers for the three hall sensors
        uint8_t _channel_a;
        uint8_t _channel_b;
        uint8_t _channel_c;
        
        /// @brief Current raw ADC values from each hall sensor
        int16_t _hallValue[NUM_SENSORS]{0, 0, 0};
        
        /// @brief Previous hall sensor states for edge detection
        bool _prevHallState[NUM_SENSORS]{false, false, false};
        
        /// @brief Current calculated angle (0-360 degrees)
        float _angle{0.0f};
        
        /// @brief Current calculated RPM
        float _rpm{0.0f};
        
        /// @brief Number of complete commutation cycles detected
        uint32_t _commutationCount{0};
        
        /// @brief Timestamp of last commutation for RPM calculation
        unsigned long _lastCommutationTime{0};
        
        /// @brief Timing for periodic sampling and debug output
        millisDelay _sensorSampleRate;
        millisDelay _debugPrintDelay;
        
        static constexpr unsigned long SENSOR_SAMPLE_RATE_MS = 2;
        static constexpr unsigned long DEBUG_PRINT_DELAY_MS = 500;
        
        /// @brief Updates hall sensor values from ADC
        void _updateHallValues();
        
        /// @brief Detects hall sensor state transitions
        void _detectCommutation();
        
        /// @brief Calculates angle based on hall sensor states
        void _calculateAngle();
        
        /// @brief Calculates RPM based on commutation frequency
        void _calculateRpm();
        
        /// @brief Gets the current hall sensor state pattern (3-bit value)
        uint8_t _getHallPattern() const;
    };

}; // cotsbotics::mower_controller
