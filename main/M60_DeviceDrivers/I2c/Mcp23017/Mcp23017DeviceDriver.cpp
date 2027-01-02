// @file Mcp23017DeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Mcp23017DeviceDriver.hpp"
#include "../../../M00_System/BuildFlags.hpp"
#include "../../../M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../M50_DeviceModels/IDeviceModel.hpp"
#include "../../../M80_Services/GpioService/GpioService.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"
#include "../../../M90_Utilities/Log/ILog.hpp"
#include "../../I2c/I2cDeviceDriver.hpp"
#include "Mcp23017InterruptHandler.hpp"
#include "Mcp23017Registers.hpp"
#include <atomic>

#ifdef ESP_PLATFORM
    #include "esp_attr.h"
#else // Windows
    #define IRAM_ATTR 
#endif // ESP_PLATFORM

namespace M60::I2c
{
constexpr uint8_t MCP_PORT_BIT_SHIFT = 8U;
constexpr uint8_t MCP_PORT_MASK = 0xFFU;

// NOLINTNEXTLINE(cppcoreguidelines-avoid-non-const-global-variables)
static std::atomic<bool> g_mcpInterruptTriggered{false}; // NOSONAR: not const

Mcp23017DeviceDriver::Mcp23017DeviceDriver(
    M50::IDeviceModel &deviceModel,
    M50::I2c::IMcp23017DeviceModel &mcp23017DeviceModel,
    I2c::II2cDeviceDriver &i2cDeviceDriver, bool enableInterrupt,
    uint8_t interruptPin, M80::GpioService::IGpioService &gpioService,
    M90::Assert::IAssert &assert,
    M90::String::IStringUtilities &stringUtilities, M90::Log::ILog *log)
    : DeviceDriver(deviceModel, assert, stringUtilities),
      _mcp23017DeviceModel(mcp23017DeviceModel),
      _i2cDeviceDriver(i2cDeviceDriver), _gpioService(gpioService),
      _enableInterrupt(enableInterrupt), _interruptPin(interruptPin), _log(log),
      _lastGpioStates(mcp23017DeviceModel.GetInputPinsMask())
{
    // No functionality required.
}

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Mcp23017DeviceDriver::~Mcp23017DeviceDriver() = default;

    uint8_t Mcp23017DeviceDriver::GetI2cAddress()
    {
        return _mcp23017DeviceModel.GetI2cAddress();
    }

    I2c::II2cDeviceDriver& Mcp23017DeviceDriver::GetI2cDeviceDriver()
    {
        return _i2cDeviceDriver;
    }

    void Mcp23017DeviceDriver::MarkUnavailable()
    {
        _available = false;
        _retryCount = 0;
        if (!_errorLogged && (_log != nullptr))
        {
            _log->Text(M30::Types::ETaskId::I2cTask, "MCP23017 unavailable",
                       M30::Types::ELogLevel::Error);
            _errorLogged = true;
        }
    }

    bool Mcp23017DeviceDriver::SendInputPinsMask()
    {
        uint16_t inputPinsMask = _mcp23017DeviceModel.GetInputPinsMask();

        auto directionPortA =
            static_cast<uint8_t>(inputPinsMask >> MCP_PORT_BIT_SHIFT);
        auto directionPortB =
            static_cast<uint8_t>(inputPinsMask & MCP_PORT_MASK);

        auto& deviceDriver = GetI2cDeviceDriver();
        const uint8_t i2cAddress = _mcp23017DeviceModel.GetI2cAddress();
        bool success = deviceDriver.WriteRegister(i2cAddress, MCP23017_IODIRA,
                                                  &directionPortA, 1);
        success =
            success && deviceDriver.WriteRegister(i2cAddress, MCP23017_IODIRB,
                                                  &directionPortB, 1);
        return success;
    }

    void Mcp23017DeviceDriver::Initialize()
    {
#if FRAXIS_DISABLE_MCP23017
        return;
#endif
        if (!SendInputPinsMask())
        {
            MarkUnavailable();
            return;
        }

        if (_enableInterrupt && !InitializeInterrupts())
        {
            if (_log != nullptr)
            {
                _log->Text(M30::Types::ETaskId::I2cTask,
                           "MCP23017 interrupt setup failed",
                           M30::Types::ELogLevel::Error);
            }
        }

        _available = true;
        _errorLogged = false;
        _retryCount = 0;
    }

    bool Mcp23017DeviceDriver::InitializeInterrupts()
    {
        if (!InitializeInterruptOnMcp23017())
        {
            return false;
        }
        return InitializeInterruptOnEsp(_interruptPin);
    }

    bool Mcp23017DeviceDriver::InitializeInterruptOnEsp(uint8_t interruptPin)
    {
        if (GetGpio().ConfigAsInterruptInput(interruptPin) != ESP_OK)
        {
            return false;
        }
        if (GetGpio().InstallIsrService() != ESP_OK)
        {
            return false;
        }
        return GetGpio().AddMcp23017InterruptHandler(
                   interruptPin, Mcp23017InterruptHandler, nullptr) == ESP_OK;
    }

    bool Mcp23017DeviceDriver::InitializeInterruptOnMcp23017()
    {
        auto& deviceDriver = GetI2cDeviceDriver();
        const auto& mcp23017DeviceModel = _mcp23017DeviceModel;
        const uint8_t i2cAddress = _mcp23017DeviceModel.GetI2cAddress();
        uint16_t inputPinsMask = mcp23017DeviceModel.GetInputPinsMask();

        bool success = deviceDriver.WriteRegister(
            i2cAddress, MCP23017_GPINTENA,
            static_cast<uint8_t>(inputPinsMask >>
                                 MCP_PORT_BIT_SHIFT)); // Port A

        success =
            success &&
            deviceDriver.WriteRegister(
                i2cAddress, MCP23017_GPINTENB,
                static_cast<uint8_t>(inputPinsMask & MCP_PORT_MASK)); // Port B

        // Compare against previous value (default).
        success = success && deviceDriver.WriteRegister(i2cAddress,
                                                        MCP23017_INTCONA, 0x00);
        success = success && deviceDriver.WriteRegister(i2cAddress,
                                                        MCP23017_INTCONB, 0x00);

        // Clear interrupt flags.
        uint8_t interruptCapture = 0;
        success =
            success && deviceDriver.ReadRegister(i2cAddress, MCP23017_INTCAPA,
                                                 interruptCapture);
        success =
            success && deviceDriver.ReadRegister(i2cAddress, MCP23017_INTCAPB,
                                                 interruptCapture);
        return success;
    }

    M80::GpioService::IGpioService& Mcp23017DeviceDriver::GetGpio()
    {
        return _gpioService;
    }

    /// @brief Reads GpioService states from last interrupt.
    /// @details ReadRegister of INTCAPA/B does NOT reset output pins and leaves the actual output 
    /// state unchanged.
    /// @return 
    uint16_t Mcp23017DeviceDriver::ReadLastInterrupGpioStates()
    {
#if FRAXIS_DISABLE_MCP23017
        return _lastGpioStates;
#endif
        if (!g_mcpInterruptTriggered.exchange(false, std::memory_order_acq_rel))
        {
            return _lastGpioStates;
        }
        if (!_available)
        {
            return _lastGpioStates;
        }

        auto& deviceDriver = GetI2cDeviceDriver();
        uint8_t i2cAddress = GetI2cAddress();
        uint8_t capA = 0;
        uint8_t capB = 0;
        if (!deviceDriver.ReadRegister(i2cAddress, MCP23017_INTCAPA, capA) ||
            !deviceDriver.ReadRegister(i2cAddress, MCP23017_INTCAPB, capB))
        {
            MarkUnavailable();
            return _lastGpioStates;
        }

        auto combined = static_cast<uint16_t>(
            (static_cast<uint16_t>(capA) << MCP_PORT_BIT_SHIFT) |
            static_cast<uint16_t>(capB));
        _lastGpioStates = combined;
        return combined;
    }

    /// @brief Reads the current GPIO levels and clears the interrupt flag.
    uint16_t Mcp23017DeviceDriver::ReadGpioStates()
    {
#if FRAXIS_DISABLE_MCP23017
        return _lastGpioStates;
#endif
        g_mcpInterruptTriggered.store(false, std::memory_order_release);

        if (!_available)
        {
#if FRAXIS_DISABLE_HARDWARE_RETRIES
            return _lastGpioStates;
#else
            constexpr uint8_t RETRY_POLL_INTERVAL = 50;
            if (++_retryCount >= RETRY_POLL_INTERVAL)
            {
                _retryCount = 0;
                Initialize();
            }
            if (!_available)
            {
                return _lastGpioStates;
            }
#endif
        }

        auto& deviceDriver = GetI2cDeviceDriver();
        uint8_t i2cAddress = GetI2cAddress();
        uint8_t gpioA = 0;
        uint8_t gpioB = 0;
        if (!deviceDriver.ReadRegister(i2cAddress, MCP23017_GPIOA, gpioA) ||
            !deviceDriver.ReadRegister(i2cAddress, MCP23017_GPIOB, gpioB))
        {
            MarkUnavailable();
            return _lastGpioStates;
        }

        auto combined = static_cast<uint16_t>(
            (static_cast<uint16_t>(gpioA) << MCP_PORT_BIT_SHIFT) |
            static_cast<uint16_t>(gpioB));
        _lastGpioStates = combined;
        _errorLogged = false;
        return combined;
    }

    bool Mcp23017DeviceDriver::HasInterruptTriggered() const
    {
#if FRAXIS_DISABLE_MCP23017
        return false;
#endif
        return g_mcpInterruptTriggered.load(std::memory_order_acquire);
    }

    /// @brief Sets interrupt triggered flag. This is the interrupt handler for the MCP23017 interrupt 
    /// pin.
    /* static */ void Mcp23017DeviceDriver::SetInterruptTriggered()
    {
        g_mcpInterruptTriggered.store(true, std::memory_order_release);
    }

    void Mcp23017DeviceDriver::WriteToDriver()
    {
#if FRAXIS_DISABLE_MCP23017
        return;
#endif
        if (GetDeviceModel().IsDirty())
        {
            if (!_available)
            {
                return;
            }
            uint16_t gpioStates = _mcp23017DeviceModel.GetGpioStates();
            if (!WriteGpios(gpioStates))
            {
                MarkUnavailable();
                return;
            }
            GetDeviceModel().ClearDirty();
        }
    }

    bool Mcp23017DeviceDriver::WriteGpios(uint16_t gpioStates)
    {
        auto portA = static_cast<uint8_t>((gpioStates >> MCP_PORT_BIT_SHIFT) &
                                          MCP_PORT_MASK);
        auto portB = static_cast<uint8_t>(gpioStates & MCP_PORT_MASK);

        auto& deviceDriver = GetI2cDeviceDriver();
        uint8_t i2cAddress = GetI2cAddress();
        bool success =
            deviceDriver.WriteRegister(i2cAddress, MCP23017_OLATA, &portA, 1);
        success = success && deviceDriver.WriteRegister(
                                 i2cAddress, MCP23017_OLATB, &portB, 1);
        return success;
    }
}
