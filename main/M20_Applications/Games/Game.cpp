#include "Game.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M30_Messages/Types.hpp"

Game::Game(
    EApplicationId id,
    M80::Random::IRandom& random,
    M90::String::IStringUtilities& stringUtilities,
    ApplicationsManager& applicationsManager) 
:   
    Application(id, random, stringUtilities, applicationsManager)
{
}

const Highscores& Game::GetHighscores() const
{
    return _highscores;
}
