// @file NvsApplicationsInfo.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../Applications/ApplicationIds.hpp"
#include "../Applications/ApplicationsInfo.hpp"
#include "../Applications/IApplication.hpp"
#include <array>
#include <string>

namespace M80::NvsService
{
    class INvsService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
class ILog;
}

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Nvs
{
    class NvsApplicationsInfo
    {
    public:
        static const std::string NAMESPACE;

        static const std::string FAVORITES_KEY;
        static const std::string NUMBER_OF_TIMES_STARTED_KEY;
        static const std::string LAST_START_TIMES_KEY;

        explicit NvsApplicationsInfo(M80::NvsService::INvsService &nvsService,
                                     M90::Assert::IAssert &assert,
                                     M90::Log::ILog *log = nullptr);

        ~NvsApplicationsInfo() = default;

        void Read();

        bool GetFavorite(
            uint16_t applicationIndex) const;

        void SetFavorite(
            uint16_t applicationIndex, 
            bool isFavorite);

        uint16_t GetNumberOfTimesStarted(
            uint16_t applicationIndex) const;

        void IncreaseNumberOfTimesStarted(
            uint16_t applicationIndex);

        uint32_t GetLastStartTime(
            uint16_t applicationIndex) const;

        void SetLastStartTime(
            uint16_t applicationIndex,
            uint32_t lastStartTime);

        void Sync();

    private:
        M80::NvsService::INvsService& _nvsService;

        M90::Assert::IAssert& _assert;

        M90::Log::ILog *_log;

        void LogError(const char *message);

        void ReadFavorites();

        void ReadNumberOfTimesStarted();

        void ReadLastStartTimes();

        void SyncFavorites();

        void SyncNumberOfTimesStarted();

        void SyncLastStartTimes();

        std::array<bool, M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS> _favorites;

        std::array<uint16_t, M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS>
            _numberOfTimesStarted;

        std::array<uint32_t, M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS>
            _lastStartTimes;

        bool _favoritesDirty;

        bool _numberOfTimesStartedDirty;

        bool _lastStartTimesDirty;

        bool _defaultsWritten;
    };
} // namespace M20::Nvs
