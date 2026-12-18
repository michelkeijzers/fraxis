#include "../M20_Applications/Games/Game.hpp"
#include "../M30_Messages/Types.hpp"

#include <string>

namespace M80::RandomService
{
    class IRandomService;
}

class Pong : public Game
{
public:
    Pong(
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities,
        ApplicationsManager& applicationsManager);

    void Tick() override;

    void OnJoystickDirectionChanged(
        Types::EJoystickId id, 
        Types::EJoystickDirection direction) override;

    void OnJoystickButtonChanged(
        Types::EJoystickId id, 
        bool state) override;

    void OnSystemButtonChanged(
        bool state) override;

private:
    uint32_t _step;
    
    uint32_t _cpTime;
    
    uint32_t _player1;
    
    uint32_t _player2;
};
