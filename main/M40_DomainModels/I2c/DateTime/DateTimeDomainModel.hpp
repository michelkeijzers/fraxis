// @file DateTimeDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IDateTimeDomainModel.hpp"
#include "../../DomainModel.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M40::I2c
{
    class DateTimeDomainModel : public DomainModel, public IDateTimeDomainModel
    {
    public:
        DateTimeDomainModel(
            M50::IDeviceModel& deviceModel,
            M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        DateTimeDomainModel(
            const DateTimeDomainModel&) = delete;

        DateTimeDomainModel& operator=(
            const DateTimeDomainModel&) = delete;

        DateTimeDomainModel(
            DateTimeDomainModel&&) = delete;

        DateTimeDomainModel& operator=(
            DateTimeDomainModel&&) = delete;

        ~DateTimeDomainModel() override = default;

        [[nodiscard]] M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel() override;

        [[nodiscard]] M30::Types::DateTimeStamp GetDateTime() const override;

        void SetDateTime(
            const M30::Types::DateTimeStamp dateTime) override;

        [[nodiscard]] float GetTemperature() const override;

    private:
        M50::I2c::IDs3231DeviceModel& _ds3231DeviceModel;
    };
}
