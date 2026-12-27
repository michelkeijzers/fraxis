// @file MenuApplication.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "States/States.hpp"
#include "../M20_Applications/Applications/Application.hpp"
#include "../M30_Messages/Types.hpp"
#include <vector>
#include <array>
#include <functional>

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Applications
{
    using IsMenuActiveQuery = std::function<bool()>;
}

namespace M27::Renderer
{
    class IRenderer;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M90::Math
{
    class IMathUtilities;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M90::Time
{
    class ITimeUtilities;
}

namespace M27
{
    class MenuApplication : public M20::Applications::Application
    {
    public:
    #ifdef __INTELLISENSE__
    #pragma diag_suppress 28
    #endif
        static const std::array<char, 5> NAME;

        MenuApplication(
            M20::Applications::IsMenuActiveQuery isMenuActiveQuery,
            M20::Applications::Send& send,
            M27::Renderer::IRenderer& renderer,
            M27::States::States& states,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities);

        MenuApplication(
            const MenuApplication&) = delete;

        MenuApplication& operator=(
            const MenuApplication&) = delete;

        MenuApplication(
            MenuApplication&&) = delete;

        MenuApplication& operator=(
            MenuApplication&&) = delete;

        ~MenuApplication() = default;

        void Start() override;

        void Pause() override;
    
        void Resume() override;
    
        void Stop() override;
    
        void Tick() override;

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId, 
            M30::Types::EJoystickDirection direction) override;
        
        void OnJoystickButtonChanged(
            M30::Types::EJoystickId joystickId, 
            bool state) override;

        void OnSystemButtonChanged(
            bool state) override;
    
        M27::States::States& GetStates();

    private:
        M20::Applications::IsMenuActiveQuery _isMenuActiveQuery;

        M27::States::States& _states;

        M27::Renderer::IRenderer& _renderer;

        void Render(
            bool alwaysRender = false);
    };
}
