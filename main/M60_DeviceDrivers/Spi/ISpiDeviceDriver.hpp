// @file ISpiDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M80::SpiService
{
    class ISpiService;
}

namespace M60::SpiService
{
    class ISpiDeviceDriver
    {
    public:
        virtual ~ISpiDeviceDriver() = default;

        virtual M80::SpiService::ISpiService& GetSpi() = 0;

        virtual bool Initialize() = 0;

        [[nodiscard]] virtual bool IsInitialized() const = 0;
    };
}
