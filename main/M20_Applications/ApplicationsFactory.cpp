// @file ApplicationsFactory.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsFactory.hpp"
#include "../M21_Games/Pong/Pong.hpp"
#include "../M22_Demos/ColorPatterns/ColorPatterns.hpp"
#include "../M24_Utilities/AutoRun/AutoRun.hpp"
#include "../M27_Menu/MenuApplication.hpp"
#include "../M90_Utilities/Assert/IAssert.hpp"
#include "ApplicationArena.hpp"

namespace M20
{
    using M20::Applications::Application;
    using M20::Applications::EApplicationId;

    ApplicationsFactory::Result ApplicationsFactory::Create(
        EApplicationId id,
        M20::Applications::Send& send,
        ApplicationArena& arena,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M20::Games::HighscoresRepository& highscoresRepository)
    {
        switch (id)
        {
        case EApplicationId::Menu:
            // Menu always stays loaded.
            break;

        case EApplicationId::Pong:
            return {new (arena.GetMemory().data()) M21::Pong::Pong(
                        send, randomService, stringUtilities,
                        highscoresRepository),

                   & DestroyApplication<M21::Pong::Pong>};

        case EApplicationId::AutoRun:
            return {new (arena.GetMemory().data()) M24::AutoRun::AutoRun(
                        send, randomService, stringUtilities,
                        highscoresRepository),

                   & DestroyApplication<M24::AutoRun::AutoRun>};

        case EApplicationId::ColorPatterns:
            return {new (arena.GetMemory().data())
                        M22::ColorPatterns::ColorPatterns(
                            send, randomService, stringUtilities,
                            highscoresRepository),

                   & DestroyApplication<
                        M22::ColorPatterns::ColorPatterns>};

        default:
            assert.Fail(M30::Types::ETaskId::ApplicationsTask, "Illegal EApplicationId");
        }

        return {nullptr, nullptr};
    }
} // namespace M20
