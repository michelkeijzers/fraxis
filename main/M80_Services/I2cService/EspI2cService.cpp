// @file EspI2cService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspI2cService.hpp"
#include "driver/i2c.h"
#include "esp_err.h"

namespace M80::I2cService
{
    EspI2cService::EspI2cService(
        M90::Assert::IAssert& assert)
    :
        I2cService(assert)
    {
        // No functionality required.
    }

    bool EspI2cService::IsValidPort(
        uint8_t port)
    {
        return (port == I2C_NUM_0) || (port == I2C_NUM_1);
    }

    esp_err_t EspI2cService::ParamConfig(
        uint8_t port,
        uint8_t sdaPin,
        uint8_t sclPin,
        uint32_t frequency)
    {
        i2c_config_t conf;
        conf.mode = I2C_MODE_MASTER;
        conf.sda_io_num = sdaPin;
        conf.scl_io_num = sclPin;
        conf.sda_pullup_en = GPIO_PULLUP_ENABLE;
        conf.scl_pullup_en = GPIO_PULLUP_ENABLE;
        conf.master.clk_speed = { frequency };
        return i2c_param_config(static_cast<i2c_port_t>(port),& conf);
    }

    esp_err_t EspI2cService::DriverInstall(
        uint8_t port)
    {
        return i2c_driver_install(static_cast<i2c_port_t>(port), I2C_MODE_MASTER, 0, 0, 0);
    }

    esp_err_t EspI2cService::RecoverBus(
        uint8_t port)
    {
        if (!IsValidPort(port))
        {
            return ESP_ERR_INVALID_ARG;
        }

        const auto i2cPort = static_cast<i2c_port_t>(port);
        (void)i2c_reset_tx_fifo(i2cPort);
        (void)i2c_reset_rx_fifo(i2cPort);

        void* cmd = CmdLinkCreate();
        if (cmd == nullptr)
        {
            return ESP_ERR_NO_MEM;
        }

        esp_err_t result = MasterStop(cmd);
        if (result == ESP_OK)
        {
            result = MasterCmdBegin(port, cmd, 10);
        }
        CmdLinkDelete(cmd);
        return result;
    }

    esp_err_t EspI2cService::MasterWriteToDevice(
        uint8_t port,
        uint8_t deviceAddress,
        const uint8_t* data,
        size_t length,
        uint32_t timeoutInMs)
    {
        return i2c_master_write_to_device(
            static_cast<i2c_port_t>(port),
            deviceAddress,
            data,
            length,
            timeoutInMs / portTICK_PERIOD_MS);
    }

    esp_err_t EspI2cService::MasterReadFromDevice(
        uint8_t port,
        uint8_t deviceAddress,
        uint8_t* data,
        size_t length,
        uint32_t timeoutInMs)
    {
        return i2c_master_read_from_device(
            static_cast<i2c_port_t>(port),
            deviceAddress,
            data,
            length,
            timeoutInMs / portTICK_PERIOD_MS);
    }

    void* EspI2cService::CmdLinkCreate()
    {
        return i2c_cmd_link_create();
    }

    void EspI2cService::CmdLinkDelete(
        void* cmd)
    {
        i2c_cmd_link_delete(cmd);
    }

    esp_err_t EspI2cService::MasterStart(
        void* cmd)
    {
        return i2c_master_start(cmd);
    }

    esp_err_t EspI2cService::MasterWriteDeviceAddress(
        void* cmd,
        uint8_t deviceAddress)
    {
        return i2c_master_write_byte(cmd, (deviceAddress << 1) | I2C_MASTER_WRITE, true);
    }

    esp_err_t EspI2cService::MasterWriteRegisterAddress(
        void* cmd,
        uint8_t registerAddress)
    {
        return MasterWriteByte(cmd, registerAddress);
    }

    esp_err_t EspI2cService::MasterWriteByte(
        void* cmd,
        uint8_t byteToWrite)
    {
        return i2c_master_write_byte(cmd, byteToWrite, true);
    }

    esp_err_t EspI2cService::MasterReadByte(
        void* cmd,
        uint8_t* byteToRead)
    {
        return i2c_master_read(cmd, byteToRead, 1, I2C_MASTER_LAST_NACK);
    }

    esp_err_t EspI2cService::MasterWrite(
        void* cmd,
        const uint8_t* data,
        size_t length)
    {
        return i2c_master_write(cmd, data, length, true);
    }

    esp_err_t EspI2cService::MasterRead(
        void* cmd,
        uint8_t* data,
        size_t length)
    {
        return i2c_master_read(cmd, data, length, I2C_MASTER_LAST_NACK);
    }

    esp_err_t EspI2cService::MasterStop(
        void* cmd)
    {
        return i2c_master_stop(cmd);
    }

    esp_err_t EspI2cService::MasterCmdBegin(
        uint8_t port,
        void* cmd,
        uint32_t timeoutInMs)
    {
        return i2c_master_cmd_begin(
            static_cast<i2c_port_t>(port),
            cmd,
            timeoutInMs / portTICK_PERIOD_MS);
    }
}

#endif // ESP_PLATFORM
