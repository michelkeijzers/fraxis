// @file I2cTaskDeviceDriversDelegateTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M60_DeviceDrivers/TaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/ITaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/Lcd2004/ILcd2004DeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/Mcp23017/IMcp23017DeviceDriver.hpp"
#include "../../../../main/M60_DeviceDrivers/I2c/II2cDeviceDriver.hpp"
#include "../../../../main/M50_DeviceModels/I2c/Mcp23017/Mcp23017DeviceModel.hpp"
#include "../../../../main/M40_DomainModels/I2c/I2cInputQueueWriter.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/IoPinsDomainModel.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/Joystick.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/Led.hpp"
#include "../../../../main/M40_DomainModels/I2c/IoPins/SystemButton.hpp"
#include "../../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../../main/M80_Services/I2cService/II2cService.hpp"
#include "../../../../main/M81_RtosServices/RtosQueue/IRtosQueue.hpp"
#include "../../../../main/M81_RtosServices/RtosTask/IRtosTask.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"
#include "../../../../main/M90_Utilities/Time/ITimeUtilities.hpp"
#include "../../../../main/M00_System/DeviceSettings.hpp"
#include "../../M90_Utilities/TestDoubles.hpp"
#include <chrono>
#include <list>
#include <memory>

namespace M60::I2cTests
{
    class TestDelegate : public M60::TaskDeviceDriversDelegate
    {
    public:
        TestDelegate(M90::Assert::IAssert& assertion, M90::Log::ILog& log)
            : M60::TaskDeviceDriversDelegate(assertion, log)
        {}

        void Initialize() { ++initializeCalls; }
        void Run() { ++runCalls; }

        int initializeCalls = 0;
        int runCalls = 0;
    };

    TEST(TaskDeviceDriversDelegateTest, ExposesInjectedDependenciesThroughInterface)
    {
        M90::UnitTests::TestAssert assertion;
        M90::UnitTests::TestLog log;
        TestDelegate implementation{ assertion, log };
        M60::ITaskDeviceDriversDelegate& delegate = implementation;

        EXPECT_EQ(&delegate.GetAssert(), &assertion);
        EXPECT_EQ(&delegate.GetLog(), &log);
        implementation.Initialize();
        implementation.Run();
        EXPECT_EQ(implementation.initializeCalls, 1);
        EXPECT_EQ(implementation.runCalls, 1);
    }

    namespace
    {
        class TestRtosQueue final : public M81::RtosQueue::IRtosQueue
        {
        public:
            bool Send(const void*, uint32_t) override
            {
                ++sendCalls;
                return true;
            }

            bool Receive(void*, uint32_t) override { return false; }
            bool Peek(void*, uint32_t) override { return false; }

            [[nodiscard]] uint32_t MessagesWaiting() const override { return 0; }
            [[nodiscard]] uint32_t SpacesAvailable() const override { return 0; }

            int sendCalls = 0;
        };

        class TestRtosTask final : public M81::RtosTask::IRtosTask
        {
        public:
            void Start() override {}
            bool DelayTask(uint32_t) override { return true; }
            uint32_t GetTaskTickCount() override { return 0; }
            uint32_t GetStackFreeBytes() override { return 0; }
        };

        class TestTimeUtilities final : public M90::Time::ITimeUtilities
        {
        public:
            std::chrono::microseconds GetCurrentTimeInUs() const override { return now; }

            std::chrono::microseconds GetUsBetween(
                std::chrono::microseconds from,
                std::chrono::microseconds to) const override
            {
                return to - from;
            }

            std::chrono::microseconds GetUsSince(
                std::chrono::microseconds start) const override
            {
                return now - start;
            }

            std::chrono::microseconds FrequencyToIntervalUs(uint32_t frequency) const override
            {
                return std::chrono::microseconds{ 1'000'000 / frequency };
            }

            std::chrono::microseconds now{ 0 };
        };

        class StubI2cDeviceDriver final : public M60::I2c::II2cDeviceDriver
        {
        public:
            M80::I2cService::II2cService& GetI2c() override
            {
                return *static_cast<M80::I2cService::II2cService*>(nullptr);
            }

            bool Initialize() override { return true; }
            bool Read(uint8_t, uint8_t *, size_t) override { return false; }
            bool Write(uint8_t, const uint8_t *, size_t) override
            {
                return false;
            }
            bool ReadRegister(uint8_t, uint8_t, uint8_t &) override
            {
                return false;
            }
            bool ReadRegister(uint8_t, uint8_t, uint8_t *, size_t) override
            {
                return false;
            }
            bool WriteRegister(uint8_t, uint8_t, uint8_t) override
            {
                return false;
            }
            bool WriteRegister(uint8_t, uint8_t, const uint8_t *,
                               size_t) override
            {
                return false;
            }
        };

        class TestLcd2004DeviceDriver final : public M60::I2c::ILcd2004DeviceDriver
        {
        public:
            M81::RtosTask::IRtosTask& GetRtosTask() override { return task; }

            void SetRtosTask(M81::RtosTask::IRtosTask& rtosTask) override
            {
                taskRef = &rtosTask;
            }

            void Update() override { ++updateCalls; }

            TestRtosTask task;
            M81::RtosTask::IRtosTask* taskRef = nullptr;
            int updateCalls = 0;
        };

        class TestMcp23017DeviceDriver final : public M60::I2c::IMcp23017DeviceDriver
        {
        public:
            M60::I2c::II2cDeviceDriver& GetI2cDeviceDriver() override
            {
                return i2cDeviceDriver;
            }

            [[nodiscard]] bool HasInterruptTriggered() const override
            {
                return interruptTriggered;
            }

            uint16_t ReadLastInterrupGpioStates() override
            {
                ++readInterruptCalls;
                interruptTriggered = false;
                return interruptGpioStates;
            }

            uint16_t ReadGpioStates() override
            {
                ++readGpioCalls;
                interruptTriggered = false;
                return gpioStates;
            }

            void WriteToDriver() override { ++writeToDriverCalls; }

            StubI2cDeviceDriver i2cDeviceDriver;
            bool interruptTriggered = false;
            uint16_t interruptGpioStates = 0;
            uint16_t gpioStates = 0xFFFF;
            int readInterruptCalls = 0;
            int readGpioCalls = 0;
            int writeToDriverCalls = 0;
        };

        class I2cTaskDeviceDriversDelegateTest : public ::testing::Test
        {
        protected:
            M90::UnitTests::TestAssert assertion;
            M90::UnitTests::TestLog log;
            M90::String::StringUtilities stringUtilities{ assertion };
            TestRtosQueue rtosQueue;
            M30::I2c::I2cInputQueue inputQueue{ rtosQueue };
            std::list<uint8_t> inputBits{
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_SYSTEM_BUTTON,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_DOWN,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_BUTTON,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_LEFT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_UP,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_1_JOYSTICK_RIGHT,
                M00::DeviceSettings::MCP23017_BIT_PLAYER_2_JOYSTICK_BUTTON };
            M50::I2c::Mcp23017DeviceModel model{
                0x20, inputBits, assertion, log, stringUtilities };
            M40::I2c::IoPinsDomainModel::JoystickArray joysticks{
                std::make_unique<M40::I2c::Joystick>(model, M30::Types::EJoystickId::Player1),
                std::make_unique<M40::I2c::Joystick>(model, M30::Types::EJoystickId::Player2) };
            M40::I2c::IoPinsDomainModel::LedArray leds{};
            M40::I2c::IoPinsDomainModel ioPins{
                model,
                model,
                joysticks,
                leds,
                std::make_unique<M40::I2c::SystemButton>(model),
                assertion,
                log };
            M40::I2c::I2cInputQueueWriter inputQueueWriter{
                assertion, log, stringUtilities, inputQueue, ioPins };
            TestLcd2004DeviceDriver lcd2004;
            TestMcp23017DeviceDriver mcp23017;
            TestTimeUtilities timeUtilities;
            M60::I2c::I2cTaskDeviceDriversDelegate implementation{
                inputQueueWriter,
                ioPins,
                model,
                lcd2004,
                mcp23017,
                assertion,
                log,
                timeUtilities };

            void SetUp() override
            {
                model.Initialize();
            }
        };

        TEST_F(I2cTaskDeviceDriversDelegateTest, UpdatesLcdAtFiveHzAndWritesMcpAtHundredHz)
        {
            implementation.Initialize();

            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 0);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 0);

            timeUtilities.now = std::chrono::microseconds{ 9'999 };
            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 0);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 0);

            timeUtilities.now = std::chrono::microseconds{ 10'000 };
            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 0);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 1);

            timeUtilities.now = std::chrono::microseconds{ 200'000 };
            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 1);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 2);

            timeUtilities.now = std::chrono::microseconds{ 209'999 };
            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 1);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 2);

            timeUtilities.now = std::chrono::microseconds{ 400'000 };
            implementation.Run();
            EXPECT_EQ(lcd2004.updateCalls, 2);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 3);
        }

        TEST_F(I2cTaskDeviceDriversDelegateTest, PollsGpioStatesAtTwoHundredHzWithoutInterrupt)
        {
            implementation.Initialize();

            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 0);

            timeUtilities.now = std::chrono::microseconds{ 4'999 };
            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 0);

            timeUtilities.now = std::chrono::microseconds{ 5'000 };
            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 1);

            timeUtilities.now = std::chrono::microseconds{ 9'999 };
            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 1);

            timeUtilities.now = std::chrono::microseconds{ 10'000 };
            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 2);

            mcp23017.interruptTriggered = true;
            timeUtilities.now = std::chrono::microseconds{ 10'001 };
            implementation.Run();
            EXPECT_EQ(mcp23017.readGpioCalls, 3);
            EXPECT_FALSE(mcp23017.interruptTriggered);
        }

        TEST_F(I2cTaskDeviceDriversDelegateTest, ReadsGpioStatesOnInterruptUpdatesInputsAndSendsMessages)
        {
            implementation.Initialize();
            EXPECT_EQ(rtosQueue.sendCalls, 0);

            mcp23017.interruptTriggered = true;
            mcp23017.gpioStates = 0x0000;
            timeUtilities.now = std::chrono::microseconds{ 1 };
            implementation.Run();

            EXPECT_EQ(mcp23017.readGpioCalls, 1);
            EXPECT_EQ(mcp23017.readInterruptCalls, 0);
            EXPECT_EQ(model.GetGpioStates(), 0x0000);
            EXPECT_FALSE(mcp23017.interruptTriggered);
            EXPECT_EQ(lcd2004.updateCalls, 0);
            EXPECT_EQ(mcp23017.writeToDriverCalls, 0);
            EXPECT_EQ(rtosQueue.sendCalls, 11);

            mcp23017.interruptTriggered = true;
            mcp23017.gpioStates = 0x0000;
            timeUtilities.now = std::chrono::microseconds{ 2 };
            implementation.Run();

            EXPECT_EQ(mcp23017.readGpioCalls, 2);
            EXPECT_EQ(mcp23017.readInterruptCalls, 0);
            EXPECT_EQ(rtosQueue.sendCalls, 11);
        }
    }
}
