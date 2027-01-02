// @file Ws28xxDeviceDriver.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IWs28xxDeviceDriver.hpp"
#include "../DeviceDriver.hpp"
#include "IWs2812Rmt.hpp"
#include "../../M50_DeviceModels/Ws28xx/IWs28xxDeviceModel.hpp"
#include <cstdint>
#include <memory>
#include <vector>

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M50::Ws28xx
{
    class IWs28xxDeviceModel;
}

namespace M60::Ws28xx
{
    class IWs2812Rmt;

    class Ws28xxDeviceDriver : public DeviceDriver, public IWs28xxDeviceDriver
    {
    public:
        Ws28xxDeviceDriver(
            M50::IDeviceModel& deviceModel,
            M50::Ws28xx::IWs28xxDeviceModel& ws28xxDeviceModel,
            uint16_t numberOfLeds,
            IWs2812Rmt& ws2812rmt,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities);

        Ws28xxDeviceDriver(
            const Ws28xxDeviceDriver&) = delete;
        
        Ws28xxDeviceDriver& operator=(
            const Ws28xxDeviceDriver&) = delete;
        
        Ws28xxDeviceDriver(
            Ws28xxDeviceDriver&&) = delete;
        
        Ws28xxDeviceDriver& operator=(
            Ws28xxDeviceDriver&&) = delete;

        ~Ws28xxDeviceDriver() override;

        void Initialize() override;

        [[nodiscard]] bool WriteToLedStrip() override;

        void WaitForLedStrip() override;

    private:
        M50::Ws28xx::IWs28xxDeviceModel& _ws28xxDeviceModel;

        IWs2812Rmt& _ws2812Rmt;

        std::vector<M50::Ws28xx::IWs28xxDeviceModel::RgbStruct>
            _grbBuffer;

        bool _framePending;
    };
}
