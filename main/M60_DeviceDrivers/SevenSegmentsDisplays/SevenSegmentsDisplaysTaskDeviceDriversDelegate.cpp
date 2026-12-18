// @file SevenSegmentsDisplaysTaskDeviceDriversDelegate.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <array>

namespace M60::SevenSegmentsDisplays
{
    SevenSegmentsDisplaysTaskDeviceDriversDelegate::
        SevenSegmentsDisplaysTaskDeviceDriversDelegate(
            Tm1637DeviceDriverArray& tm1637DeviceDriverArray,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::Time::ITimeUtilities& timeUtilities)
    : 
        TaskDeviceDriversDelegate(assert, log),
        _tm1637DeviceDrivers(tm1637DeviceDriverArray),
        _assert(assert),
        _timeUtilities(timeUtilities),
        _lastTm1637WriteUs(0),
        _nextTm1637IdToUpdate(M30::Types::ETm1637Id::CentralPanel)
    {
        // No functionality required.
    }

    void SevenSegmentsDisplaysTaskDeviceDriversDelegate::Initialize() // NOSONAR: no const
    {
        // No actions required.
    }


    void SevenSegmentsDisplaysTaskDeviceDriversDelegate::Run()
    {
        std::chrono::microseconds nowUs = _timeUtilities.GetCurrentTimeInUs();
        std::chrono::microseconds tm1637IntervalUs =
            _timeUtilities.FrequencyToIntervalUs(TM1637_WRITE_DISPLAY_FREQUENCY);
        
        if (nowUs - _lastTm1637WriteUs >= tm1637IntervalUs)
        {

            auto& deviceDriver = GetTm1637DeviceDriverId(_nextTm1637IdToUpdate);
            deviceDriver.SendToDisplay();
            _nextTm1637IdToUpdate =
                static_cast<M30::Types::ETm1637Id>((static_cast<uint8_t>(_nextTm1637IdToUpdate) + 1) % 3);
            _lastTm1637WriteUs = nowUs;
        }
    }

    M60::SevenSegmentsDisplays::Tm1637DeviceDriver& 
        SevenSegmentsDisplaysTaskDeviceDriversDelegate::GetTm1637DeviceDriverId(
            M30::Types::ETm1637Id tm1637Id)
    {
        return *_tm1637DeviceDrivers[static_cast<uint8_t>(tm1637Id)];
    }
}
