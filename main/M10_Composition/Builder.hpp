// @file Builder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Context.hpp"
#include "../M00_System/WatchDog.hpp"
#include <memory>

namespace M00
{
class DiagnosticsManager;
}
namespace M30::I2c
{
    class I2cInputQueue;
}
namespace M30::I2c
{
    class I2cOutputQueue;
}

namespace M40::I2c
{
    class I2cOutputQueueReader;
    class I2cInputQueueWriter;
    class IoPinsDomainModel;
    class Lcd2004DomainModel;
    class DateTimeDomainModel;
} // namespace M40::I2c

namespace M50::I2c
{
    class IMcp23017DeviceModel;
    class ILcd2004DeviceModel;
} // namespace M50::I2c

namespace M60::I2c
{
    class I2cTaskDeviceDriversDelegate;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M80::UartService
{
    class IUartService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Log
{
    class Ilog;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M10
{
    class Builder
    {
    public:
        explicit Builder();

        Builder(const Builder& ) = delete;

        Builder& operator=(const Builder& ) = delete;

        Builder(Builder &&) = delete;

        Builder& operator=(Builder &&) = delete;

        virtual ~Builder() = default;

        Context& GetContext();

        void Build();

      protected:
        virtual void BuildUtilitiesContext();

        virtual void BuildServicesContext() = 0;

        virtual M00::WatchDog::RecoveryAction GetWatchDogRecoveryAction();

        virtual M00::WatchDog::RestartAction GetWatchDogRestartAction() const;

        void RecoverTimedOutTask(M30::Types::ETaskId taskId);

      private:
        std::unique_ptr<Context> _context;
    };
} // namespace M10