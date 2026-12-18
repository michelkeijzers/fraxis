#pragma once

#include "Highscores.hpp"
#include "../Applications/Application.hpp"
#include <string>

namespace M80::RandomService
{
    class IRandomService;
}

class ApplicationsManager;

class Game : public Application
{
public:
    Game(
        EApplicationId id,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        ApplicationsManager& applicationsManager);

    ~Game() = default;

    const Highscores& GetHighscores() const;
    
private:
    const Highscores _highscores;
};
