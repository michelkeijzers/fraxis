// @file Mcp23017DeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Mcp23017DeviceModel.hpp"
#include "../../../M30_Messages/Types.hpp"
#include "../../../M90_Utilities/Assert/Assert.hpp"
#include "../../../M90_Utilities/Log/Log.hpp"

namespace M50::I2c
{
    Mcp23017DeviceModel::Mcp23017DeviceModel(
        uint8_t i2cAddress,
        std::list<uint8_t>& inputBits,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceModel(assert, log, stringUtilities),
        _i2cAddress(i2cAddress),
        _inputPinsMask(0),
        _gpioStates(0)
    {
        for (auto bit : inputBits)
        {
            _inputPinsMask |= (1 << bit);
            _gpioStates |= (1 << bit); // Set input bits to 1
        }
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    Mcp23017DeviceModel::~Mcp23017DeviceModel() = default;

    uint8_t Mcp23017DeviceModel::GetI2cAddress() const
    {
        return _i2cAddress;
    }

    void Mcp23017DeviceModel::Initialize()
    {
        MarkInitialized();
    }

    uint16_t Mcp23017DeviceModel::GetInputPinsMask() const
    {
        return _inputPinsMask;
    }

    uint16_t Mcp23017DeviceModel::GetGpioStates() const
    {
        return _gpioStates;
    }

    /// @brief Sets the GpioService states.
    /// @details The GpioService states are set by theI2c driver delegate in M60 DeviceDrivers 
    /// layer, after an MCP23017 interrupt has been triggered.
    void Mcp23017DeviceModel::SetGpioStates(
        uint16_t gpioStates)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        _gpioStates = gpioStates;

    }

    bool Mcp23017DeviceModel::GetInputBit(
        uint8_t bit) const
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        GetAssert().IsTrue(
            M30::Types::ETaskId::I2cTask, 
            (_inputPinsMask&  (1 << bit)) != 0, 
            "bit is not an input pin");

        return (_gpioStates&  (1 << bit)) != 0;
    }

    void Mcp23017DeviceModel::SetOutputBit(
        uint8_t bit,
        bool state)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::I2cTask, IsInitialized());
        GetAssert().IsFalse(
            M30::Types::ETaskId::I2cTask, 
            (_inputPinsMask&  (1 << bit)) != 0, 
            "bit is not an output pin");

        uint16_t oldGpioStates = _gpioStates;
        if (state)
        {
            _gpioStates |= (1 << bit);
        }
        else
        {
            _gpioStates &= static_cast<uint16_t>(~(1 << bit));
        }


        if (oldGpioStates != _gpioStates)
        {
            MarkDirty();
        }
    }
}
