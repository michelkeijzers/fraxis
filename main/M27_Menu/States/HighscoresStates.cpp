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
