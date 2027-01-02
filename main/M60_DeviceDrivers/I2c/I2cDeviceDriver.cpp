// @file I2cDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cDeviceDriver.hpp"
#include "../../M00_System/BuildFlags.hpp"
#include "../../M80_Services/I2cService/I2cService.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../../M90_Utilities/Retry/Retry.hpp"

#ifdef ESP_PLATFORM
#include "esp_err.h"
#else
#include "../../M80_Services/WindowsEspErr.hpp"
#endif

namespace M60::I2c
{
namespace
{
#if FRAXIS_DISABLE_HARDWARE_RETRIES
constexpr uint8_t MAX_TRANSFER_ATTEMPTS = 1;
#else
constexpr uint8_t MAX_TRANSFER_ATTEMPTS = 3;
#endif
constexpr uint32_t TRANSFER_TIMEOUT_MS = 20;
} // namespace

I2cDeviceDriver::I2cDeviceDriver(uint8_t port, uint8_t sdaPin, uint8_t sclPin,
                                 uint32_t frequency,
                                 M80::I2cService::II2cService &i2cService,
                                 M90::Assert::IAssert &assert,
                                 M90::Log::ILog *log)
    : _port(port), _sdaPin(sdaPin), _sclPin(sclPin), _frequency(frequency),
      _i2cService(i2cService), _assert(assert), _log(log), _initialized(false)
{
    AssertValidPort(port);
    _assert.IsTrue(M30::Types::ETaskId::I2cTask,
                   frequency == 100'000 || frequency == 400'000,
                   "i2c Frequency should be 100 or 400 KHz");
}

    M80::I2cService::II2cService& I2cDeviceDriver::GetI2c()
    {
        return _i2cService;
    }

    void I2cDeviceDriver::AssertValidPort(
        uint8_t port)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask,
            GetI2c().IsValidPort(port),
            "i2c Port should be I2C_NUM_0 or I2C_NUM_1");
    }

    void I2cDeviceDriver::HandleFailure(int error)
    {
#if FRAXIS_DISABLE_HARDWARE_RETRIES
        (void)error;
#else
        if (error != ESP_ERR_TIMEOUT)
        {
            return;
        }

        const esp_err_t recovery = GetI2c().RecoverBus(_port);
        if ((recovery != ESP_OK) && (_log != nullptr))
        {
            _log->Text(M30::Types::ETaskId::I2cTask, "I2C bus recovery failed",
                       M30::Types::ELogLevel::Error);
        }
#endif
    }

    bool I2cDeviceDriver::IsInitialized() const { return _initialized; }

    bool I2cDeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_LCD2004 && FRAXIS_DISABLE_MCP23017 &&                   \
        FRAXIS_DISABLE_DS3231
        // No I2C device is enabled, so do not start the I2C bus.
        return false;
#endif
        const esp_err_t configResult =
            GetI2c().ParamConfig(_port, _sdaPin, _sclPin, _frequency);
        if (configResult != ESP_OK)
        {
            if (_log != nullptr)
            {
                _log->Text(M30::Types::ETaskId::I2cTask,
                           "Failed to param config",
                           M30::Types::ELogLevel::Error);
            }
            return false;
        }

        const esp_err_t installResult = GetI2c().DriverInstall(_port);
        if (installResult != ESP_OK)
        {
            if (_log != nullptr)
            {
                _log->Text(M30::Types::ETaskId::I2cTask,
                           "Failed to install I2C driver",
                           M30::Types::ELogLevel::Error);
            }
            return false;
        }

        _initialized = true;
        return true;
    }

    bool I2cDeviceDriver::Write(uint8_t deviceAddress, const uint8_t *data,
                                size_t length)
    {
        if (!IsInitialized())
        {
            return false;
        }

        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to write to device",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                lastError = GetI2c().MasterWriteToDevice(
                    _port, deviceAddress, data, length, TRANSFER_TIMEOUT_MS);
                return lastError == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
        }
        return success;
    }

    bool I2cDeviceDriver::Read(uint8_t deviceAddress, uint8_t *data,
                               size_t length)
    {
        if (!IsInitialized())
        {
            return false;
        }

        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to read from device",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                lastError = GetI2c().MasterReadFromDevice(
                    _port, deviceAddress, data, length, TRANSFER_TIMEOUT_MS);
                return lastError == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
        }
        return success;
    }

    bool I2cDeviceDriver::ReadRegister(uint8_t deviceAddress,
                                       uint8_t registerAddress, uint8_t &data)
    {
        if (!IsInitialized())
        {
            return false;
        }

        uint8_t value = 0;
        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to read register",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                void *cmd = GetI2c().CmdLinkCreate();
                if (cmd == nullptr)
                {
                    lastError = ESP_ERR_NO_MEM;
                    return false;
                }

                esp_err_t result = GetI2c().MasterStart(cmd);
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWriteRegisterAddress(
                        cmd, registerAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStart(cmd);
                }
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterReadByte(cmd, &value);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStop(cmd);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterCmdBegin(_port, cmd,
                                                     TRANSFER_TIMEOUT_MS);
                }
                GetI2c().CmdLinkDelete(cmd);
                lastError = result;
                return result == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
            return false;
        }

        data = value;
        return true;
    }

    bool I2cDeviceDriver::ReadRegister(uint8_t deviceAddress,
                                       uint8_t registerAddress, uint8_t *data,
                                       size_t length)
    {
        if (!IsInitialized())
        {
            return false;
        }

        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to read register",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                void *cmd = GetI2c().CmdLinkCreate();
                if (cmd == nullptr)
                {
                    lastError = ESP_ERR_NO_MEM;
                    return false;
                }

                esp_err_t result = GetI2c().MasterStart(cmd);
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWriteRegisterAddress(
                        cmd, registerAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStart(cmd);
                }
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterRead(cmd, data, length);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStop(cmd);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterCmdBegin(_port, cmd,
                                                     TRANSFER_TIMEOUT_MS);
                }
                GetI2c().CmdLinkDelete(cmd);
                lastError = result;
                return result == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
        }
        return success;
    }

    bool I2cDeviceDriver::WriteRegister(uint8_t deviceAddress,
                                        uint8_t registerAddress, uint8_t data)
    {
        if (!IsInitialized())
        {
            return false;
        }

        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to write register",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                void *cmd = GetI2c().CmdLinkCreate();
                if (cmd == nullptr)
                {
                    lastError = ESP_ERR_NO_MEM;
                    return false;
                }

                esp_err_t result = GetI2c().MasterStart(cmd);
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWriteRegisterAddress(
                        cmd, registerAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWriteByte(cmd, data);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStop(cmd);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterCmdBegin(_port, cmd,
                                                     TRANSFER_TIMEOUT_MS);
                }
                GetI2c().CmdLinkDelete(cmd);
                lastError = result;
                return result == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
        }
        return success;
    }

    bool I2cDeviceDriver::WriteRegister(uint8_t deviceAddress,
                                        uint8_t registerAddress,
                                        const uint8_t *data, size_t length)
    {
        if (!IsInitialized())
        {
            return false;
        }

        esp_err_t lastError = ESP_OK;
        const bool success = M90::Retry::Run(
            _log, M30::Types::ETaskId::I2cTask, "Failed to write register",
            MAX_TRANSFER_ATTEMPTS,
            [&](uint8_t)
            {
                void *cmd = GetI2c().CmdLinkCreate();
                if (cmd == nullptr)
                {
                    lastError = ESP_ERR_NO_MEM;
                    return false;
                }

                esp_err_t result = GetI2c().MasterStart(cmd);
                if (result == ESP_OK)
                {
                    result =
                        GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWriteRegisterAddress(
                        cmd, registerAddress);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterWrite(cmd, data, length);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterStop(cmd);
                }
                if (result == ESP_OK)
                {
                    result = GetI2c().MasterCmdBegin(_port, cmd,
                                                     TRANSFER_TIMEOUT_MS);
                }
                GetI2c().CmdLinkDelete(cmd);
                lastError = result;
                return result == ESP_OK;
            });

        if (!success)
        {
            HandleFailure(lastError);
        }
        return success;
    }
}
