// @file SpiDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ISpiDeviceDriver.hpp"
#include "../DeviceDriver.hpp"
#include <cstdint>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M60::SpiService
{
    /// @brief SPI device driver.
    /// @remark This class not inheriting from DeviceDriver because it does not have a device model.
    class SpiDeviceDriver : public ISpiDeviceDriver
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        SpiDeviceDriver(
            uint8_t port,
            uint8_t mosiPin,
            uint8_t misoPin,
            uint8_t sclkPin,
            uint8_t csPin,
            uint32_t frequency,
            M80::SpiService::ISpiService& spiService,
            M90::Assert::IAssert& assert,
            M90::Log::ILog* log = nullptr);

        SpiDeviceDriver(
            const SpiDeviceDriver&) = delete;
        
        SpiDeviceDriver& operator=(
            const SpiDeviceDriver&) = delete;
        
        SpiDeviceDriver(
            SpiDeviceDriver&&) = delete;
        
        SpiDeviceDriver& operator=(
            SpiDeviceDriver&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~SpiDeviceDriver() override;

        M80::SpiService::ISpiService& GetSpi() override;
        
        bool Initialize() override;

        [[nodiscard]] bool IsInitialized() const override;

    private:
        void AssertValidPort(
            uint8_t port);

        uint8_t _port;
        
        uint8_t _mosiPin;
        
        uint8_t _misoPin;
        
        uint8_t _sclkPin;
        
        uint8_t _csPin;
        
        uint32_t _frequency;

        M80::SpiService::ISpiService& _spiService;

        M90::Assert::IAssert& _assert;

        M90::Log::ILog* _log;

        bool _errorLogged;

        bool _initialized;
    };
}
