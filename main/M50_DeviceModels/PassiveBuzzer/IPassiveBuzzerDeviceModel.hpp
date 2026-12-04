#pragma once

#include "../../M50_DeviceModels/IDeviceModel.hpp"
#include <cstdint>

namespace M50::PassiveBuzzer
{
    class IPassiveBuzzerDeviceModel
    {
    public:
        virtual ~IPassiveBuzzerDeviceModel() = default;

        [[nodiscard]] virtual uint32_t GetFrequency() const = 0;

        virtual void SetFrequency(uint32_t frequency) = 0;

        [[nodiscard]] virtual bool IsPlaying() const = 0;

        virtual void SetPlaying(bool playing) = 0;
    };
} // namespace M50::PassiveBuzzer