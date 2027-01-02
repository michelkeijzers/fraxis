// @file SpiDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SpiDeviceDriver.hpp"
#include "../../M00_System/BuildFlags.hpp"
#include "../../M80_Services/SpiService/ISpiService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"

namespace M60::SpiService
{
SpiDeviceDriver::SpiDeviceDriver(uint8_t port, uint8_t mosiPin, uint8_t misoPin,
                                 uint8_t sclkPin, uint8_t csPin,
                                 uint32_t frequency,
                                 M80::SpiService::ISpiService &spiService,
                                 M90::Assert::IAssert &assert,
                                 M90::Log::ILog *log)
    : _port(port), _mosiPin(mosiPin), _misoPin(misoPin), _sclkPin(sclkPin),
      _csPin(csPin), _frequency(frequency), _spiService(spiService),
      _assert(assert), _log(log), _errorLogged(false), _initialized(false)
{
    AssertValidPort(port);
}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    SpiDeviceDriver::~SpiDeviceDriver() = default;

    M80::SpiService::ISpiService& SpiDeviceDriver::GetSpi()
    {
        return _spiService;
    }

    void SpiDeviceDriver::AssertValidPort(
        uint8_t port)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::SpiTask, GetSpi().IsValidPort(port), "SPI Port should be xxx");
        // NOSONAR TODO SPI
    }

    bool SpiDeviceDriver::IsInitialized() const { return _initialized; }

    bool SpiDeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_MICRO_SD_CARD
        return false;
#endif
        if (!GetSpi().ParamConfig(_port, _mosiPin, _misoPin, _sclkPin, _csPin,
                                  _frequency) ||
            !GetSpi().DriverInstall(_port))
        {
            if (!_errorLogged && (_log != nullptr))
            {
                _log->Text(M30::Types::ETaskId::SpiTask,
                           "SPI initialization failed",
                           M30::Types::ELogLevel::Error);
                _errorLogged = true;
            }
            return false;
        }

        _errorLogged = false;
        _initialized = true;
        return true;
    }

    // NOSONAR TODO SPI
    // void SpiDeviceDriver::Write(
    //     uint8_t deviceAddress, 
    //     const uint8_t* data, 
    //     size_t length)
    // {
    //     _assertIsTrue(
    //         M30::Types::ETaskId::SpiTask, IsInitialized());
    //     _assertIsTrue(
    //         M30::Types::ETaskId::SpiTask, 
    //         //GetI2c().MasterWriteToDevice(_port, deviceAddress, data, length, 1000), 
    //         "Failed to write to device");
    // }
    //
    // void SpiDeviceDriver::Read(
    //     uint8_t deviceAddress,
    //     uint8_t* data,
    //     size_t length)
    // {
    //     _assertIsTrue(
    //         M30::Types::ETaskId::I2cTask, IsInitialized());
    //     _assertIsTrue(
    //         M30::Types::ETaskId::I2cTask, 
    //         GetI2c().MasterReadFromDevice(_port, deviceAddress, data, length, 1000), 
    //         "Failed to read from device");
    // }
}
