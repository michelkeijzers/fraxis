// @file II2cDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DeviceDriver.hpp"
#include <cstdint>
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

namespace M80::I2cService
{
    class II2cService;
}

namespace M60::I2c
{
    class II2cDeviceDriver
    {
    public:
        II2cDeviceDriver() = default;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        virtual ~II2cDeviceDriver() = default;

        virtual M80::I2cService::II2cService& GetI2c() = 0;

        virtual bool Initialize() = 0;

        virtual bool Read(uint8_t deviceAddress, uint8_t *data,
                          size_t length) = 0;

        virtual bool Write(uint8_t deviceAddress, const uint8_t *data,
                           size_t length) = 0;

        virtual bool ReadRegister(uint8_t deviceAddress,
                                  uint8_t registerAddress, uint8_t &data) = 0;

        virtual bool ReadRegister(uint8_t deviceAddress,
                                  uint8_t registerAddress, uint8_t *data,
                                  size_t length) = 0;

        virtual bool WriteRegister(uint8_t deviceAddress,
                                   uint8_t registerAddress, uint8_t data) = 0;

        virtual bool WriteRegister(uint8_t deviceAddress,
                                   uint8_t registerAddress, const uint8_t *data,
                                   size_t length) = 0;
    };
}
