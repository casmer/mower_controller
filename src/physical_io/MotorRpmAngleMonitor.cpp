// Copyright (c) 2025 Cotsbotics
// Author: Casey Gregoire <caseyg@lalosoft.com>

#include <Arduino.h>
#include "physical_io/MotorRpmAngleMonitor.hpp"

namespace cotsbotics::mower_controller
{
    MotorRpmAngleMonitor::MotorRpmAngleMonitor(Adafruit_ADS1115& adc, uint8_t channel_a, uint8_t channel_b, uint8_t channel_c)
        : _adc(adc), _channel_a(channel_a), _channel_b(channel_b), _channel_c(channel_c)
    {
    }

    float MotorRpmAngleMonitor::getAngle() const
    {
        return _angle;
    }

    float MotorRpmAngleMonitor::getRpm() const
    {
        return _rpm;
    }

    int16_t MotorRpmAngleMonitor::getRawHallValue(uint8_t sensor_index) const
    {
        if (sensor_index >= NUM_SENSORS)
        {
            return -1;
        }
        return _hallValue[sensor_index];
    }

    bool MotorRpmAngleMonitor::getHallState(uint8_t sensor_index) const
    {
        if (sensor_index >= NUM_SENSORS)
        {
            return false;
        }
        return _hallValue[sensor_index] > HALL_THRESHOLD;
    }

    void MotorRpmAngleMonitor::setup()
    {
        _sensorSampleRate.start(SENSOR_SAMPLE_RATE_MS);
        _debugPrintDelay.start(DEBUG_PRINT_DELAY_MS);
        _lastCommutationTime = millis();
        _updateHallValues();
        for (uint8_t i = 0; i < NUM_SENSORS; ++i)
        {
            _prevHallState[i] = getHallState(i);
        }
    }

    void MotorRpmAngleMonitor::tick()
    {
        if (_sensorSampleRate.justFinished())
        {
            _updateHallValues();
            _detectCommutation();
            _calculateAngle();
            _calculateRpm();
            _sensorSampleRate.start(SENSOR_SAMPLE_RATE_MS);
        }

        if (_debugPrintDelay.justFinished())
        {
            #ifdef SERIAL_DEBUG
            Serial.print("Hall Sensors - A:");
            Serial.print(_hallValue[0]);
            Serial.print(" B:");
            Serial.print(_hallValue[1]);
            Serial.print(" C:");
            Serial.print(_hallValue[2]);
            Serial.print(" | Angle:");
            Serial.print(_angle);
            Serial.print("° | RPM:");
            Serial.println(_rpm);
            #endif
            _debugPrintDelay.start(DEBUG_PRINT_DELAY_MS);
        }
    }

    void MotorRpmAngleMonitor::_updateHallValues()
    {
        _hallValue[0] = _adc.readADC_SingleEnded(_channel_a);
        _hallValue[1] = _adc.readADC_SingleEnded(_channel_b);
        _hallValue[2] = _adc.readADC_SingleEnded(_channel_c);
    }

    void MotorRpmAngleMonitor::_detectCommutation()
    {
        bool stateChanged = false;
        
        for (uint8_t i = 0; i < NUM_SENSORS; ++i)
        {
            bool currentState = getHallState(i);
            if (currentState != _prevHallState[i])
            {
                stateChanged = true;
                _prevHallState[i] = currentState;
            }
        }

        if (stateChanged)
        {
            unsigned long currentTime = millis();
            _commutationCount++;
            _lastCommutationTime = currentTime;
        }
    }

    uint8_t MotorRpmAngleMonitor::_getHallPattern() const
    {
        uint8_t pattern = 0;
        for (uint8_t i = 0; i < NUM_SENSORS; ++i)
        {
            if (getHallState(i))
            {
                pattern |= (1 << i);
            }
        }
        return pattern;
    }

    void MotorRpmAngleMonitor::_calculateAngle()
    {
        uint8_t pattern = _getHallPattern();
        
        switch (pattern)
        {
            case 0b001: _angle = 0.0f;     break;
            case 0b011: _angle = 60.0f;    break;
            case 0b010: _angle = 120.0f;   break;
            case 0b110: _angle = 180.0f;   break;
            case 0b100: _angle = 240.0f;   break;
            case 0b101: _angle = 300.0f;   break;
            default:    _angle = 0.0f;     break;
        }
    }

    void MotorRpmAngleMonitor::_calculateRpm()
    {
        unsigned long currentTime = millis();
        unsigned long timeDelta = currentTime - _lastCommutationTime;
        
        if (timeDelta > 0 && _commutationCount > 0)
        {
            float commutationsPerSecond = 1000.0f / static_cast<float>(timeDelta);
            _rpm = (commutationsPerSecond / 6.0f) * 60.0f;
            
            if (timeDelta > 1000)
            {
                _rpm = 0.0f;
            }
        }
        else
        {
            _rpm = 0.0f;
        }
    }

}; // cotsbotics::mower_controller
