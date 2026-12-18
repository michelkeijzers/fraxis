// @file HighscoresStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "HighscoresStates.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include <cstdint>

namespace M27::States
{
    HighscoresStates::HighscoresStates(
        States& states,
        ApplicationsManager& applicationsManager)
    :
        _states(states),
        _applicationsManager(applicationsManager)
    {
        // No functionality required.
    }
}
