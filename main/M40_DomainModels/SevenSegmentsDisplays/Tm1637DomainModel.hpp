// @file Tm1637DomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../DomainModel.hpp"
#include "../../M30_Messages/Types.hpp"
#include <cstdint>
#include <array>

namespace M50
{
    class IDeviceModel;
}

namespace M50::SevenSegmentsDisplays
{
    class ITm1637DeviceModel;
}

namespace M40::SevenSegmentsDisplays
{
    class Tm1637DomainModel : public DomainModel
    {
    public:
        Tm1637DomainModel(
            M50::SevenSegmentsDisplays::ITm1637DeviceModel& tm1637DeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        Tm1637DomainModel(
            const Tm1637DomainModel&) = delete;

        Tm1637DomainModel& operator=(
            const Tm1637DomainModel&) = delete;

        Tm1637DomainModel(
            Tm1637DomainModel&&) = delete;
    
        Tm1637DomainModel& operator=(
            Tm1637DomainModel&&) = delete;

        ~Tm1637DomainModel() override = default;

        M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetTm1637DeviceModel();

        void Enable(
            bool enable);

        void SetBrightness(
            uint8_t brightness);

        void SetValue(
            uint32_t value);

        void SetTime(
            uint8_t first, 
            uint8_t second);

    private:
        enum EFormat : uint8_t
        {
            Value, 
            Time
        };

        EFormat _format;

        /// @brief Shows value in case of format Value.
        uint32_t _value;

        /// @brief Shows first two digits in case of format Time.
        uint8_t _first;

        /// @brief Shows second two digits in case of format Time.
        uint8_t _second;

        M50::SevenSegmentsDisplays::ITm1637DeviceModel& _tm1637DeviceModel;
    };
}
