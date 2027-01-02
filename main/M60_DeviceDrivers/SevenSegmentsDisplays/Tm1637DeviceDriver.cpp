// @file Tm1637DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Tm1637DeviceDriver.hpp"
#include "../../M00_System/BuildFlags.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M80_Services/GpioService/GpioService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"

namespace M60::SevenSegmentsDisplays
{
Tm1637DeviceDriver::Tm1637DeviceDriver(
    M50::IDeviceModel &deviceModel,
    M50::SevenSegmentsDisplays::ITm1637DeviceModel &tm1637DeviceModel,
    uint8_t dataPin, uint8_t clockPin,
    M80::GpioService::IGpioService &gpioService, M90::Assert::IAssert &assert,
    M90::String::IStringUtilities &stringUtilities, M90::Log::ILog *log)
    : DeviceDriver(deviceModel, assert, stringUtilities),
      _tm1637DeviceModel(tm1637DeviceModel), _dataPin(dataPin),
      _clockPin(clockPin), _gpioService(gpioService), _log(log),
      _available(false), _errorLogged(false), _writeFailed(false),
      _retryCount(0)
{
    assert.IsEsp32Pin(M30::Types::ETaskId::I2cTask, uint8_t(clockPin),
                      "Clock pin");
    assert.IsEsp32Pin(M30::Types::ETaskId::I2cTask, uint8_t(dataPin),
                      "Data pin");
}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Tm1637DeviceDriver::~Tm1637DeviceDriver() = default;

    void Tm1637DeviceDriver::MarkUnavailable()
    {
        _available = false;
        _retryCount = 0;
        if (!_errorLogged && (_log != nullptr))
        {
            _log->Text(M30::Types::ETaskId::I2cTask, "TM1637 unavailable",
                       M30::Types::ELogLevel::Error);
            _errorLogged = true;
        }
    }

    void Tm1637DeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_TM1637
        return;
#endif
        _writeFailed = false;
        if (GetGpio().ConfigAsOutput(_clockPin) != ESP_OK)
        {
            _writeFailed = true;
        }
        if (GetGpio().ConfigAsOutput(_dataPin) != ESP_OK)
        {
            _writeFailed = true;
        }

        SetPin(_clockPin, true);
        SetPin(_dataPin, true);

        if (_writeFailed)
        {
            MarkUnavailable();
            return;
        }

        MarkInitialized();
        _available = true;
        _errorLogged = false;
        _retryCount = 0;
    }

    void Tm1637DeviceDriver::SetPin(uint8_t pin, bool level)
    {
        if (!_writeFailed && (GetGpio().SetLevel(pin, level) != ESP_OK))
        {
            _writeFailed = true;
        }
    }

    M80::GpioService::IGpioService& Tm1637DeviceDriver::GetGpio()
    {
        return _gpioService;
    }

    void Tm1637DeviceDriver::SendToDisplay()
    {
#if FRAXIS_DISABLE_TM1637
        return;
#endif
        if (!_available || !IsInitialized())
        {
#if FRAXIS_DISABLE_HARDWARE_RETRIES
            return;
#else
            constexpr uint8_t RETRY_UPDATE_INTERVAL = 10;
            if (++_retryCount >= RETRY_UPDATE_INTERVAL)
            {
                _retryCount = 0;
                Initialize();
            }
            return;
#endif
        }

        auto& tm1637DeviceModel = 
            static_cast<M50::SevenSegmentsDisplays::ITm1637DeviceModel&>(_tm1637DeviceModel);

        _writeFailed = false;
        Start();
        WriteByte(0x40);
        Stop();

        for (uint8_t index = 0; index < tm1637DeviceModel.GetNumberOfDigits(); index++)
        {
            if (tm1637DeviceModel.IsCharacterDirty(index))
            {
                Start();
                WriteByte(0xC0 | index); // Address
                WriteByte(static_cast<uint8_t>(
                    tm1637DeviceModel.GetCharacter(index)));
                Stop();
            }
        }

        Start();
        if (tm1637DeviceModel.IsEnabled() &&
            (tm1637DeviceModel.GetBrightness() > 0U))
        {
            WriteByte(0x88 | tm1637DeviceModel.GetBrightness());
        }
        else
        {
            WriteByte(0x80); // Display off
        }
        Stop();

        if (_writeFailed)
        {
            MarkUnavailable();
            return;
        }

        tm1637DeviceModel.ClearDirty();
    }

    void Tm1637DeviceDriver::Start()
    {
        SetPin(_dataPin, true);
        SetPin(_clockPin, true);
        GetGpio().DelayUs(3);

        SetPin(_dataPin, false);
        GetGpio().DelayUs(3);
    }

    void Tm1637DeviceDriver::WriteByte(
        uint8_t data) // NOSONAR: ESP32 expect uint8_t
    {
        // Send 8 bits, LSB first
        for (int index = 0; index < 8; index++)
        {
            SetPin(_clockPin, false);
            GetGpio().DelayUs(3);

            SetPin(_dataPin, (data >> index) & 0x01);
            GetGpio().DelayUs(3);

            SetPin(_clockPin, true);
            GetGpio().DelayUs(3);
        }
    }

    void Tm1637DeviceDriver::Stop()
    {
        SetPin(_clockPin, false);
        GetGpio().DelayUs(3);

        SetPin(_dataPin, false);
        GetGpio().DelayUs(3);

        SetPin(_clockPin, true);
        GetGpio().DelayUs(3);

        SetPin(_dataPin, true);
        GetGpio().DelayUs(3);
    }
}
