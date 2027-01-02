// @file ApplicationsTestSupport.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <gtest/gtest.h>
#include "TestSupport.hpp"
#include "../M27_Menu/TestDoubles.hpp"
#include "../../../main/M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Inputs/InputTypes.hpp"
#include "../../../main/M20_Applications/Nvs/NvsApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../main/M27_Menu/MenuApplication.hpp"
#include "../../../main/M27_Menu/Renderer/IRenderer.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include <array>
#include <cstdint>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace M20::UnitTests
{
    class TestRenderer final : public M27::Renderer::IRenderer
    {
    public:
        std::array<std::string, NUMBER_OF_LINES> Render() override
        {
            ++renderCalls;
            return result;
        }

        [[nodiscard]] bool IsDirty() const override
        {
            return dirty;
        }

        [[nodiscard]] std::array<std::string, NUMBER_OF_LINES>
            GetCurrentResult() const override
        {
            return result;
        }

        void RenderItems(
            std::span<const std::string_view>,
            uint16_t) override
        {
            ++renderItemsCalls;
        }

        std::array<std::string, NUMBER_OF_LINES> result{};
        bool dirty = false;
        int renderCalls = 0;
        int renderItemsCalls = 0;
    };

    class SpyMenuApplication final : public M27::MenuApplication
    {
    public:
        SpyMenuApplication(
            M20::Applications::Send& send,
            M27::Renderer::IRenderer& renderer,
            M27::States::States& states,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities)
        : MenuApplication(
            []() { return true; },
            send,
            renderer,
            states,
            randomService,
            stringUtilities)
        {
        }

        void Start() override { ++startCalls; }

        void Pause() override { ++pauseCalls; }

        void Resume() override { ++resumeCalls; }

        void Stop() override { ++stopCalls; }

        void Tick() override { ++tickCalls; }

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId,
            M30::Types::EJoystickDirection direction) override
        {
            ++joystickDirectionCalls;
            lastJoystickId = joystickId;
            lastJoystickDirection = direction;
        }

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId joystickId,
            bool state) override
        {
            ++joystickButtonCalls;
            lastJoystickId = joystickId;
            lastJoystickButtonState = state;
        }

        void OnSystemButtonChanged(bool state) override
        {
            ++systemButtonCalls;
            lastSystemButtonState = state;
        }

        void OnInputEvent(
            M30::Types::EInputId inputId,
            M20::Inputs::EInputEvent event) override
        {
            ++inputEventCalls;
            lastInputId = inputId;
            lastInputEvent = event;
            inputEvents.push_back(event);
        }

        int startCalls = 0;
        int pauseCalls = 0;
        int resumeCalls = 0;
        int stopCalls = 0;
        int tickCalls = 0;
        int joystickDirectionCalls = 0;
        int joystickButtonCalls = 0;
        int systemButtonCalls = 0;
        int inputEventCalls = 0;
        M30::Types::EJoystickId lastJoystickId =
            M30::Types::EJoystickId::Player1;
        M30::Types::EJoystickDirection lastJoystickDirection =
            M30::Types::EJoystickDirection::Centered;
        bool lastJoystickButtonState = false;
        bool lastSystemButtonState = false;
        M30::Types::EInputId lastInputId =
            M30::Types::EInputId::Player1JoystickUp;
        M20::Inputs::EInputEvent lastInputEvent =
            M20::Inputs::EInputEvent::Pressed;
        std::vector<M20::Inputs::EInputEvent> inputEvents;
    };

    class SpyApplication final : public M20::Applications::Application
    {
    public:
        SpyApplication(
            M20::Applications::Send& send,
            M80::RandomService::IRandomService& randomService,
            M90::String::IStringUtilities& stringUtilities)
        : Application(
            M20::Applications::EApplicationId::Pong,
            send,
            randomService,
            stringUtilities)
        {
        }

        void Start() override
        {
            ++startCalls;
            ApplyCustomInputs();
        }

        void Pause() override { ++pauseCalls; }

        void Resume() override
        {
            ++resumeCalls;
            ApplyCustomInputs();
        }

        void Stop() override { ++stopCalls; }

        void Tick() override { ++tickCalls; }

        void OnJoystickDirectionChanged(
            M30::Types::EJoystickId joystickId,
            M30::Types::EJoystickDirection direction) override
        {
            ++joystickDirectionCalls;
            lastJoystickId = joystickId;
            lastJoystickDirection = direction;
        }

        void OnJoystickButtonChanged(
            M30::Types::EJoystickId joystickId,
            bool state) override
        {
            ++joystickButtonCalls;
            lastJoystickId = joystickId;
            lastJoystickButtonState = state;
        }

        void OnSystemButtonChanged(bool state) override
        {
            ++systemButtonCalls;
            lastSystemButtonState = state;
        }

        void OnInputEvent(
            M30::Types::EInputId inputId,
            M20::Inputs::EInputEvent event) override
        {
            ++inputEventCalls;
            lastInputId = inputId;
            lastInputEvent = event;
            inputEvents.push_back(event);
        }

        int startCalls = 0;
        int pauseCalls = 0;
        int resumeCalls = 0;
        int stopCalls = 0;
        int tickCalls = 0;
        int joystickDirectionCalls = 0;
        int joystickButtonCalls = 0;
        int systemButtonCalls = 0;
        int inputEventCalls = 0;
        M30::Types::EJoystickId lastJoystickId =
            M30::Types::EJoystickId::Player1;
        M30::Types::EJoystickDirection lastJoystickDirection =
            M30::Types::EJoystickDirection::Centered;
        bool lastJoystickButtonState = false;
        bool lastSystemButtonState = false;
        M30::Types::EInputId lastInputId =
            M30::Types::EInputId::Player1JoystickUp;
        M20::Inputs::EInputEvent lastInputEvent =
            M20::Inputs::EInputEvent::Pressed;
        std::vector<M20::Inputs::EInputEvent> inputEvents;

        void SetOutputFactors(
            uint8_t volumeFactorPercentage,
            uint8_t brightnessFactorPercentage,
            bool soundEnabled)
        {
            SetVolumeFactorPercentage(volumeFactorPercentage);
            SetBrightnessFactorPercentage(brightnessFactorPercentage);
            SetSoundEnabled(soundEnabled);
        }

        bool applyCustomInputs = false;
        M30::Types::EInputId customInputId =
            M30::Types::EInputId::Player2JoystickUp;
        bool setCustomInputResult = false;

    private:
        void ApplyCustomInputs()
        {
            if (!applyCustomInputs)
            {
                return;
            }

            M20::Inputs::InputSettings settings;
            settings.kind = M20::Inputs::EInputKind::RepeatLongPress;
            settings.debounceMs = 5;
            settings.longPressStartMs = 1000;
            settings.repeatIntervalMs = 200;
            setCustomInputResult = SetInput(customInputId, settings);
        }
    };

    struct ApplicationsTestFixture
    {
        ApplicationsTestFixture()
        :
            nvsSettings(
                nvsService,
                sendFixture.assertion,
                sendFixture.log,
                sendFixture.i2cOutputWriter,
                sendFixture.ledStripsWriter,
                sendFixture.sevenSegmentsWriter),
            resolver(
                [this]() -> M20::IApplicationCommands&
                {
                    return menuCommands;
                }),
            states(
                resolver,
                nvsSettings,
                sendFixture.randomService,
                sendFixture.assertion,
                mathUtilities,
                time),
            applicationsInfo(nvsService, sendFixture.assertion),
            menu(
                sendFixture.send,
                renderer,
                states,
                sendFixture.randomService,
                sendFixture.strings),
            manager(
                sendFixture.send,
                nvsSettings,
                menu,
                sendFixture.randomService,
                sendFixture.assertion,
                sendFixture.strings)
        {
            M20::Applications::ApplicationsInfo::SetAssert(
                sendFixture.assertion);
            M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(
                applicationsInfo);
            manager.SetQueueWriters(sendFixture.queueWriters);
            manager.SetNvsApplicationsInfo(applicationsInfo);
            manager.SetHighscoresRepository(sendFixture.highscoresRepository);
        }

        SendFixture sendFixture;
        MockNvsService nvsService;
        M20::Nvs::NvsSettings nvsSettings;
        M27::MenuTests::TestApplicationCommands menuCommands;
        M27::MenuTests::TestTimeUtilities time;
        M90::Math::MathUtilities mathUtilities;
        TestRenderer renderer;
        M20::ApplicationCommandsResolver resolver;
        M27::States::States states;
        M20::Nvs::NvsApplicationsInfo applicationsInfo;
        SpyMenuApplication menu;
        M20::ApplicationsManager manager;
    };
}
