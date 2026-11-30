// @file Tm1637DeviceDriverTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../../main/M60_DeviceDrivers/SevenSegmentsDisplays/Tm1637DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/SevenSegmentsDisplays/ITm1637DeviceDriver.hpp"
#include "../../../../../main/M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../../../../main/M90_Utilities/Time/ITimeUtilities.hpp"
#include "../../../../../main/M60_DeviceDrivers/IDeviceDriver.hpp"
#include "../../../../../main/M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../../../../main/M80_Services/Gpio/IGpio.hpp"
#include "../../../M90_Utilities/TestDoubles.hpp"
#include "../../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include <utility>
#include <vector>

namespace M60::Tm1637::Tests
{
    class TestGpio : public M80::Gpio::IGpio
    {
    public:
        esp_err_t ConfigAsOutput(uint8_t pin) override { outputPins.push_back(pin); return ESP_OK; }
        esp_err_t ConfigAsInterruptInput(uint8_t) override { return ESP_OK; }
        esp_err_t SetLevel(uint8_t pin, bool level) override
        {
            levels.emplace_back(pin, level);
            return ESP_OK;
        }
        esp_err_t InstallIsrService() override { return ESP_OK; }
        esp_err_t AddMcp23017InterruptHandler(int, void (*)(void*), void*) override { return ESP_OK; }
        void DelayUs(uint32_t) override {}

        std::vector<uint8_t> outputPins;
        std::vector<std::pair<uint8_t, bool>> levels;
    };

    TEST(Tm1637DeviceDriverTest, InitializesConfiguredPinsThroughGpioInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::SevenSegmentsDisplays::Tm1637DeviceModel model{ assertion, log, stringUtilities };
        TestGpio gpio;
        M60::SevenSegmentsDisplays::Tm1637DeviceDriver implementation{
            4, 5, gpio, assertion, stringUtilities };
        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& display = implementation;
        M60::IDeviceDriver& deviceDriver = implementation;

        display.SetTm1637DeviceModel(model);
        EXPECT_EQ(&display.GetTm1637DeviceModel(), &model);
        deviceDriver.Initialize();

        EXPECT_TRUE(deviceDriver.IsInitialized());
        EXPECT_EQ(gpio.outputPins, (std::vector<uint8_t>{ 5, 4 }));
        ASSERT_EQ(gpio.levels.size(), 2U);
        EXPECT_EQ(gpio.levels[0], (std::pair<uint8_t, bool>{ 5, true }));
        EXPECT_EQ(gpio.levels[1], (std::pair<uint8_t, bool>{ 4, true }));
    }

    class TestTimeUtilities : public M90::Time::ITimeUtilities
    {
    public:
        std::chrono::microseconds GetCurrentTimeInUs() const override { return now; }
        std::chrono::microseconds GetUsBetween(
            std::chrono::microseconds from, std::chrono::microseconds to) const override
        {
            return to - from;
        }
        std::chrono::microseconds GetUsSince(std::chrono::microseconds start) const override
        {
            return now - start;
        }
        std::chrono::microseconds FrequencyToIntervalUs(uint32_t frequency) const override
        {
            return std::chrono::microseconds{ 1'000'000 / frequency };
        }
        std::chrono::microseconds now{ 10'000 };
    };

    class TestTm1637Driver : public M60::SevenSegmentsDisplays::ITm1637DeviceDriver
    {
    public:
        explicit TestTm1637Driver(M50::SevenSegmentsDisplays::ITm1637DeviceModel& model)
            : model{ model }
        {}
        void SetTm1637DeviceModel(
            M50::SevenSegmentsDisplays::ITm1637DeviceModel& value) override { model = value; }
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& GetTm1637DeviceModel() override
        {
            return model;
        }
        void SendToDisplay() override { ++sendCalls; }
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& model;
        size_t sendCalls = 0;
    };

    TEST(Tm1637TaskDeviceDriversDelegateTest, UpdatesDisplaysInRoundRobinAtConfiguredFrequency)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::SevenSegmentsDisplays::Tm1637DeviceModel model{ assertion, log, stringUtilities };
        TestTm1637Driver central{ model };
        TestTm1637Driver player1{ model };
        TestTm1637Driver player2{ model };
        TestTimeUtilities timeUtilities;
        M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate delegate{
            central, player1, player2, assertion, log, timeUtilities };

        delegate.Initialize();
        delegate.Run();
        EXPECT_EQ(central.sendCalls, 1U);
        EXPECT_EQ(player1.sendCalls, 0U);
        delegate.Run();
        EXPECT_EQ(central.sendCalls, 1U);

        timeUtilities.now += std::chrono::microseconds{ 5'555 };
        delegate.Run();
        EXPECT_EQ(player1.sendCalls, 1U);
        timeUtilities.now += std::chrono::microseconds{ 5'555 };
        delegate.Run();
        EXPECT_EQ(player2.sendCalls, 1U);
        timeUtilities.now += std::chrono::microseconds{ 5'555 };
        delegate.Run();
        EXPECT_EQ(central.sendCalls, 2U);
    }

    TEST(Tm1637DeviceDriverTest, SendsDirtyDigitsAndEnabledOrDisabledDisplayState)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        M90::String::StringUtilities stringUtilities{ assertion };
        M50::SevenSegmentsDisplays::Tm1637DeviceModel model{ assertion, log, stringUtilities };
        model.SetNumberOfDigits(4);
        model.Initialize();
        model.SetBrightness(5);
        model.SetDigit(0, 7);
        model.SetCharacter(1, 'A');
        model.SetAuxiliarySegment(1, true);

        TestGpio gpio;
        M60::SevenSegmentsDisplays::Tm1637DeviceDriver implementation{
            4, 5, gpio, assertion, stringUtilities };
        M60::SevenSegmentsDisplays::ITm1637DeviceDriver& display = implementation;
        display.SetTm1637DeviceModel(model);
        display.SendToDisplay();

        EXPECT_FALSE(model.IsCharacterDirty(0));
        EXPECT_FALSE(model.IsCharacterDirty(1));
        EXPECT_FALSE(model.IsDirty());
        EXPECT_GT(gpio.levels.size(), 100U);

        model.Enable(false);
        display.SendToDisplay();
        EXPECT_FALSE(model.IsDirty());
    }
}
