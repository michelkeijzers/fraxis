// @file InputManager.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "InputManager.hpp"
#include "InputProfiles.hpp"

namespace M20::Inputs
{
    InputManager::InputManager(M20::IEventListener& listener)
    :
        _listener(listener)
    {
        // No functionality required.
    }

    bool InputManager::SetSettings(
        M30::Types::EInputId id,
        const InputSettings& settings)
    {
        if (!IsValid(id))
        {
            return false;
        }

        const std::size_t index = ToIndex(id);
        if (!_machines[index].SetSettings(settings))
        {
            return false;
        }

        _settings[index] = settings;
        _ignoreUntilRelease[index] = _rawPressed[index];
        return true;
    }

    bool InputManager::SetInput(
        M30::Types::EInputId id,
        const InputSettings& settings)
    {
        return SetSettings(id, settings);
    }

    bool InputManager::SetInputs(std::span<const InputSettings> settings)
    {
        if (settings.size() != NUMBER_OF_INPUTS)
        {
            return false;
        }

        for (const InputSettings& inputSettings : settings)
        {
            if (!inputSettings.IsValid())
            {
                return false;
            }
        }

        bool result = true;
        for (std::size_t index = 0; index < NUMBER_OF_INPUTS; ++index)
        {
            const auto id = static_cast<M30::Types::EInputId>(index);
            result = SetSettings(id, settings[index]) && result;
        }
        return result;
    }

    bool InputManager::ResetToMenuProfile()
    {
        return SetInputs(InputProfiles::GetMenuSettings());
    }

    InputSettings InputManager::GetSettings(M30::Types::EInputId id) const
    {
        if (!IsValid(id))
        {
            return {};
        }

        return _settings[ToIndex(id)];
    }

    void InputManager::HandlePhysicalInput(
        M30::Types::EInputId id,
        bool pressed,
        TimePoint now)
    {
        if (!IsValid(id))
        {
            return;
        }

        const std::size_t index = ToIndex(id);
        _rawPressed[index] = pressed;
        UpdateInput(index, now);
    }

    void InputManager::Update(TimePoint now)
    {
        for (std::size_t index = 0; index < NUMBER_OF_INPUTS; ++index)
        {
            UpdateInput(index, now);
        }
    }

    bool InputManager::IsValid(M30::Types::EInputId id)
    {
        return ToIndex(id) < NUMBER_OF_INPUTS;
    }

    std::size_t InputManager::ToIndex(M30::Types::EInputId id)
    {
        return static_cast<std::size_t>(id);
    }

    void InputManager::UpdateInput(std::size_t index, TimePoint now)
    {
        ButtonStateMachine& machine = _machines[index];

        if (_ignoreUntilRelease[index])
        {
            machine.Update(false, now);
            if (!_rawPressed[index])
            {
                _ignoreUntilRelease[index] = false;
            }
            return;
        }

        machine.Update(_rawPressed[index], now);

        const auto events = machine.GetEvents();
        if (events.empty())
        {
            return;
        }

        const auto id = static_cast<M30::Types::EInputId>(index);
        for (EInputEvent event : events)
        {
            _listener.OnInputEvent(id, event);
        }
    }
}
