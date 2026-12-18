// @file WindowsI2cService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsI2cService.hpp"
#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M60_DeviceDrivers/I2c/Mcp23017/Mcp23017Registers.hpp"
#include "../../M70_WindowsGdi/GdiSimulator.hpp"
#include "../../M90_Utilities/Log/Log.hpp"
#include <windows.h> // NOSONAR S3806 non portable path

namespace M80::I2cService
{
    WindowsI2cService::WindowsI2cService(
        M90::Assert::IAssert& assert)
    :
        I2cService(assert),
        _deviceAddress(0),
        _registerAddress(0),
        _mcp23017_intcap(0)
    {}

    bool WindowsI2cService::IsValidPort(
        uint8_t port)
    {
        return (port == 0) || (port == 1);
    }

    esp_err_t WindowsI2cService::ParamConfig(
        uint8_t /* port */,
        uint8_t /* sdaPin */,
        uint8_t /* sclPin */,
        uint32_t /* frequency */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::DriverInstall(
        uint8_t /* port */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterWriteToDevice(
        uint8_t /* port */,
        uint8_t deviceAddress,
        const uint8_t* /* data */,
        size_t /* length */,
        uint32_t /* timeoutInMs */)
    {
        if (deviceAddress == DeviceSettings::I2C_ADDRESS_LCD2004)
        {
            PostMessage(
                M70::simulatorContext.hWndMain, 
                M70::WM_LCD2004_UPDATE, 0, 0);
        }
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterReadFromDevice(
        uint8_t /* port */,
        uint8_t /* deviceAddress */,
        uint8_t* /* data */,
        size_t /* length */,
        uint32_t /* timeoutInMs */)
    {
        return ESP_OK;
    }

    void* WindowsI2cService::CmdLinkCreate() // NOSONAR: ESP expects void*
    {
        return (void*)0x12345678;
    }

    void WindowsI2cService::CmdLinkDelete(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        // No return value.
    }

    esp_err_t WindowsI2cService::MasterStart(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterWriteDeviceAddress(
        void* /* cmd */, // NOSONAR: ESP expects void*
        uint8_t deviceAddress)
    {
        _deviceAddress = deviceAddress;
        if (deviceAddress == DeviceSettings::I2C_ADDRESS_MCP23017)
        {
            PostMessage(
                M70::simulatorContext.hWndMain, 
                M70::WM_MCP23017_OUTPUT_UPDATE, 0, 0);
        }
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterWriteRegisterAddress(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t registerAddress)
    {
        _registerAddress = registerAddress;
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterWriteByte(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t /* byteToWrite */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterReadByte(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t* byteToRead)
    {
        if (_deviceAddress == DeviceSettings::I2C_ADDRESS_MCP23017)
        {
            if (_registerAddress == M60::I2c::MCP23017_INTCAPA)
            {
                *byteToRead = _mcp23017_intcap >> 8;
            }
            else
            {
                *byteToRead = _mcp23017_intcap&  0xff;
            }
        }
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterWrite(
        void* /* cmd */, // NOSONAR: ESP expects void*
        const uint8_t* /* data */,
        size_t /* length */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterRead(
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint8_t* /* data */,
        size_t /* length */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterStop(
        void* /* cmd */) // NOSONAR: ESP expects void*
    {
        return ESP_OK;
    }

    esp_err_t WindowsI2cService::MasterCmdBegin(
        uint8_t /* port */,
        void* /* cmd */,  // NOSONAR: ESP expects void*
        uint32_t /* timeoutInMs */)
    {
        return ESP_OK;
    }

    /// @brief Sets MCP23017 INTCAP_A/INTCAP_B values to return for MasterReadByte
    /// @param mcp23017_intcap 
    void WindowsI2cService::SetMcp23017IntCapReturn(
        uint16_t mcp23017_intcap)
    {
        _mcp23017_intcap = mcp23017_intcap;
    }
}
