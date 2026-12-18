#pragma once

#include "Applications/Application.hpp"
#include "Applications/ApplicationIds.hpp"
// Do not remove cstddef, needed for size_t in ESP build.
#include <cstddef>

class ApplicationArena;

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::Assert
{
    class IAssert;
}

class ApplicationsFactory
{
public:
    struct Result
    {
        Application* application = nullptr;
        void (*destroyFunction)(Application*) = nullptr;
    };

    static Result Create(
        EApplicationId applicationId,
        ApplicationArena& arena,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        ApplicationsManager& applicationsManager);

    template<typename T>
    static void DestroyApplication(
        Application* application)
    {
        static_cast<T*>(application)->~T();
    }
};