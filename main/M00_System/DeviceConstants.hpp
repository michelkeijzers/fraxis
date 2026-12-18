// @file DeviceConstants.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M00
{
class DeviceConstants
{
public:
    static constexpr uint32_t I2C_FREQUENCY_STANDARD_MODE   = 100'000;
    static constexpr uint32_t I2C_FREQUENCY_FAST_MODE       = 400'000;

    static constexpr uint32_t SPI_DEFAULT_FREQUENCY = 20'000'000;
};
}
