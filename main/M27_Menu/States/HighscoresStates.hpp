#pragma once

#include <cstdint>

class ApplicationsManager;

namespace M27::States
{
    class States;

    class HighscoresStates
    {
    public:
        HighscoresStates(
            States& states,
            ApplicationsManager& applicationsManager);

        HighscoresStates(const HighscoresStates&) = delete;
        HighscoresStates& operator=(const HighscoresStates&) = delete;
        HighscoresStates(HighscoresStates&&) = delete;
        HighscoresStates& operator=(HighscoresStates&&) = delete;

        ~HighscoresStates() = default;

    private:
        States& _states;
        ApplicationsManager& _applicationsManager;
    };
}
