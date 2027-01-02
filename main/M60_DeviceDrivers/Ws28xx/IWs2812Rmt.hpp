// @file IWs2812Rmt.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M60::Ws28xx
{
    class IWs2812Rmt
    {
    public:
        virtual ~IWs2812Rmt() = default;

        virtual bool Initialize() = 0;

        virtual bool Transmit(
            const uint8_t* grb_data) = 0;

        virtual bool WaitUntilDone() = 0;
    };
}
