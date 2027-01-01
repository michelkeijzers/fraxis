// @file MenuFlowTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../M20_Applications/TestSupport.hpp"
#include "TestDoubles.hpp"
#include "../../../main/M00_System/DeviceSettings.hpp"
#include "../../../main/M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../../main/M20_Applications/ApplicationsManager.hpp"
#include "../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Nvs/NvsApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Nvs/NvsSettings.hpp"
#include "../../../main/M27_Menu/MenuApplication.hpp"
#include "../../../main/M27_Menu/Renderer/Renderer.hpp"
#include "../../../main/M27_Menu/Renderer/StatesRenderer.hpp"
#include "../../../main/M27_Menu/States/States.hpp"
#include "../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace M27::MenuFlowTests
{
    using M20::UnitTests::MockNvsService;
    using M20::UnitTests::SendFixture;
    using M27::MenuTests::TestTimeUtilities;
    using M30::Types;
    using EApplicationMode =
        M27::States::ApplicationModesStates::EApplicationMode;

    std::string Padded(const std::string& text)
    {
        std::string result = text;
        result.append(20U - text.size(), ' ');
        return result;
    }

    class MenuFlowFixture
    {
    public:
        MenuFlowFixture()
        :
            nvsSettings(
                nvsService,
                sendFixture.assertion,
                sendFixture.log,
                sendFixture.i2cOutputWriter,
                sendFixture.ledStripsWriter,
                sendFixture.sevenSegmentsWriter),
            applicationsInfo(nvsService, sendFixture.assertion),
            managerPtr(nullptr),
            resolver([this]() -> M20::IApplicationCommands&
            {
                return *managerPtr;
            }),
            states(
                resolver,
                nvsSettings,
                sendFixture.randomService,
                sendFixture.assertion,
                mathUtilities,
                timeUtilities),
            statesRenderer(states, sendFixture.assertion, containerUtilities),
            renderer(statesRenderer, sendFixture.assertion, sendFixture.strings, states),
            menu(
                [this]() { return managerPtr->IsMenuApplicationActive(); },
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
            M20::Applications::ApplicationsInfo::SetAssert(sendFixture.assertion);
            M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(
                applicationsInfo);
            managerPtr = &manager;
            manager.SetQueueWriters(sendFixture.queueWriters);
            manager.SetNvsApplicationsInfo(applicationsInfo);
            manager.SetHighscoresRepository(sendFixture.highscoresRepository);
            manager.Initialize();
            ApplyLcdMessages();
        }

        std::array<std::string, 4> CurrentScreen()
        {
            ApplyLcdMessages();
            return screen;
        }

        std::vector<EApplicationMode> SelectableModes()
        {
            return states.GetApplicationModesStates()
                .GetSelectableApplicationModes();
        }

        SendFixture sendFixture;
        MockNvsService nvsService;
        M20::Nvs::NvsSettings nvsSettings;
        M20::Nvs::NvsApplicationsInfo applicationsInfo;
        TestTimeUtilities timeUtilities;
        M90::Math::MathUtilities mathUtilities;
        M20::ApplicationsManager* managerPtr;
        M20::ApplicationCommandsResolver resolver;
        M27::States::States states;
        M90::Container::ContainerUtilities containerUtilities;
        M27::Renderer::StatesRenderer statesRenderer;
        M27::Renderer::Renderer renderer;
        M27::MenuApplication menu;
        M20::ApplicationsManager manager;
        std::array<std::string, 4> screen{};
        std::size_t processedMessages = 0;

    private:
        void ApplyLcdMessages()
        {
            const auto& sent = sendFixture.i2cOutputMessages.sent;
            for (; processedMessages < sent.size(); ++processedMessages)
            {
                const auto& message = sent[processedMessages];
                if (message.type ==
                    M30::I2c::I2cOutputQueue::Message::EType::Lcd2004Line)
                {
                    screen[message.lcd2004Line.number] =
                        std::string(message.lcd2004Line.content.data());
                }
            }
        }
    };

    TEST(MenuFlowTest, SelectStartPauseResumeUpdatesLcdLines)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Select  Game"));
        EXPECT_EQ(screen[1], Padded("> Pong"));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Highscores"));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        ASSERT_NE(fixture.manager.GetActiveApplication(), nullptr);

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Pong"));
        EXPECT_EQ(screen[1], Padded(""));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));

        fixture.manager.OnSystemButtonChanged(true);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Resume,
                EApplicationMode::Quit }));

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("> Resume"));
        EXPECT_EQ(screen[2], Padded("_ Quit"));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_FALSE(fixture.manager.IsPaused());

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Pong"));
        EXPECT_EQ(screen[1], Padded(""));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(MenuFlowTest, QuitStopsApplicationAndRestoresIdleModeMenu)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        ASSERT_NE(fixture.manager.GetActiveApplication(), nullptr);

        fixture.manager.OnSystemButtonChanged(true);
        ASSERT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Resume,
                EApplicationMode::Quit }));

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("- Resume"));
        EXPECT_EQ(screen[2], Padded("> Quit"));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_FALSE(fixture.manager.IsPaused());

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Highscores"));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(MenuFlowTest, AutoRunSelectStartPauseResumeQuitUpdatesLcdLines)
    {
        MenuFlowFixture fixture;
        const std::string autoRunHeader = "      AutoRun       ";

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Select  Utility"));
        EXPECT_EQ(screen[1], Padded("> AutoRun"));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], autoRunHeader);
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Make Favorite"));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        ASSERT_NE(fixture.manager.GetActiveApplication(), nullptr);

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("AutoRun"));
        EXPECT_EQ(screen[1], Padded(""));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));

        fixture.manager.OnSystemButtonChanged(true);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Resume,
                EApplicationMode::Quit }));

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], autoRunHeader);
        EXPECT_EQ(screen[1], Padded("> Resume"));
        EXPECT_EQ(screen[2], Padded("_ Quit"));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_FALSE(fixture.manager.IsPaused());

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("AutoRun"));
        EXPECT_EQ(screen[1], Padded(""));
        EXPECT_EQ(screen[2], Padded(""));
        EXPECT_EQ(screen[3], Padded(""));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));

        fixture.manager.OnSystemButtonChanged(true);
        ASSERT_TRUE(fixture.manager.IsPaused());

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], autoRunHeader);
        EXPECT_EQ(screen[1], Padded("- Resume"));
        EXPECT_EQ(screen[2], Padded("> Quit"));
        EXPECT_EQ(screen[3], Padded(""));

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_FALSE(fixture.manager.IsPaused());

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], autoRunHeader);
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Make Favorite"));
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));
    }

    TEST(MenuFlowTest, PausedReturnToModeMenuSelectsAndShowsResume)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        ASSERT_NE(fixture.manager.GetActiveApplication(), nullptr);

        fixture.manager.OnSystemButtonChanged(true);
        ASSERT_TRUE(fixture.manager.IsPaused());

        ASSERT_NE(fixture.manager.GetActiveApplication(), nullptr);

        // System button stays on the paused mode menu and keeps Resume shown.
        fixture.manager.OnSystemButtonChanged(true);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_NE(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Resume);

        const auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("> Resume"));
        EXPECT_EQ(screen[2], Padded("_ Quit"));
        EXPECT_EQ(screen[3], Padded(""));
    }

    TEST(MenuFlowTest, PausedMenuStaysBoundToPausedApplication)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        auto* const pausedApplication = fixture.manager.GetActiveApplication();
        ASSERT_NE(pausedApplication, nullptr);

        fixture.manager.OnSystemButtonChanged(true);
        ASSERT_TRUE(fixture.manager.IsPaused());

        auto& selection = fixture.states.GetApplicationSelectionStates();
        EXPECT_EQ(
            selection.GetSelectedApplicationType(),
            M20::Applications::Application::EType::Game);
        EXPECT_EQ(selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);

        // System button and left cannot leave the paused mode menu.
        fixture.manager.OnSystemButtonChanged(true);
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.manager.GetActiveApplication(), pausedApplication);
        EXPECT_EQ(
            selection.GetSelectedApplicationType(),
            M20::Applications::Application::EType::Game);
        EXPECT_EQ(selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Left);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Resume);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.manager.GetActiveApplication(), pausedApplication);

        // Up selects Quit, but type and application stay bound to Pong.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Quit);
        EXPECT_EQ(
            selection.GetSelectedApplicationType(),
            M20::Applications::Application::EType::Game);
        EXPECT_EQ(selection.GetSelectableApplicationIndices(),
            (std::vector<uint16_t>{ 1 }));
        EXPECT_EQ(selection.GetSelectedApplicationIndex(), 0);
        EXPECT_TRUE(fixture.manager.IsPaused());
        EXPECT_EQ(fixture.manager.GetActiveApplication(), pausedApplication);

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Left);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Quit);

        const auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("- Resume"));
        EXPECT_EQ(screen[2], Padded("> Quit"));
        EXPECT_EQ(screen[3], Padded(""));
    }

    TEST(MenuFlowTest, FailedStartKeepsModeMenuVisible)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Highscores"));
        ASSERT_EQ(fixture.manager.GetActiveApplication(), nullptr);

        // Force Start to fail by selecting an index outside the filtered list.
        fixture.states.GetApplicationSelectionStates()
            .SetSelectedApplicationIndex(1);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        EXPECT_EQ(fixture.manager.GetActiveApplication(), nullptr);
        EXPECT_FALSE(fixture.manager.IsPaused());
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S040_ApplicationMode);
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates().GetSelectedApplicationMode(),
            EApplicationMode::Start);
        EXPECT_EQ(
            fixture.SelectableModes(),
            (std::vector<EApplicationMode>{
                EApplicationMode::Start,
                EApplicationMode::Settings,
                EApplicationMode::Highscores,
                EApplicationMode::MakeFavorite,
                EApplicationMode::ResetSettings,
                EApplicationMode::ResetHighscores,
                EApplicationMode::ResetNumberOfTimesStarted,
                EApplicationMode::ResetLastStartTime }));

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Menu        ");
        EXPECT_EQ(screen[1], Padded("> Start"));
        EXPECT_EQ(screen[2], Padded("  Settings"));
        EXPECT_EQ(screen[3], Padded("v Highscores"));
    }

    TEST(MenuFlowTest, ResetHighscoresAsksConfirmationAndKeepsPresets)
    {
        MenuFlowFixture fixture;
        auto& repository = fixture.sendFixture.highscoresRepository;
        repository.Submit(
            M20::Applications::EApplicationId::Pong, "ALICE", 100);
        ASSERT_EQ(
            repository.Get(M20::Applications::EApplicationId::Pong).GetCount(),
            1U);
        const uint8_t presetCount = static_cast<uint8_t>(
            repository.GetPresets(
                M20::Applications::EApplicationId::Pong).GetCount());

        // Go to the Pong mode menu.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        // Select Reset Highscores.
        for (int step = 0; step < 3; step++)
        {
            fixture.manager.OnJoystickDirectionChanged(
                Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        }

        // The first press asks for confirmation and does not reset.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], "        Pong        ");
        EXPECT_EQ(screen[1], Padded("  Reset highscores"));
        EXPECT_EQ(screen[2], Padded("Press again: confirm"));
        EXPECT_EQ(screen[3], Padded("Up/Down: cancel"));
        EXPECT_EQ(
            repository.Get(M20::Applications::EApplicationId::Pong).GetCount(),
            1U);

        // The second press clears the highscores and keeps the presets.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_EQ(
            repository.Get(M20::Applications::EApplicationId::Pong).GetCount(),
            0U);
        EXPECT_EQ(static_cast<uint8_t>(repository.GetPresets(
            M20::Applications::EApplicationId::Pong).GetCount()), presetCount);
    }

    TEST(MenuFlowTest,
         ResetSettingsRestoresDefaultsAndKeepsPresetsAndHighscores)
    {
        MenuFlowFixture fixture;
        const auto applicationId = M20::Applications::EApplicationId::Pong;
        auto& repository = fixture.sendFixture.highscoresRepository;
        repository.Submit(applicationId, "ALICE", 100);
        auto& presets = repository.EditPresets(applicationId);
        ASSERT_TRUE(presets.SetLastSelectedIndex(2));
        presets.GetPreset(0).GetSettings().GetValue("Target Score")->SetInt(15);
        presets.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        presets.GetPreset(2).GetHighscores().Insert("BOB", 200);
        const uint8_t presetCount = presets.GetCount();

        // Go to the Pong mode menu.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        // Select Reset Settings.
        for (int step = 0; step < 4; step++)
        {
            fixture.manager.OnJoystickDirectionChanged(
                Types::EJoystickId::Player1,
                Types::EJoystickDirection::Down);
        }
        EXPECT_EQ(
            fixture.states.GetApplicationModesStates()
                .GetSelectedApplicationMode(),
            EApplicationMode::ResetSettings);

        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        EXPECT_EQ(presets.GetPreset(0).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(repository.Get(applicationId).GetCount(), 1U);
        EXPECT_EQ(presets.GetCount(), presetCount);
        EXPECT_EQ(presets.GetLastSelectedIndex(), 2U);
    }

    TEST(MenuFlowTest, SystemSettingsEditsApplyAndSaveToNvs)
    {
        MenuFlowFixture fixture;

        // S000 -> S010, select the Settings row, open S070.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("System settings"));
        EXPECT_EQ(screen[1], Padded("> 7Seg Bright: 7"));
        EXPECT_EQ(screen[2], Padded("  Led Bright: 100%"));
        EXPECT_EQ(screen[3], Padded("v Buzzer Volume: 50%"));

        // Select Led Bright, edit, decrease by one step.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Right);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);

        screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Led Bright"));
        EXPECT_EQ(screen[1], Padded("  95%"));
        EXPECT_EQ(screen[2], Padded("  (0..100%)"));
        EXPECT_EQ(fixture.nvsSettings.GetLedStripsBrightness(), 95);
        ASSERT_EQ(fixture.sendFixture.ledStripsMessages.sent.size(), 1U);
        EXPECT_EQ(
            fixture.sendFixture.ledStripsMessages.sent[0].brightness.percentage,
            95);

        // Accept and leave the menu: value is written to NVS.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Left);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(
            fixture.nvsService.uint8Values[
                M20::Nvs::NvsSettings::LED_STRIPS_BRIGHTNESS_KEY],
            95);
    }

    TEST(MenuFlowTest, SystemSettingsLcdBacklightEditsApplyAndSaveToNvs)
    {
        MenuFlowFixture fixture;

        // S000 -> S010, select the Settings row, open S070.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        // Select Lcd Backlight and open the editor.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Right);
        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("Lcd Backlight"));
        EXPECT_EQ(screen[1], Padded("  On"));
        EXPECT_EQ(screen[2], Padded("  (Off/On)"));

        const size_t messageCountBefore =
            fixture.sendFixture.i2cOutputMessages.sent.size();
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        EXPECT_FALSE(fixture.nvsSettings.GetLcdBacklightEnabled());
        const auto& sent = fixture.sendFixture.i2cOutputMessages.sent;
        ASSERT_GT(sent.size(), messageCountBefore);
        bool foundBacklight = false;
        for (size_t index = messageCountBefore; index < sent.size(); ++index)
        {
            if (sent[index].type ==
                M30::I2c::I2cOutputQueue::Message::EType::Lcd2004BacklightEnabled)
            {
                foundBacklight = true;
                EXPECT_FALSE(sent[index].lcd2004BacklightEnabled.enabled);
            }
        }
        EXPECT_TRUE(foundBacklight);

        // Accept and leave the menu: value is written to NVS.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Left);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S010_SelectApplicationType);
        EXPECT_EQ(
            fixture.nvsService.uint8Values[
                M20::Nvs::NvsSettings::LCD_BACKLIGHT_KEY],
            0);
    }

    TEST(MenuFlowTest, SystemSettingsResetDefaultsAsksConfirmationAndStores)
    {
        MenuFlowFixture fixture;
        using NvsSettings = M20::Nvs::NvsSettings;
        const uint32_t logLevels = 0x12345678U;
        fixture.sendFixture.log.SetLogLevels(logLevels);
        fixture.nvsService.uint32Values[NvsSettings::LOG_LEVELS_KEY] =
            logLevels;
        fixture.nvsSettings.Set7SegmentsBrightness(3);
        fixture.nvsSettings.SetLedStripsBrightness(40);
        fixture.nvsSettings.SetBuzzerVolume(20);
        fixture.nvsSettings.SetSoundEnabled(false);
        fixture.nvsSettings.SetLcdBacklightEnabled(false);
        fixture.nvsService.uint8Values[
            NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY] = 3;
        fixture.nvsService.uint8Values[
            NvsSettings::LED_STRIPS_BRIGHTNESS_KEY] = 40;
        fixture.nvsService.uint8Values[NvsSettings::BUZZER_VOLUME_KEY] = 20;
        fixture.nvsService.uint8Values[NvsSettings::SOUND_ENABLED_KEY] = 0;
        fixture.nvsService.uint8Values[NvsSettings::LCD_BACKLIGHT_KEY] = 0;

        // S000 -> S010, select the Settings row, open S070.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);

        // Select Reset Defaults.
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        EXPECT_EQ(
            fixture.states.GetSystemSettingsStates()
                .GetSelectedSettingIndex(),
            5);

        // The first press asks for confirmation and does not reset.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        auto screen = fixture.CurrentScreen();
        EXPECT_EQ(screen[0], Padded("System settings"));
        EXPECT_EQ(screen[1], Padded("  Reset Defaults"));
        EXPECT_EQ(screen[2], Padded("Press again: confirm"));
        EXPECT_EQ(screen[3], Padded("Up/Down: cancel"));
        EXPECT_FALSE(fixture.nvsSettings.GetLcdBacklightEnabled());
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::LCD_BACKLIGHT_KEY], 0);

        // The second press restores defaults, applies them and stores them.
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        EXPECT_EQ(fixture.nvsSettings.Get7SegmentsBrightness(), 7);
        EXPECT_EQ(fixture.nvsSettings.GetLedStripsBrightness(), 100);
        EXPECT_EQ(fixture.nvsSettings.GetBuzzerVolume(), 50);
        EXPECT_TRUE(fixture.nvsSettings.GetSoundEnabled());
        EXPECT_TRUE(fixture.nvsSettings.GetLcdBacklightEnabled());
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::SEVEN_SEGMENT_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_7_SEGMENTS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::LED_STRIPS_BRIGHTNESS_KEY],
            M00::DeviceSettings::NVS_LED_STRIPS_BRIGHTNESS_DEFAULT);
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::BUZZER_VOLUME_KEY],
            M00::DeviceSettings::NVS_BUZZER_VOLUME_DEFAULT);
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::SOUND_ENABLED_KEY],
            M00::DeviceSettings::NVS_SOUND_ENABLED_DEFAULT);
        EXPECT_EQ(fixture.nvsService.uint8Values[
            NvsSettings::LCD_BACKLIGHT_KEY],
            M00::DeviceSettings::NVS_LCD_BACKLIGHT_DEFAULT);
        EXPECT_EQ(fixture.nvsService.uint32Values[
            NvsSettings::LOG_LEVELS_KEY], logLevels);
        EXPECT_EQ(fixture.sendFixture.log.GetLogLevels(), logLevels);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
    }

    TEST(MenuFlowTest, SystemSettingsBuzzerEditRestoresOnCancel)
    {
        MenuFlowFixture fixture;

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Up);
        fixture.manager.OnJoystickButtonChanged(
            Types::EJoystickId::Player1, true);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Right);

        fixture.manager.OnJoystickDirectionChanged(
            Types::EJoystickId::Player1, Types::EJoystickDirection::Down);
        EXPECT_EQ(fixture.nvsSettings.GetBuzzerVolume(), 45);

        fixture.manager.OnSystemButtonChanged(true);

        EXPECT_EQ(fixture.nvsSettings.GetBuzzerVolume(), 50);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_SystemSettings);
    }
}
