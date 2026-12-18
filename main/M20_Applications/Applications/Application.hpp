// @file Application.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../IEventListener.hpp"
#include "ApplicationIds.hpp"
#include "IApplication.hpp"
#include "Send.hpp"
#include <string>

namespace M20
{
    class ApplicationsManager;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M20::Applications
{
    class Application : public IApplication, public M20::IEventListener
    {
    public:
        Application(EApplicationId applicationId,
                    M80::RandomService::IRandomService& randomService,
                    M90::String::IStringUtilities& stringUtilities,
                    M20::ApplicationsManager& applicationsManager);

        Application(const Application& ) = delete;

        Application& operator=(const Application& ) = delete;

        Application(Application &&) = delete;

        Application& operator=(Application &&) = delete;

        ~Application() override = default;

        M80::RandomService::IRandomService& GetRandom();

        M20::ApplicationsManager& GetApplicationsManager();

        [[nodiscard]] bool IsFavorite() const;

        void SetFavorite(bool isFavorite);

        [[nodiscard]] uint32_t GetNumberOfStarts() const;

        void SetNumberOfStarts(uint32_t numberOfStarts);

        [[nodiscard]] uint32_t GetLastStartTime() const;

        void SetLastStartTime(uint32_t lastStartTime);

        [[nodiscard]] EState GetState() const;

        void Start() override;

        void Pause() override;

        void Resume() override;

        void Stop() override;

        Send& GetSend();

    private:
        EApplicationId _applicationId;

        M80::RandomService::IRandomService& _randomService;

        M90::String::IStringUtilities& _stringUtilities;

        M20::ApplicationsManager& _applicationsManager;

        EState _state;

        // To be defined after _applicationsManager because of -w ordering

        bool _isFavorite;

        uint32_t _numberOfStarts;

        uint32_t _lastStartTime;

        void DisplayName();
    };
} // namespace M20::Applications
