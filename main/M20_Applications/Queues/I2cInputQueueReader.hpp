// @file I2cInputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"
#include "../Inputs/InputManager.hpp"

namespace M30::I2c
{
    class I2cInputQueue;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M20::Queues
{
    class I2cInputQueueReader : public M30::QueueProcessor
    {
    public:
        I2cInputQueueReader(
            M90::Assert::IAssert& assert, 
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities,
            M30::I2c::I2cInputQueue& i2CinputQueue,
            M20::ApplicationsManager& applicationsManager,
            M90::Time::ITimeUtilities& timeUtilities);

        I2cInputQueueReader(
            const I2cInputQueueReader& ) = delete;

        I2cInputQueueReader& operator=(
            const I2cInputQueueReader& ) = delete;

        I2cInputQueueReader(
            I2cInputQueueReader &&) = delete;

        I2cInputQueueReader& operator=(
            I2cInputQueueReader &&) = delete;

        ~I2cInputQueueReader() override = default;

        bool HandleMessage();

        bool SetInputSettings(
            M30::Types::EInputId id,
            const M20::Inputs::InputSettings& settings);

        void Update();

    private:
        M30::I2c::I2cInputQueue& GetI2cInputQueue();

        M20::ApplicationsManager& _applicationsManager;

        M20::Inputs::InputManager _inputManager;

        M90::Time::ITimeUtilities& _timeUtilities;
    };
} // namespace M20::Queues
