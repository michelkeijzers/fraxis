// @file SettingsStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SettingsStates.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include <cstdint>

namespace M27::States
{
    SettingsStates::SettingsStates(
        M20::ApplicationCommandsResolver applicationCommandsResolver,
        M90::Time::ITimeUtilities& timeUtilities)
    :
        _initialized(false),
        _applicationCommandsResolver(applicationCommandsResolver),
        _timeSinceNvsSync(timeUtilities.GetCurrentTimeInUs()),
        _timeUtilities(timeUtilities)
    {
        //  No functionality required.
    }

    void SettingsStates::CheckSyncNvsSettings()
    {
        if (std::chrono::microseconds elapsedMsSinceNvsSync =
            _timeUtilities.GetUsSince(_timeSinceNvsSync);
           ((elapsedMsSinceNvsSync >= NVS_SYNC_TIME) || !_initialized))
        {
            if (!_applicationCommandsResolver)
            {
                // resolver is leeg — oorzaak 2
                return;   // of assert
            }

            _initialized = true;
            _applicationCommandsResolver().SyncNvsSettings();
            _applicationCommandsResolver().SyncNvsApplicationsInfo();
            _timeSinceNvsSync = _timeUtilities.GetCurrentTimeInUs();
        }
    }
}
