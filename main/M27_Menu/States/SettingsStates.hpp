#pragma once

#include <chrono>
#include <cstdint>

class ApplicationsManager;

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M27::States
{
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
