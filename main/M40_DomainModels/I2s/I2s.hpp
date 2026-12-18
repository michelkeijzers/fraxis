// @file I2s.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DomainModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <vector>

namespace M50::I2s
{
    class II2sDeviceModel;
}

namespace M40::I2s
{
    class I2s : public DomainModel
    {
    public:
        static constexpr uint32_t SAMPLE_RATE = 16000;
    
        static constexpr uint16_t BITS_PER_SAMPLE = 16;
    
        static constexpr uint8_t CHANNELS = 1;
    
        static constexpr uint32_t BUFFER_SIZE = 1024;

        I2s(
            M50::I2s::II2sDeviceModel &i2sDeviceModel,
            M50::IDeviceModel &deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        ~I2s() = default;

        M50::I2s::II2sDeviceModel& GetI2sDeviceModel();

    private:
        M50::I2s::II2sDeviceModel& _i2sDeviceModel;
    };
}
