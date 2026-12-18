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

        virtual void Initialize() = 0;
    };
}
