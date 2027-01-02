// @file Tm1637DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ITm1637DeviceDriver.hpp"
#include "../DeviceDriver.hpp"

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::SevenSegmentsDisplays
{
    class Tm1637DeviceDriver : public DeviceDriver, public ITm1637DeviceDriver
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        Tm1637DeviceDriver(
            M50::IDeviceModel& deviceModel,
            M50::SevenSegmentsDisplays::ITm1637DeviceModel& tm1637DeviceModel,
            uint8_t dataPin,
            uint8_t clockPin,
            M80::GpioService::IGpioService& gpioService,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities,
            M90::Log::ILog* log = nullptr);

        Tm1637DeviceDriver(
            const Tm1637DeviceDriver&) = delete;
        
        Tm1637DeviceDriver& operator=(
            const Tm1637DeviceDriver&) = delete;
        
        Tm1637DeviceDriver(
            Tm1637DeviceDriver&&) = delete;
        
        Tm1637DeviceDriver& operator=(
            Tm1637DeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Tm1637DeviceDriver() override;

        void Initialize() override;

        void SendToDisplay() override;

    private:
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& _tm1637DeviceModel;

        M80::GpioService::IGpioService& GetGpio();

        void Start();
        
        void WriteByte(uint8_t byte);
        
        void Stop();

        void SetPin(
            uint8_t pin,
            bool level);

        void MarkUnavailable();

        uint8_t _dataPin;

        uint8_t _clockPin;

        M80::GpioService::IGpioService& _gpioService;

        M90::Log::ILog* _log;

        bool _available;

        bool _errorLogged;

        bool _writeFailed;

        uint8_t _retryCount;
    };
}
