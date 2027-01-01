// @file RendererTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../TestDoubles.hpp"
#include "../../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../../main/M27_Menu/Renderer/Renderer.hpp"
#include "../../../../main/M27_Menu/Renderer/IStatesRenderer.hpp"
#include "../../../../main/M27_Menu/Renderer/StatesRenderer.hpp"
#include "../../../../main/M90_Utilities/Container/ContainerUtilities.hpp"
#include "../../../../main/M90_Utilities/String/StringUtilities.hpp"

#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace M27::RendererTests
{
    using namespace M27::MenuTests;

    class TestStatesRenderer final : public M27::Renderer::IStatesRenderer
    {
    public:
        void RenderS000() override
        {
            ++renderS000Calls;
        }

        void RenderS010() override
        {
            ++renderS010Calls;
        }

        void RenderS020() override
        {
            ++renderS020Calls;
        }

        void RenderS021() override
        {
            ++renderS021Calls;
        }

        void RenderS030() override
        {
            ++renderS030Calls;
        }

        void RenderS040() override
        {
            ++renderS040Calls;
        }

        void RenderS050() override
        {
            ++renderS050Calls;
        }

        void RenderS060() override
        {
            ++renderS060Calls;
        }

        void RenderS061() override
        {
            ++renderS061Calls;
        }

        void RenderS062() override
        {
            ++renderS062Calls;
        }

        void RenderS070() override
        {
            ++renderS070Calls;
        }

        void RenderS071() override
        {
            ++renderS071Calls;
        }

        void RenderS903() override
        {
            ++renderS903Calls;
        }

        void RenderDefault() override
        {
            ++renderDefaultCalls;
        }

        void Clear() override
        {
            renderItems = false;
            substitute = false;
        }

        [[nodiscard]] uint16_t GetRenderedSelectedIndex() const override
        {
            return renderedSelectedIndex;
        }

        [[nodiscard]] bool GetRenderItems() const override
        {
            return renderItems;
        }

        [[nodiscard]] std::vector<std::string_view> GetItemsToRender() const override
        {
            return items;
        }

        [[nodiscard]] std::string_view GetRenderedLine(
            uint8_t lineNumber) const override
        {
            return lines[lineNumber];
        }

        [[nodiscard]] bool GetSubstituteLine0WithApplicationName() const override
        {
            return substitute;
        }

        std::array<std::string, 4> lines{};
        std::vector<std::string_view> items;
        uint16_t renderedSelectedIndex = 0;
        bool renderItems = false;
        bool substitute = false;
        int renderS000Calls = 0;
        int renderS010Calls = 0;
        int renderS020Calls = 0;
        int renderS021Calls = 0;
        int renderS030Calls = 0;
        int renderS040Calls = 0;
        int renderS050Calls = 0;
        int renderS060Calls = 0;
        int renderS061Calls = 0;
        int renderS062Calls = 0;
        int renderS070Calls = 0;
        int renderS071Calls = 0;
        int renderS903Calls = 0;
        int renderDefaultCalls = 0;
    };

    std::string Padded(const std::string& text)
    {
        std::string result = text;
        result.append(20U - text.size(), ' ');
        return result;
    }

    class RendererFixture : public StatesFixture
    {
    public:
        TestStatesRenderer statesRenderer;
        M90::String::StringUtilities stringUtilities{ assertion };
        M27::Renderer::Renderer renderer{
            statesRenderer, assertion, stringUtilities, states };
    };

    TEST(RendererTest, RenderDispatchesToStateRenderer)
    {
        RendererFixture fixture;
        fixture.statesRenderer.lines[0] = "Welcome";

        auto result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS000Calls, 1);
        EXPECT_EQ(result[0], Padded("Welcome"));

        fixture.states.OnJoystickUp();
        fixture.statesRenderer.lines[0] = "Types";
        result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS010Calls, 1);
        EXPECT_EQ(result[0], Padded("Types"));

        fixture.states.OnJoystickButtonPressed();
        fixture.statesRenderer.lines[0] = "View modes";
        result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS020Calls, 1);
        EXPECT_EQ(result[0], Padded("View modes"));

        fixture.states.OnJoystickButtonPressed();
        fixture.statesRenderer.lines[0] = "Applications";
        result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS030Calls, 1);
        EXPECT_EQ(result[0], Padded("Applications"));

        fixture.states.OnJoystickButtonPressed();
        fixture.statesRenderer.lines[0] = "Ignored";
        fixture.statesRenderer.substitute = true;
        result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS040Calls, 1);
        EXPECT_EQ(result[0], "        Pong        ");
    }

    TEST(RendererTest, RenderWithRealStatesRendererRendersS030Items)
    {
        StatesFixture baseFixture;
        M90::Container::ContainerUtilities containerUtilities;
        M27::Renderer::StatesRenderer statesRenderer{
            baseFixture.states, baseFixture.assertion, containerUtilities };
        M90::String::StringUtilities stringUtilities{ baseFixture.assertion };
        M27::Renderer::Renderer renderer{
            statesRenderer, baseFixture.assertion, stringUtilities, baseFixture.states };

        baseFixture.GoToTypeSelection();
        baseFixture.GoToViewModeSelection();
        baseFixture.GoToApplicationSelection();
        baseFixture.nvsMenu.lastSelectedApplicationIndex = 0;

        const auto result = renderer.Render();
        EXPECT_EQ(result[0], Padded("Select  Game"));
        EXPECT_EQ(result[1], Padded("> Pong"));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderItemsShowsWindowAroundSelectedMiddleItem)
    {
        RendererFixture fixture;
        fixture.statesRenderer.lines[0] = "Header";
        fixture.statesRenderer.items = { "Alpha", "Beta", "Gamma", "Delta" };
        fixture.statesRenderer.renderItems = true;
        fixture.statesRenderer.renderedSelectedIndex = 1;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded("Header"));
        EXPECT_EQ(result[1], Padded("- Alpha"));
        EXPECT_EQ(result[2], Padded("> Beta"));
        EXPECT_EQ(result[3], Padded("v Gamma"));
    }

    TEST(RendererTest, RenderItemsShowsWindowAroundLastItem)
    {
        RendererFixture fixture;
        fixture.statesRenderer.items = { "Alpha", "Beta", "Gamma", "Delta" };
        fixture.statesRenderer.renderItems = true;
        fixture.statesRenderer.renderedSelectedIndex = 3;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded(""));
        EXPECT_EQ(result[1], Padded("^ Beta"));
        EXPECT_EQ(result[2], Padded("  Gamma"));
        EXPECT_EQ(result[3], Padded("> Delta"));
    }

    TEST(RendererTest, RenderWithRealStatesRendererHandlesOutOfRangeApplicationIndex)
    {
        StatesFixture baseFixture;
        M90::Container::ContainerUtilities containerUtilities;
        M27::Renderer::StatesRenderer statesRenderer{
            baseFixture.states, baseFixture.assertion, containerUtilities };
        M90::String::StringUtilities stringUtilities{ baseFixture.assertion };
        M27::Renderer::Renderer renderer{
            statesRenderer, baseFixture.assertion, stringUtilities, baseFixture.states };

        baseFixture.GoToTypeSelection();
        baseFixture.GoToViewModeSelection();
        baseFixture.GoToApplicationSelection();
        baseFixture.nvsMenu.lastSelectedApplicationIndex = 65535;

        const auto result = renderer.Render();
        EXPECT_EQ(result[0], Padded("Select  Game"));
        EXPECT_EQ(result[1], Padded(""));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderItemsWithEmptyListLeavesItemLinesBlank)
    {
        RendererFixture fixture;
        fixture.statesRenderer.lines[0] = "Header";
        fixture.statesRenderer.renderItems = true;
        fixture.statesRenderer.renderedSelectedIndex = 0;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded("Header"));
        EXPECT_EQ(result[1], Padded(""));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderItemsIgnoresSelectedIndexOutsideList)
    {
        RendererFixture fixture;
        fixture.statesRenderer.items = { "Alpha", "Beta" };
        fixture.statesRenderer.renderItems = true;
        fixture.statesRenderer.renderedSelectedIndex = 65535;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded(""));
        EXPECT_EQ(result[1], Padded(""));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderItemsShowsFirstItemAndEmptiesUnusedLines)
    {
        RendererFixture fixture;
        fixture.statesRenderer.items = { "Alpha" };
        fixture.statesRenderer.renderItems = true;
        fixture.statesRenderer.renderedSelectedIndex = 0;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded(""));
        EXPECT_EQ(result[1], Padded("> Alpha"));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderSubstitutesLine0WithCenteredApplicationName)
    {
        RendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectableApplicationIndices({ 1U });
        fixture.nvsMenu.lastSelectedApplicationIndex = 0;
        fixture.statesRenderer.lines[0] = "Ignored";
        fixture.statesRenderer.substitute = true;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], "        Pong        ");
        EXPECT_EQ(result[1], Padded(""));
        EXPECT_EQ(result[2], Padded(""));
        EXPECT_EQ(result[3], Padded(""));
    }

    TEST(RendererTest, RenderSubstitutesLine0WithNameFromSelectableApplicationList)
    {
        RendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectableApplicationIndices({ 2U, 1U });
        fixture.nvsMenu.lastSelectedApplicationIndex = 1;
        fixture.statesRenderer.lines[0] = "Ignored";
        fixture.statesRenderer.substitute = true;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], "        Pong        ");
    }

    TEST(RendererTest, RenderSubstitutesLine0WithMenuNameWhenSelectedIndexIsOutOfRange)
    {
        RendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectableApplicationIndices({ 1U });
        fixture.nvsMenu.lastSelectedApplicationIndex =
            M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS + 5;
        fixture.statesRenderer.lines[0] = "Ignored";
        fixture.statesRenderer.substitute = true;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], "        Menu        ");
    }

    TEST(RendererTest, RenderSubstitutesLine0WithMenuNameWhenSelectableEntryIsOutOfRange)
    {
        RendererFixture fixture;
        fixture.states.GetApplicationSelectionStates()
            .SetSelectableApplicationIndices(
                { static_cast<uint16_t>(
                    M20::Applications::ApplicationsInfo::NUMBER_OF_APPLICATIONS) });
        fixture.nvsMenu.lastSelectedApplicationIndex = 0;
        fixture.statesRenderer.lines[0] = "Ignored";
        fixture.statesRenderer.substitute = true;

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], "        Menu        ");
    }

    TEST(RendererTest, RenderPadsAndTruncatesLinesToLcdWidth)
    {
        RendererFixture fixture;
        fixture.statesRenderer.lines[0] = "abc";
        fixture.statesRenderer.lines[1] = "12345678901234567890123";

        const auto result = fixture.renderer.Render();
        EXPECT_EQ(result[0], Padded("abc"));
        EXPECT_EQ(result[1], "12345678901234567890");
        EXPECT_EQ(result[0].size(), 20U);
        EXPECT_EQ(result[1].size(), 20U);
    }

    TEST(RendererTest, RenderResetsLine0SubstitutionAfterApplicationModes)
    {
        StatesFixture baseFixture;
        M90::Container::ContainerUtilities containerUtilities;
        M27::Renderer::StatesRenderer statesRenderer{
            baseFixture.states, baseFixture.assertion, containerUtilities };
        M90::String::StringUtilities stringUtilities{ baseFixture.assertion };
        M27::Renderer::Renderer renderer{
            statesRenderer, baseFixture.assertion, stringUtilities, baseFixture.states };

        baseFixture.GoToApplicationModes();
        auto result = renderer.Render();
        EXPECT_EQ(result[0], "        Pong        ");

        baseFixture.states.OnSystemButtonPressed();
        result = renderer.Render();
        EXPECT_EQ(result[0], Padded("Select Type"));
        EXPECT_EQ(result[1], Padded("> Game"));
        EXPECT_EQ(result[2], Padded("  Demo"));
        EXPECT_EQ(result[3], Padded("v Tool"));
    }

    TEST(RendererTest, RenderDispatchesGeneralSettingsStates)
    {
        RendererFixture fixture;
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickUp();
        fixture.states.OnJoystickButtonPressed();
        ASSERT_EQ(
            fixture.states.GetCurrentState(),
            M27::States::States::EState::S070_GeneralSettings);

        fixture.statesRenderer.lines[0] = "General settings";
        auto result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS070Calls, 1);
        EXPECT_EQ(result[0], Padded("General settings"));

        fixture.states.OnJoystickButtonPressed();
        fixture.statesRenderer.lines[0] = "7Seg Bright";
        result = fixture.renderer.Render();
        EXPECT_EQ(fixture.statesRenderer.renderS071Calls, 1);
        EXPECT_EQ(result[0], Padded("7Seg Bright"));
    }

    TEST(RendererTest, IsDirtyTracksChangesInRenderedOutput)
    {
        RendererFixture fixture;

        fixture.renderer.Render();
        EXPECT_TRUE(fixture.renderer.IsDirty());

        fixture.renderer.Render();
        EXPECT_FALSE(fixture.renderer.IsDirty());

        fixture.statesRenderer.lines[0] = "Changed";
        fixture.renderer.Render();
        EXPECT_TRUE(fixture.renderer.IsDirty());

        fixture.renderer.Render();
        EXPECT_FALSE(fixture.renderer.IsDirty());
    }
}
