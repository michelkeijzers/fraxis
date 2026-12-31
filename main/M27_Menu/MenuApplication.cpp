// @file MenuApplication.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MenuApplication.hpp"
#include "Renderer/Renderer.hpp"
#include "../M20_Applications/Inputs/InputProfiles.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../M90_Utilities/Log/Log.hpp"

namespace M27
{
    namespace Renderer
    {
        class IStatesRenderer;
    }

    using M20::Applications::Send;

    // Name "MENU"
    /* static */ const std::array<char, 5> MenuApplication::NAME =
        {'M', 'E', 'N', 'U', '\0'}; 

    MenuApplication::MenuApplication(
        M20::Applications::IsMenuActiveQuery isMenuActiveQuery,
        M20::Applications::Send& send,
        M27::Renderer::IRenderer& renderer,
        M27::States::States& states,
        M80::RandomService::IRandomService& randomService,
        M90::String::IStringUtilities& stringUtilities)
    :   
        Application(
            M20::Applications::EApplicationId::Menu,
            send,
            randomService, 
            stringUtilities),
        _isMenuActiveQuery(isMenuActiveQuery),
        _states(states),
        _renderer(renderer)
    {
        // No functionality required.
    }

    States::States& MenuApplication::GetStates()
    {
        return _states;
    }

    void MenuApplication::Start()
    {
        SetInputs(M20::Inputs::InputProfiles::GetMenuSettings());
        _renderer.Render();
        Render(true); // Always render
    }

    void MenuApplication::Pause()
    {
        // TO BE IMPLEMENTED
    }

    void MenuApplication::Resume()
    {
        SetInputs(M20::Inputs::InputProfiles::GetMenuSettings());
        Send& send = GetSend();
        send.PredefinedCharacter(
            0, 
            static_cast<uint8_t>(
                M60::I2c::Lcd2004DeviceDriver::EPredefinedCharacters::TriangleUp));
        send.PredefinedCharacter(
            0, 
            static_cast<uint8_t>(
                M60::I2c::Lcd2004DeviceDriver::EPredefinedCharacters::TriangleDown));
    }

    void MenuApplication::Stop()
    {
        // TO BE IMPLEMENTED
    }

    void MenuApplication::Tick()
    {
        bool changed = _states.OnTimePassed();
        if (changed || _renderer.IsDirty())
        {
            Render();
        }
    }

    void MenuApplication::OnJoystickDirectionChanged(
        M30::Types::EJoystickId,
        M30::Types::EJoystickDirection direction)
    {
        if (direction == M30::Types::EJoystickDirection::Centered)
        {
            _states.OnJoystickCentered();
        }
        else
        {
            _states.OnJoystickDirectionChanged(direction);
            Render();
        }
    }

    void MenuApplication::OnJoystickButtonChanged(
        M30::Types::EJoystickId,
        bool state)
    {
        if (state)
        {
            _states.OnJoystickButtonPressed();
            Render();
        }
    }

    void MenuApplication::OnSystemButtonChanged(
        bool state)
    {
        if (state)
        {
            _states.OnSystemButtonPressed();
            Render();
        }
    }

    void MenuApplication::Render(
        bool alwaysRender)
    {
        // Do not overwrite the running application's screen with the menu.
        if ((_states.GetCurrentState() ==
                States::States::EState::S040_ApplicationMode) &&
            (_states.GetApplicationModesStates().GetSelectedApplicationMode() ==
                States::ApplicationModesStates::EApplicationMode::Running))
        {
            return;
        }

        _renderer.Render();

        if (_renderer.IsDirty() || alwaysRender)
        {
            if (_isMenuActiveQuery())
            {
                return;
            }

            std::array<std::string, Renderer::Renderer::NUMBER_OF_LINES> result = 
                _renderer.GetCurrentResult();
            Send& send = GetSend();
            for (uint8_t index = 0; index < Renderer::Renderer::NUMBER_OF_LINES; index++)
            {
                send.Line(index, result[index]);
            }
        }
    }
}
