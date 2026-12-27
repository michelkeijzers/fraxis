// @file SettingsStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/ApplicationCommandsResolver.hpp"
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
            M20::ApplicationCommandsResolver applicationCommandsResolver,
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

        bool _initialized;

        M20::ApplicationCommandsResolver _applicationCommandsResolver;

        std::chrono::microseconds _timeSinceNvsSync;

        M90::Time::ITimeUtilities& _timeUtilities;
    };
}
