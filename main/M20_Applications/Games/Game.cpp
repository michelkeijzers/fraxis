#include "Game.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"

Game::Game(
    EApplicationId id,
    M80::RandomService::IRandomService& randomService,
    M90::String::IStringUtilities& stringUtilities,
    ApplicationsManager& applicationsManager) 
:   
    Application(id, randomService, stringUtilities, applicationsManager)
{
}

const Highscores& Game::GetHighscores() const
{
    return _highscores;
}
