// @file I2sDac.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../DomainModel.hpp"
#include "../../../M30_Messages/Types.hpp"
#include <cstdint>
#include <vector>

namespace M50::I2s
{
    class IMax53987aDeviceModel;
}

namespace M40::I2s
{
    class I2sDac : public DomainModel
    {
    public:
        static constexpr uint32_t SAMPLE_RATE = 16000;
    
        static constexpr uint16_t BITS_PER_SAMPLE = 16;
    
        static constexpr uint8_t CHANNELS = 1;
    
        static constexpr uint32_t BUFFER_SIZE = 1024;

        I2sDac(
            M50::I2s::IMax53987aDeviceModel& max53987aDeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        I2sDac(
            const I2sDac&) = delete;

        I2sDac& operator=(
            const I2sDac&) = delete;

        I2sDac(
            I2sDac&&) = delete;

        I2sDac& operator=(
            I2sDac&&) = delete;

        ~I2sDac() override = default;

        void WriteSamples(
            const int16_t* buffer,
            size_t length);

        M50::I2s::IMax53987aDeviceModel& GetMax53987aDeviceModel();

    private:
        M50::I2s::IMax53987aDeviceModel& _max53987aDeviceModel;
    };
}
