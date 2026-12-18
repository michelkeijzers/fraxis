// @file I2cDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "I2cDeviceDriver.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../../M80_Services/I2cService/I2cService.hpp"

#ifdef ESP_PLATFORM
#include "esp_err.h"
#else
#include "../../M80_Services/WindowsEspErr.hpp"
#endif

namespace M60::I2c
{
    I2cDeviceDriver::I2cDeviceDriver(
        uint8_t port,
        uint8_t sdaPin,
        uint8_t sclPin,
        uint32_t frequency,
        M80::I2cService::II2cService& i2cService,
        M90::Assert::IAssert& assert)
    : 
        _port(port),
        _sdaPin(sdaPin),
        _sclPin(sclPin),
        _frequency(frequency),
        _i2cService(i2cService),
        _assert(assert)
    {
        AssertValidPort(port);
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask,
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

    void I2cDeviceDriver::Initialize()
    {
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().ParamConfig(_port, _sdaPin, _sclPin, _frequency),
            ESP_OK,
            "Failed to param config");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().DriverInstall(_port),
            ESP_OK,
            "Failed to install I2C driver");
        MarkInitialized();
    }

    void I2cDeviceDriver::Write(
        uint8_t deviceAddress,
        const uint8_t* data,
        size_t length)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteToDevice(
                _port, deviceAddress, data, length, 1000),
            ESP_OK,
            "Failed to write to device");
    }

    void I2cDeviceDriver::Read(
        uint8_t deviceAddress,
        uint8_t* data,
        size_t length)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterReadFromDevice(_port, deviceAddress, data, length, 1000),
            ESP_OK,
            "Failed to read from device");
    }

    uint8_t I2cDeviceDriver::ReadRegister(
        uint8_t deviceAddress,
        uint8_t registerAddress)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());

        uint8_t value = 0;
        void* cmd = GetI2c().CmdLinkCreate();
        _assert.IsNotNullptr(
            M30::Types::ETaskId::I2cTask, cmd, "CmdLinkCreate");

        // Write register address
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteRegisterAddress(cmd, registerAddress),
            ESP_OK,
            "Failed to write register address");

        // Read one byte
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterReadByte(cmd,& value),
            ESP_OK,
            "Failed to read value");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStop(cmd),
            ESP_OK,
            "Failed master stop");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterCmdBegin(_port, cmd, 10),
            ESP_OK,
            "Failed to master cmd begin");
        GetI2c().CmdLinkDelete(cmd);

        return value;
    }

    void I2cDeviceDriver::ReadRegister(
        uint8_t deviceAddress,
        uint8_t registerAddress,
        uint8_t* data,
        size_t length)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());

        void* cmd = GetI2c().CmdLinkCreate();
        _assert.IsNotNullptr(
            M30::Types::ETaskId::I2cTask, cmd, "CmdLinkCreate");

        // Write register address
        _assert.Equals(M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteRegisterAddress(cmd, registerAddress),
            ESP_OK,
            "Failed to write register address");

        // Read data
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterRead(cmd, data, length),
            ESP_OK,
            "Failed to read value");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStop(cmd),
            ESP_OK,
            "Failed master stop");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterCmdBegin(_port, cmd, 10),
            ESP_OK,
            "Failed to master cmd begin");
        GetI2c().CmdLinkDelete(cmd);
    }

    void I2cDeviceDriver::WriteRegister(
        uint8_t deviceAddress,
        uint8_t registerAddress,
        uint8_t value)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());

        void* cmd = GetI2c().CmdLinkCreate();
        _assert.IsNotNullptr(
            M30::Types::ETaskId::I2cTask, cmd, "CmdLinkCreate");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteRegisterAddress(cmd, registerAddress),
            ESP_OK,
            "Failed to write register address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteByte(cmd, value),
            ESP_OK,
            "Failed to write value");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStop(cmd),
            ESP_OK,
            "Failed master stop");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterCmdBegin(_port, cmd, 10),
            ESP_OK,
            "Failed to master cmd begin");
        GetI2c().CmdLinkDelete(cmd);
    }

    void I2cDeviceDriver::WriteRegister(
        uint8_t deviceAddress,
        uint8_t registerAddress,
        const uint8_t* data,
        size_t length)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::I2cTask, IsInitialized());

        void* cmd = GetI2c().CmdLinkCreate();
        _assert.IsNotNullptr(
            M30::Types::ETaskId::I2cTask, cmd, "CmdLinkCreate");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStart(cmd),
            ESP_OK,
            "Failed master start 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteDeviceAddress(cmd, deviceAddress),
            ESP_OK,
            "Failed to write device address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWriteRegisterAddress(cmd, registerAddress),
            ESP_OK,
            "Failed to write register address 2");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterWrite(cmd, data, length),
            ESP_OK,
            "Failed to write");
        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterStop(cmd),
            ESP_OK,
            "Failed master stop");

        _assert.Equals(
            M30::Types::ETaskId::I2cTask,
            GetI2c().MasterCmdBegin(_port, cmd, 50),
            ESP_OK,
            "Failed to master cmd begin");
        GetI2c().CmdLinkDelete(cmd);
    }
}
