// @file NvsApplicationsInfo.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "NvsApplicationsInfo.hpp"
#include "../../M27_Menu/MenuApplication.hpp"
#include "../../M80_Services/NvsService/INvsService.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../ApplicationsManager.hpp"

namespace M20::Nvs
{
    using M20::Applications::ApplicationsInfo;

    const std::string NvsApplicationsInfo::NAMESPACE = "apps_info";

    const std::string NvsApplicationsInfo::FAVORITES_KEY = "favorites";
    const std::string NvsApplicationsInfo::NUMBER_OF_TIMES_STARTED_KEY = "nr_of_times_sta";
    const std::string NvsApplicationsInfo::LAST_START_TIMES_KEY = "last_start_tims";

    NvsApplicationsInfo::NvsApplicationsInfo(
        M80::NvsService::INvsService& nvsService, M90::Assert::IAssert& assert)
    :
        _nvsService(nvsService), 
        _assert(assert), 
        _favorites(),
        _numberOfTimesStarted(), 
        _lastStartTimes(), 
        _favoritesDirty(false),
        _numberOfTimesStartedDirty(false), 
        _lastStartTimesDirty(false),
        _defaultsWritten(false)
    {
        // No functioality required.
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
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.CommitAndClose(),
                ESP_OK,
                "Failed to commit ApplicationsInfo defaults.");
        }
        else
        {
            _nvsService.Close();
        }
    }

    /// @brief Reads the favorites. If there is a size mismatch, write all
    /// values.
    void NvsApplicationsInfo::ReadFavorites()
    {
        if (size_t size = sizeof(_favorites);
            (_nvsService.ReadBlob(
                FAVORITES_KEY,
                reinterpret_cast<uint8_t *>(_favorites.data()), size) == ESP_OK) &&
            (size == sizeof(_favorites))) // NOSONAR: std::byte
        {
            // No action needed.
        }
        else
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    FAVORITES_KEY,
                    reinterpret_cast<uint8_t *>(_favorites.data()),
                    sizeof(_favorites)), // NOSONAR: std::byte
                ESP_OK, 
                "Failed to write favorites.");
            _defaultsWritten = true;
        }

        _favoritesDirty = false;
    }

    /// @brief Reads the number of times the application has been started. If
    /// there is a size mismatch, write all values.
    void NvsApplicationsInfo::ReadNumberOfTimesStarted()
    {
        if (size_t size = sizeof(_numberOfTimesStarted);
            (_nvsService.ReadBlob(
                NUMBER_OF_TIMES_STARTED_KEY,
                reinterpret_cast<uint8_t *>(
                    _numberOfTimesStarted.data()), // NOSONAR: std::byte
                size) == ESP_OK) &&
            (size == sizeof(_numberOfTimesStarted)))
        {
            // No action needed.
        }
        else
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    NUMBER_OF_TIMES_STARTED_KEY,
                    reinterpret_cast<uint8_t *>(
                        _numberOfTimesStarted.data()), // NOSONAR: std::byte
                    sizeof(_numberOfTimesStarted)),
                ESP_OK, 
                "Failed to write NumberOfTimesStarted.");
            _defaultsWritten = true;
        }

        _numberOfTimesStartedDirty = false;
    }

    /// @brief Reads the last start times of the applications. If there is a
    /// size mismatch, write all values.
    void NvsApplicationsInfo::ReadLastStartTimes()
    {
        if (size_t size = sizeof(_lastStartTimes);
            (_nvsService.ReadBlob(
                LAST_START_TIMES_KEY,
                reinterpret_cast<uint8_t *>(_lastStartTimes.data()), size) == ESP_OK) &&
            (size == sizeof(_lastStartTimes))) // NOSONAR S9545: std::byte
        {
            // No action needed.
        }
        else
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    LAST_START_TIMES_KEY,
                    reinterpret_cast<uint8_t *>(
                        _lastStartTimes.data()),
                    sizeof(_lastStartTimes)), // NOSONAR S9545: std::byte
                ESP_OK, 
                "Failed to write LastStartTimes.");
            _defaultsWritten = true;
        }

        _lastStartTimesDirty = false;
    }

    bool NvsApplicationsInfo::GetFavorite(
        uint16_t applicationIndex) const
    {
        _assert.IsTrue(M30::Types::ETaskId::System,
            applicationIndex < ApplicationsInfo::NUMBER_OF_APPLICATIONS,
            "applicationIndex not in range");
        
        return _favorites[applicationIndex]; // NOSONAR S6385: overflowing indes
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

        _assert.Equals(
            M30::Types::ETaskId::System,
            _nvsService.CommitAndClose(), 
            ESP_OK,
            "Failed to commit ApplicationsInfo.");
    }

    void NvsApplicationsInfo::SyncFavorites()
    {
        if (_favoritesDirty)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    FAVORITES_KEY,
                    reinterpret_cast<uint8_t *>(_favorites.data()), // NOSONAR S6022: std::byte
                    sizeof(_favorites)),
                ESP_OK, "Failed to sync favorites.");
            _favoritesDirty = false;
        }
    }

    void NvsApplicationsInfo::SyncNumberOfTimesStarted()
    {
        if (_numberOfTimesStartedDirty)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    NUMBER_OF_TIMES_STARTED_KEY,
                    reinterpret_cast<uint8_t *>( // NOSONAR S6022: std::byte
                        _numberOfTimesStarted.data()),
                    sizeof(_numberOfTimesStarted)),
                ESP_OK,
                "Failed to sync NumberOfTimesStarted.");
            _numberOfTimesStartedDirty = false;
        }
    }

    void NvsApplicationsInfo::SyncLastStartTimes()
    {
        if (_lastStartTimesDirty)
        {
            _assert.Equals(
                M30::Types::ETaskId::System,
                _nvsService.WriteBlob(
                    LAST_START_TIMES_KEY,
                    reinterpret_cast<uint8_t *>(_lastStartTimes.data()), // NOSONAR: std::byte
                    sizeof(_lastStartTimes)),
                ESP_OK, 
                "Failed to sync LastStartTimes.");
            _lastStartTimesDirty = false;
        }
    }
} // namespace M20::Nvs
