// @file I2cInputQueueReader.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M30_Messages/QueueProcessor.hpp"

namespace M30::I2c
{
    class I2cInputQueue;
}

namespace M20
{
    class ApplicationsManager;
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
            M20::ApplicationsManager& applicationsManager);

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

    private:
        M30::I2c::I2cInputQueue& GetI2cInputQueue();

        M20::ApplicationsManager& _applicationsManager;
    };
} // namespace M20::Queues
