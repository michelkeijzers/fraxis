#pragma once

#include "IDs3231DeviceModel.hpp"
#include "../../DeviceModel.hpp"
#include <cstdint>

namespace M60::I2c
{
    class Ds3231DeviceDriver;
}

namespace M50::I2c
{
    class Ds3231DeviceModel : public DeviceModel, public IDs3231DeviceModel
    {
    public:
        Ds3231DeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        Ds3231DeviceModel(
            const Ds3231DeviceModel&) = delete;

        Ds3231DeviceModel& operator=(
            const Ds3231DeviceModel&) = delete;

        Ds3231DeviceModel(
            Ds3231DeviceModel&&) = delete;

        Ds3231DeviceModel& operator=(
            Ds3231DeviceModel&&) = delete;

        ~Ds3231DeviceModel() override;

        [[nodiscard]] uint8_t GetI2cAddress() const override;

        void SetI2cAddress(
            uint8_t i2cAddress) override;
        
        void Initialize() override;

        void SetDs3231DeviceDriver(
            M60::I2c::Ds3231DeviceDriver& ds3231DeviceDriver);

        [[nodiscard]] Types::DateTimeStamp GetDateTime() override;

        void SetDateTime(
            const Types::DateTimeStamp dateTimeStamp) override;

        [[nodiscard]] float GetTemperature() override;

    private:
        uint8_t _i2cAddress;

        Types::DateTimeStamp _dateTimeStamp;

        float _temperature;

        M60::I2c::Ds3231DeviceDriver* _ds3231DeviceDriver;
    };
}