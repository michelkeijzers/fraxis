#include "ApplicationsFactory.hpp"
#include "ApplicationArena.hpp"
#include "../M21_Games/Pong.hpp"
#include "../M24_Utilities/AutoRun.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"

ApplicationsFactory::Result ApplicationsFactory::Create(
    EApplicationId id,
    ApplicationArena& arena,
    M80::RandomService::IRandomService& randomService,
    M90::Assert::IAssert& assert,
    M90::String::IStringUtilities& stringUtilities,
    ApplicationsManager& applicationsManager)
{
    switch(id)
    {
        case EApplicationId::Menu:
            // Menu always stays loaded.
            break;

        case EApplicationId::Pong:
            return
            {
                new (arena.GetMemory().data())
                    Pong(
                        randomService,
                        stringUtilities,
                        applicationsManager),

                &DestroyApplication<Pong>
            };

        case EApplicationId::AutoRun:
            return
            {
                new (arena.GetMemory().data())
                    AutoRun(
                        randomService,
                        stringUtilities,
                        applicationsManager),

                &DestroyApplication<AutoRun>
            };

        default:
            assert.Fail(M30::Types::ETaskId::ApplicationsTask, "Illegal EApplicationId");
    }

    return { nullptr, nullptr };
}
