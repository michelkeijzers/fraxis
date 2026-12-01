#pragma once

#include "IDateTime.hpp"
#include "../../DomainModel.hpp"
#include <cstdint>

namespace M50::I2c
{
    class IDs3231DeviceModel;
}

namespace M40::I2c
{
    class DateTime : public DomainModel, public IDateTime
    {
    public:
        DateTime(
            M50::I2c::IDs3231DeviceModel& ds3231DeviceModel,
            M50::IDeviceModel& deviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);

        DateTime(
            const DateTime&) = delete;

        DateTime& operator=(
            const DateTime&) = delete;

        DateTime(
            DateTime&&) = delete;

        DateTime& operator=(
            DateTime&&) = delete;

        ~DateTime() override = default;

        [[nodiscard]] M50::I2c::IDs3231DeviceModel& GetDs3231DeviceModel() override;

        [[nodiscard]] Types::DateTimeStamp GetDateTime() const override;

        void SetDateTime(
            const Types::DateTimeStamp dateTime) override;

        [[nodiscard]] float GetTemperature() const override;

    private:
        M50::I2c::IDs3231DeviceModel& _ds3231DeviceModel;
    };
}
