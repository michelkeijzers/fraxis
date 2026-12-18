// @file SettingsStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <chrono>
#include <cstdint>

namespace M20
{
    class ApplicationsManager;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M27::States
{
    using M20::ApplicationsManager;

    class States;

    class SettingsStates
    {
    public:
        explicit SettingsStates(
            ApplicationsManager& applicationsManager,
            M90::Time::ITimeUtilities& timeUtilities);

        SettingsStates(
            const SettingsStates&) = delete;

        SettingsStates& operator=(
            const SettingsStates&) = delete;

        SettingsStates(
            SettingsStates&&) = delete;

        SettingsStates& operator=(
            SettingsStates&&) = delete;

        ~SettingsStates() = default;

        void CheckSyncNvsSettings();

    private:
        const std::chrono::microseconds NVS_SYNC_TIME = std::chrono::microseconds(10'000'000);

        ApplicationsManager& _applicationsManager;

        std::chrono::microseconds _timeSinceNvsSync;

        M90::Time::ITimeUtilities& _timeUtilities;
    };
}
