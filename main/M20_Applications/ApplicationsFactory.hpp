// @file ApplicationsFactory.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Applications/Application.hpp"
#include "Applications/ApplicationIds.hpp"
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M20::Games
{
    class HighscoresRepository;
}

namespace M20
{
    class ApplicationArena;

    class ApplicationsFactory
    {
    public:
        struct Result
        {
            M20::Applications::Application *application = nullptr;
            void (*destroyFunction)(M20::Applications::Application *) = nullptr;
        };

        static Result Create(
            M20::Applications::EApplicationId applicationId,
            M20::Applications::Send& send,
            ApplicationArena& arena,
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert,
            M90::String::IStringUtilities& stringUtilities,
            M20::Games::HighscoresRepository& highscoresRepository);

        template <typename T>
        static void DestroyApplication(M20::Applications::Application *application)
        {
            static_cast<T *>(application)->~T();
        }
    };
} // namespace M20