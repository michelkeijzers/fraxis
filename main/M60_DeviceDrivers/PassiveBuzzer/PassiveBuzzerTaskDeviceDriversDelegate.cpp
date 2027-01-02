// @file PassiveBuzzerTaskDeviceDriversDelegate.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "PassiveBuzzerTaskDeviceDriversDelegate.hpp"
#include "../../M40_DomainModels/PassiveBuzzer/PassiveBuzzerDomainModel.hpp"
#include "../../M50_DeviceModels/PassiveBuzzer/IPassiveBuzzerDeviceModel.hpp"
#include "IPassiveBuzzerDeviceDriver.hpp"

namespace M60::PassiveBuzzer
{
    PassiveBuzzerTaskDeviceDriversDelegate::PassiveBuzzerTaskDeviceDriversDelegate(
        M90::Assert::IAssert& assert, 
        M90::Log::ILog& log,
        M40::PassiveBuzzer::PassiveBuzzerDomainModel& domainModel,
        M50::PassiveBuzzer::IPassiveBuzzerDeviceModel& deviceModel,
        M60::PassiveBuzzer::IPassiveBuzzerDeviceDriver& deviceDriver)
    :
        TaskDeviceDriversDelegate(assert, log),
        _domainModel(domainModel),
        _deviceModel(deviceModel),
        _deviceDriver(deviceDriver)
    {
    }

    void PassiveBuzzerTaskDeviceDriversDelegate::Initialize()
    {
        _deviceDriver.Initialize();
    }

    void PassiveBuzzerTaskDeviceDriversDelegate::Run()
    {
        const uint32_t frequency = _domainModel.GetFrequency();
        if (frequency != _deviceModel.GetFrequency())
        {
            _deviceModel.SetFrequency(frequency);
            if (frequency == 0U)
            {
                _deviceDriver.Stop();
                _deviceModel.SetPlaying(false);
            }
            else
            {
                _deviceDriver.SetFrequency(frequency);
            }
        }

        const uint8_t dutyCyclePercentage =
            _domainModel.GetDutyCyclePercentage();
        if (dutyCyclePercentage != _deviceModel.GetDutyCyclePercentage())
        {
            _deviceModel.SetDutyCyclePercentage(dutyCyclePercentage);
            _deviceDriver.SetDutyCyclePercentage(dutyCyclePercentage);
        }

        const bool shouldPlay =
            _domainModel.IsPlaying() && (frequency > 0U);
        if (shouldPlay != _deviceModel.IsPlaying())
        {
            if (shouldPlay)
            {
                _deviceDriver.Start();
            }
            else
            {
                _deviceDriver.Stop();
            }
            _deviceModel.SetPlaying(shouldPlay);
        }
    }
}
