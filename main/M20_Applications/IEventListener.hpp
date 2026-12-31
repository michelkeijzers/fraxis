// @file IEventListener.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M30_Messages/Types.hpp"
#include "Inputs/InputTypes.hpp"
#include "IoStates/IoStates.hpp"
#include "IoStates/JoystickState.hpp"

namespace M20
{
    class IEventListener
    {
    public:
        IEventListener() = default;

        IEventListener(
            const IEventListener& ) = delete;

        IEventListener& operator=(
            const IEventListener& ) = delete;

        IEventListener(
            IEventListener &&) = delete;

        IEventListener& operator=(
            IEventListener &&) = delete;

        virtual ~IEventListener() = default;

        virtual void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId,
            M30::Types::EJoystickDirection direction) = 0;

        virtual void OnJoystickButtonChanged(
            M30::Types::EJoystickId joystickId,
            bool state) = 0;

        virtual void OnSystemButtonChanged(bool state) = 0;

        virtual void OnInputEvent(
            M30::Types::EInputId inputId,
            Inputs::EInputEvent event);

        virtual void OnSdCardRead();
    };
} // namespace M20
