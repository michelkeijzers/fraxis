// @file HostI2cService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "HostI2cService.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017DeviceDriver.hpp"
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../M90_Utilities/Log/Log.hpp"

namespace M80::I2cService
{
    HostI2cService::HostI2cService(
        M90::Assert::IAssert& assert)
    :
        I2cService(assert),
        _deviceAddress(0),
        _registerAddress(0),
        _mcp23017_intcap(0)
    {}

    bool HostI2cService::IsValidPort(
        uint8_t port)
    {
        return (port == 0) || (port == 1);
    }

    esp_err_t HostI2cService::ParamConfig(
        uint8_t /* port */,
        uint8_t /* sdaPin */,
        uint8_t /* sclPin */,
        uint32_t /* frequency */)
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::DriverInstall(
        uint8_t /* port */)
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterWriteToDevice(
        uint8_t /* port */,
        uint8_t /* deviceAddress */,
        const uint8_t* /* data */,
        size_t /* length */,
        uint32_t /* timeoutInMs */)
    {
        // The simulator reads the device models during each full redraw.
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterReadFromDevice(
        uint8_t /* port */,
        uint8_t /* deviceAddress */,
        uint8_t* /* data */,
        size_t /* length */,
        uint32_t /* timeoutInMs */)
    {
        return ESP_OK;
    }

    void* HostI2cService::CmdLinkCreate() // NOSONAR: ESP expects void*
    {
        return (void*)0x12345678;
    }

    void HostI2cService::CmdLinkDelete(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        // No return value.
    }

    esp_err_t HostI2cService::MasterStart(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterWriteDeviceAddress(
        void* /* cmd */, // NOSONAR: ESP expects void*
        uint8_t deviceAddress)
    {
        _deviceAddress = deviceAddress;
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterWriteRegisterAddress(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t registerAddress)
    {
        _registerAddress = registerAddress;
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterWriteByte(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t /* byteToWrite */)
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterReadByte(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t* byteToRead)
    {
        if (_deviceAddress == DeviceSettings::I2C_ADDRESS_MCP23017)
        {
            // INTCAPA and GPIOA hold bits 8..15; INTCAPB and GPIOB hold bits 0..7.
            const bool highByteRegister =
                (_registerAddress == M60::I2c::MCP23017_INTCAPA) ||
                (_registerAddress == M60::I2c::MCP23017_GPIOA);
            *byteToRead = highByteRegister
                ? static_cast<uint8_t>(_mcp23017_intcap >> 8)
                : static_cast<uint8_t>(_mcp23017_intcap & 0xFF);
        }
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterWrite(
        void* /* cmd */, // NOSONAR: ESP expects void*
        const uint8_t* /* data */,
        size_t /* length */)
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterRead(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t* /* data */,
        size_t /* length */)
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterStop(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        return ESP_OK;
    }

    esp_err_t HostI2cService::MasterCmdBegin(
        uint8_t /* port */,
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint32_t /* timeoutInMs */)
    {
        return ESP_OK;
    }

    /// @brief Sets the MCP23017 GPIO and interrupt capture state returned by MasterReadByte.
    /// @param mcp23017_intcap GPIO state with bits 8..15 for port A and bits 0..7 for port B.
    void HostI2cService::SetMcp23017IntCapReturn(
        uint16_t mcp23017_intcap)
    {
        _mcp23017_intcap = mcp23017_intcap;
    }

    void HostI2cService::InjectMcp23017GpioStates(
        uint16_t gpioStates)
    {
        _mcp23017_intcap = gpioStates;
        M60::I2c::Mcp23017DeviceDriver::SetInterruptTriggered();
    }
}
