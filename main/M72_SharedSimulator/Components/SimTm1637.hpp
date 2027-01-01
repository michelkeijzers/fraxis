// @file SimTm1637.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../ISimulatorCanvas.hpp"
#include <cstdint>
#include <string>

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
}

namespace M70::Components
{
    class SimTm1637
    {
    public:
        SimTm1637(
            bool hasColon,
            uint16_t x,
            uint16_t y);

        ~SimTm1637();

        // TODO: Check if can be done by constructor
        void SetDeviceModel(
            M50::SevenSegmentsDisplays::ITm1637DeviceModel& deviceModel);

        void Update(
            ISimulatorCanvas& canvas);

    private:
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetDeviceModel();

        uint16_t D(
            uint16_t value) const;

        std::string GetStringRepresentation();

        bool _hasColon;

        uint16_t _x;
        uint16_t _y;

        M50::SevenSegmentsDisplays::ITm1637DeviceModel* _deviceModel;
    };
}
