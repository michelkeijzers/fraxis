// @file NvsApplicationsInfo.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "NvsApplicationsInfo.hpp"
#include "../../M27_Menu/MenuApplication.hpp"
#include "../../M80_Services/NvsService/INvsService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Log/ILog.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Nvs
{
    using M20::Applications::ApplicationsInfo;

    const std::string NvsApplicationsInfo::NAMESPACE = "apps_info";

    const std::string NvsApplicationsInfo::FAVORITES_KEY = "favorites";
    const std::string NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY = "nr_of_times_sta";
    const std::string NvsApplicationsInfo::LAST_START_TIMES_KEY = "last_start_tims";

    NvsApplicationsInfo::NvsApplicationsInfo(
        M80::NvsService::INvsService& nvsService,
        M90::Assert::IAssert& assert,
        M90::Log::ILog* log)
    :
        _nvsService(nvsService), 
        _assert(assert), 
        _log(log),
        _favorites(),
        _numberOfTimesStarted(), 
        _lastStartTimes(), 
        _favoritesDirty(false),
        _numberOfTimesStartedDirty(false), 
        _lastStartTimesDirty(false),
        _defaultsWritten(false)
    {
        // No functionality required.
    }

    void NvsApplicationsInfo::LogError(
        const char* message)
    {
        if (_log != nullptr)
        {
            _log->Text(
                M30::Types::ETaskId::System,
                message,
                M30::Types::ELogLevel::Error);
        }
    }

    void NvsApplicationsInfo::Read()
    {
        _nvsService.SetNamespace(NAMESPACE);
        _defaultsWritten = false;
        ReadFavorites();
        ReadNumberOfTimesStarted();
        ReadLastStartTimes();
        if (_defaultsWritten)
        {
            if (_nvsService.CommitAndClose() != ESP_OK)
            {
                LogError("Failed to commit ApplicationsInfo defaults.");
            }
        }
        else if (_nvsService.Close() != ESP_OK)
        {
            LogError("Failed to close ApplicationsInfo.");
        }
    }

    /// @brief Reads the favorites. If there is a size mismatch, write all
    /// values.
    void NvsApplicationsInfo::ReadFavorites()
    {
        size_t size = sizeof(_favorites);
        const esp_err_t result = _nvsService.ReadBlob(
            FAVORITES_KEY,
            reinterpret_cast<uint8_t*>(_favorites.data()), size);
        if ((result == ESP_OK) && (size == sizeof(_favorites)))
        {
            _favoritesDirty = false;
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read favorites.");
        }
        _favorites.fill(false);
        _favoritesDirty =
            _nvsService.WriteBlob(
                FAVORITES_KEY,
                reinterpret_cast<uint8_t*>(_favorites.data()),
                sizeof(_favorites)) != ESP_OK;
        if (_favoritesDirty)
        {
            LogError("Failed to write favorites.");
        }
        _defaultsWritten = true;
    }

    /// @brief Reads the number of times the application has been started. If
    /// there is a size mismatch, write all values.
    void NvsApplicationsInfo::ReadNumberOfTimesStarted()
    {
        size_t size = sizeof(_numberOfTimesStarted);
        const esp_err_t result = _nvsService.ReadBlob(
            NUMBER_OF_TIMES_STARTED_KEY,
            reinterpret_cast<uint8_t*>(_numberOfTimesStarted.data()),
            size);
        if ((result == ESP_OK) && (size == sizeof(_numberOfTimesStarted)))
        {
            _numberOfTimesStartedDirty = false;
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read NumberOfTimesStarted.");
        }
        _numberOfTimesStarted.fill(0);
        _numberOfTimesStartedDirty =
            _nvsService.WriteBlob(
                NUMBER_OF_TIMES_STARTED_KEY,
                reinterpret_cast<uint8_t*>(_numberOfTimesStarted.data()),
                sizeof(_numberOfTimesStarted)) != ESP_OK;
        if (_numberOfTimesStartedDirty)
        {
            LogError("Failed to write NumberOfTimesStarted.");
        }
        _defaultsWritten = true;
    }

    /// @brief Reads the last start times of the applications. If there is a
    /// size mismatch, write all values.
    void NvsApplicationsInfo::ReadLastStartTimes()
    {
        size_t size = sizeof(_lastStartTimes);
        const esp_err_t result = _nvsService.ReadBlob(
            LAST_START_TIMES_KEY,
            reinterpret_cast<uint8_t*>(_lastStartTimes.data()), size);
        if ((result == ESP_OK) && (size == sizeof(_lastStartTimes)))
        {
            _lastStartTimesDirty = false;
            return;
        }

        if (result != ESP_ERR_NVS_NOT_FOUND)
        {
            LogError("Failed to read LastStartTimes.");
        }
        _lastStartTimes.fill(0);
        _lastStartTimesDirty =
            _nvsService.WriteBlob(
                LAST_START_TIMES_KEY,
                reinterpret_cast<uint8_t*>(_lastStartTimes.data()),
                sizeof(_lastStartTimes)) != ESP_OK;
        if (_lastStartTimesDirty)
        {
            LogError("Failed to write LastStartTimes.");
        }
        _defaultsWritten = true;
    }

    bool NvsApplicationsInfo::GetFavorite(
        uint16_t applicationIndex) const
    {
        _assert.IsTrue(M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range");
        
        return _favorites[applicationIndex]; // NOSONAR S6385: overflowing index
    }

    void NvsApplicationsInfo::SetFavorite(
        uint16_t applicationIndex,
        bool favorite)
    {
        _assert.IsTrue(M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range");
        
        if (_favorites[applicationIndex] !=
            favorite) // NOSONAR S6385 index vs length
        {
            _favorites[applicationIndex] = favorite; // NOSONAR S686 array overrun
            _favoritesDirty = true;
        }
    }

    uint16_t NvsApplicationsInfo::GetNumberOfTimesStarted(
        uint16_t applicationIndex) const
    {
        _assert.IsTrue(
            M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range"); // NOSONAR C28020 expr not true
        
        return _numberOfTimesStarted[applicationIndex]; // NOSONAR S6385 index vs length
    }

    void
    NvsApplicationsInfo::IncreaseNumberOfTimesStarted(
        uint16_t applicationIndex)
    {
        _assert.IsTrue(
            M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range"); // NOSONAR C28020 expr not true
        
        if (_numberOfTimesStarted[applicationIndex] <
            UINT16_MAX) // NOSONAR S6385 index vs length
        {
            _numberOfTimesStarted[applicationIndex]++;
            _numberOfTimesStartedDirty = true;
        }
    }

    uint32_t
    NvsApplicationsInfo::GetLastStartTime(
        uint16_t applicationIndex) const
    {
        _assert.IsTrue(
            M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range"); // NOSONAR C28020 expr not true

        return _lastStartTimes[applicationIndex]; // NOSONAR S6385 index vs
                                                  // length
    }

    void NvsApplicationsInfo::SetLastStartTime(
        uint16_t applicationIndex,
        uint32_t lastStartTime)
    {
        _assert.IsTrue(M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range");

        if (_lastStartTimes[applicationIndex] != lastStartTime) // NOSONAR S6385: index vs length
        {
            _lastStartTimes[applicationIndex] = lastStartTime; // NOSONAR S6386: array size
            _lastStartTimesDirty = true;
        }
    }

    void NvsApplicationsInfo::Sync()
    {
        _nvsService.SetNamespace(NAMESPACE);

        SyncFavorites();
        SyncNumberOfTimesStarted();
        SyncLastStartTimes();

        if (_nvsService.CommitAndClose() != ESP_OK)
        {
            LogError("Failed to commit ApplicationsInfo.");
        }
    }

    void NvsApplicationsInfo::SyncFavorites()
    {
        if (_favoritesDirty)
        {
            if (_nvsService.WriteBlob(
                    FAVORITES_KEY,
                    reinterpret_cast<uint8_t*>(_favorites.data()),
                    sizeof(_favorites)) != ESP_OK)
            {
                LogError("Failed to sync favorites.");
                return;
            }
            _favoritesDirty = false;
        }
    }

    void NvsApplicationsInfo::SyncNumberOfTimesStarted()
    {
        if (_numberOfTimesStartedDirty)
        {
            if (_nvsService.WriteBlob(
                    NUMBER_OF_TIMES_STARTED_KEY,
                    reinterpret_cast<uint8_t*>(_numberOfTimesStarted.data()),
                    sizeof(_numberOfTimesStarted)) != ESP_OK)
            {
                LogError("Failed to sync NumberOfTimesStarted.");
                return;
            }
            _numberOfTimesStartedDirty = false;
        }
    }

    void NvsApplicationsInfo::SyncLastStartTimes()
    {
        if (_lastStartTimesDirty)
        {
            if (_nvsService.WriteBlob(
                    LAST_START_TIMES_KEY,
                    reinterpret_cast<uint8_t*>(_lastStartTimes.data()),
                    sizeof(_lastStartTimes)) != ESP_OK)
            {
                LogError("Failed to sync LastStartTimes.");
                return;
            }
            _lastStartTimesDirty = false;
        }
    }
} // namespace M20::Nvs
