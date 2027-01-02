// @file Mcp23017DeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IMcp23017DeviceDriver.hpp"
#include "../../DeviceDriver.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/IMcp23017DeviceModel.hpp"
#include <cstdint>

namespace M50
{
    class IDeviceModel;
}

namespace M80::GpioService
{
    class IGpioService;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

using InterruptFunctionPointer = void (*)(void*);

namespace M60::I2c
{
    class Mcp23017DeviceDriver : public DeviceDriver, public IMcp23017DeviceDriver
    {
    public:
        Mcp23017DeviceDriver(
            M50::IDeviceModel& deviceModel,
            M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel,
            I2c::II2cDeviceDriver& i2cDeviceDriver,
            bool enableInterrupt,
            uint8_t interruptPin,
            M80::GpioService::IGpioService& gpioService,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities,
            M90::Log::ILog* log = nullptr);

        Mcp23017DeviceDriver(
            const Mcp23017DeviceDriver&) = delete;
        
        Mcp23017DeviceDriver& operator=(
            const Mcp23017DeviceDriver&) = delete;
        
        Mcp23017DeviceDriver(
            Mcp23017DeviceDriver&&) = delete;
        
        Mcp23017DeviceDriver& operator=(
            Mcp23017DeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~Mcp23017DeviceDriver() override;

        II2cDeviceDriver& GetI2cDeviceDriver() override;
        
        void Initialize() override;

        [[nodiscard]] bool HasInterruptTriggered() const override;
        
        /// @remarks static method cannot be overridden.
        static void SetInterruptTriggered();
        
        uint16_t ReadLastInterrupGpioStates() override;

        uint16_t ReadGpioStates() override;

        void WriteToDriver() override;

    private:

        [[nodiscard]] M80::GpioService::IGpioService& GetGpio();

        bool SendInputPinsMask();

        bool InitializeInterrupts();
        
        bool InitializeInterruptOnEsp(
            uint8_t interruptPin);
        
        bool InitializeInterruptOnMcp23017();

        [[nodiscard]] uint8_t GetI2cAddress();

        bool WriteGpios(
            uint16_t gpioStates);

        void MarkUnavailable();

        M50::I2c::IMcp23017DeviceModel& _mcp23017DeviceModel;

        M60::I2c::II2cDeviceDriver& _i2cDeviceDriver;

        M80::GpioService::IGpioService& _gpioService;

        bool _enableInterrupt;

        uint8_t _interruptPin;

        M90::Log::ILog* _log;

        uint16_t _lastGpioStates;

        bool _available;

        bool _errorLogged;

        uint8_t _retryCount;
    };
}
