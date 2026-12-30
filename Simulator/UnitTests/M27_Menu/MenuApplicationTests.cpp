// @file MenuApplicationTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "TestDoubles.hpp"
#include "../../../main/M20_Applications/Applications/Send.hpp"
#include "../../../main/M27_Menu/MenuApplication.hpp"
#include "../../../main/M27_Menu/Renderer/IRenderer.hpp"
#include "../../../main/M90_Utilities/String/StringUtilities.hpp"

#include <array>
#include <chrono>
#include <span>
#include <string>
#include <string_view>

namespace M27::MenuApplicationTests
{
    using namespace M27::MenuTests;
    using namespace std::chrono;
    using M27::Renderer::IRenderer;
    using M27::States::States;

    class TestRenderer final : public IRenderer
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

    class MenuApplicationFixture : public StatesFixture
    {
    public:
        bool menuActive = true;
        TestRenderer renderer;
        M20::Applications::Send send{ assertion };
        M90::String::StringUtilities stringUtilities{ assertion };
        M27::MenuApplication application{
            [this]() { return menuActive; },
            send,
            renderer,
            states,
            randomService,
            stringUtilities };
    };

    TEST(MenuApplicationTest, NameAndStatesAreExposed)
    {
        MenuApplicationFixture fixture;

        EXPECT_EQ(std::string(fixture.application.NAME.data()), std::string("MENU"));
        EXPECT_EQ(&fixture.application.GetStates(), &fixture.states);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S000_Welcome);
    }

    TEST(MenuApplicationTest, StartRendersAlways)
    {
        MenuApplicationFixture fixture;

        fixture.application.Start();
        EXPECT_EQ(fixture.renderer.renderCalls, 2);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S000_Welcome);
    }

    TEST(MenuApplicationTest, TickRendersWhenWelcomeStateTimesOut)
    {
        MenuApplicationFixture fixture;

        fixture.time.Advance(microseconds(2'000'000));
        fixture.application.Tick();

        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.renderer.renderCalls, 1);
    }

    TEST(MenuApplicationTest, TickRendersWhenRendererIsDirty)
    {
        MenuApplicationFixture fixture;
        fixture.renderer.dirty = true;

        fixture.application.Tick();

        EXPECT_EQ(fixture.renderer.renderCalls, 1);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S000_Welcome);
    }

    TEST(MenuApplicationTest, TickWithoutChangeOrDirtyDoesNotRender)
    {
        MenuApplicationFixture fixture;

        fixture.application.Tick();

        EXPECT_EQ(fixture.renderer.renderCalls, 0);
    }

    TEST(MenuApplicationTest, RunningApplicationSuppressesMenuRendering)
    {
        MenuApplicationFixture fixture;

        fixture.application.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        const int renderCallsBeforeStart = fixture.renderer.renderCalls;

        // Start sets the selected mode to Running; the menu must not render.
        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        EXPECT_EQ(fixture.renderer.renderCalls, renderCallsBeforeStart);

        // Pause sets the selected mode to Resume; the menu renders again.
        fixture.application.OnSystemButtonChanged(true);
        EXPECT_EQ(fixture.renderer.renderCalls, renderCallsBeforeStart + 1);

        // Resume sets the selected mode to Running; the menu must not render.
        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        EXPECT_EQ(fixture.renderer.renderCalls, renderCallsBeforeStart + 1);
    }

    TEST(MenuApplicationTest, CenteredJoystickDirectionIsIgnored)
    {
        MenuApplicationFixture fixture;

        fixture.application.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Centered);

        EXPECT_EQ(fixture.renderer.renderCalls, 0);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S000_Welcome);
    }

    TEST(MenuApplicationTest, JoystickAndButtonEventsDelegateAndRender)
    {
        MenuApplicationFixture fixture;

        fixture.application.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.renderer.renderCalls, 1);

        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1,
            false);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.renderer.renderCalls, 1);

        fixture.application.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1,
            true);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S020_SelectViewMode);
        EXPECT_EQ(fixture.renderer.renderCalls, 2);

        fixture.application.OnSystemButtonChanged(false);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S020_SelectViewMode);
        EXPECT_EQ(fixture.renderer.renderCalls, 2);

        fixture.application.OnSystemButtonChanged(true);
        EXPECT_EQ(
            fixture.states.GetCurrentState(),
            States::EState::S010_SelectApplicationType);
        EXPECT_EQ(fixture.renderer.renderCalls, 3);
    }
}
