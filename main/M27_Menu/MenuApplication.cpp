// @file MenuApplication.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MenuApplication.hpp"
#include "../M20_Applications/ApplicationsManager.hpp"
#include "../M30_Messages/Types.hpp"
#include "../M60_DeviceDrivers/I2c/Lcd2004/Lcd2004DeviceDriver.hpp"
#include "../M90_Utilities/Log/Log.hpp"

namespace M27
{
    using M20::Applications::Send;

    // Name "MENU"
    /* static */ const std::array<char, 5> MenuApplication::NAME =
        {'M', 'E', 'N', 'U', '\0'}; 

    MenuApplication::MenuApplication(
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities,
        M90::Math::IMathUtilities& mathUtilities,
        M90::String::IStringUtilities& stringUtilities,
        M90::Time::ITimeUtilities& timeUtilities,
        M20::ApplicationsManager& applicationsManager)
    :   
        Application(M20::Applications::EApplicationId::Menu, randomService, stringUtilities, applicationsManager),
        _applicationsManager(applicationsManager),
        _states(randomService, assert, mathUtilities, timeUtilities, applicationsManager),
        _renderer(assert, containerUtilities, stringUtilities, applicationsManager, _states)
    {
    }

    States::States& MenuApplication::GetStates()
    {
        return _states;
    }

    void MenuApplication::Start()
    {
        _renderer.Render();
        Render(true); // Always render
    }

    void MenuApplication::Pause()
    {
        // TO BE IMPLEMENTED
    }

    void MenuApplication::Resume()
    {
        // TO BE IMPLEMENTED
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
        if (direction != M30::Types::EJoystickDirection::Centered)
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
        _renderer.Render();

        if (_renderer.IsDirty() || alwaysRender)
        {
            if (_applicationsManager.IsMenuApplicationActive())
            {
                return;
            }

            std::array<std::string, Renderer::Renderer::NUMBER_OF_LINES> result = _renderer.GetCurrentResult();
            Send& send = GetSend();
            for (uint8_t index = 0; index < Renderer::Renderer::NUMBER_OF_LINES; index++)
            {
                send.Line(index, result[index]);
            }
        }
    }
}
