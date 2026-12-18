// @file ApplicationsFactory.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsFactory.hpp"
#include "../M21_Games/Pong/Pong.hpp"
#include "../M24_Utilities/AutoRun/AutoRun.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "ApplicationArena.hpp"

namespace M20
{
    using M20::Applications::Application;
    using M20::Applications::EApplicationId;

    ApplicationsFactory::Result ApplicationsFactory::Create(
        EApplicationId id, ApplicationArena& arena,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        ApplicationsManager& applicationsManager)
    {
        switch (id)
        {
        case EApplicationId::Menu:
            // Menu always stays loaded.
            break;

        case EApplicationId::Pong:
            return {new (arena.GetMemory().data()) M21::Pong::Pong(
                        randomService, stringUtilities, applicationsManager),

                   & DestroyApplication<M21::Pong::Pong>};

        case EApplicationId::AutoRun:
            return {new (arena.GetMemory().data()) M24::AutoRun::AutoRun(
                        randomService, stringUtilities, applicationsManager),

                   & DestroyApplication<M24::AutoRun::AutoRun>};

        default:
            assert.Fail(M30::Types::ETaskId::ApplicationsTask,
                        "Illegal EApplicationId");
        }

        return {nullptr, nullptr};
    }
} // namespace M20
