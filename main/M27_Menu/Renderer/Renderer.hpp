// @file Renderer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../States/States.hpp"
#include "StatesRenderer.hpp"
#include <cstdint>
#include <array>
#include <string>
#include <string_view>
#include <vector>

namespace M20
{
    class ApplicationsManager;
}

namespace M27::Renderer
{
    using M20::ApplicationsManager;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M27::Renderer
{
    class StatesRenderer;

    class Renderer
    {
    public:
        static constexpr uint8_t NUMBER_OF_LINES = 4;

        Renderer(
            M90::Assert::IAssert& assert,
            M90::Container::IContainerUtilities& containerUtilities,
            M90::String::IStringUtilities& stringUtilities,
            const ApplicationsManager& applicationsManager,
            M27::States::States& states);

        std::array<std::string, NUMBER_OF_LINES> Render();

        [[nodiscard]] bool IsDirty() const;

        [[nodiscard]] std::string_view GetCurrentApplicationName() const;

        [[nodiscard]] std::array<std::string, NUMBER_OF_LINES> GetCurrentResult() const;

        void SetCurrentResultLine(
            uint8_t lineIndex,
            std::string_view lineText);

        void AppendToCurrentResultLine(
            uint8_t lineIndex,
            std::string_view lineText);

        void RenderItems(
            std::span<const std::string_view> stringsToShow,
            uint16_t selectedIndex);

    private:
        M90::Assert::IAssert& _assert;

        M90::String::IStringUtilities& _stringUtilities;

        static constexpr uint8_t NUMBER_OF_ITEM_LINES = NUMBER_OF_LINES - 1;

        void FillCurrentResult(
            const std::array<int16_t, NUMBER_OF_ITEM_LINES>& lineItemIndices,
            uint16_t selectedItemIndex,
            uint16_t numberOfItems,
            std::span<const std::string_view> stringsToShow);

        [[nodiscard]] char CalculateSymbol(
            uint8_t lineIndex,
            int16_t itemIndex,
            uint16_t selectedItemIndex,
            uint16_t numberOfItems) const;

        // void Cls(std::array<std::string, NUMBER_OF_LINES>& result); // NOSONAR TODO Menu (?)

        [[nodiscard]] std::string GetHighscoreName(
            uint8_t index) const;

        [[nodiscard]] uint32_t GetHighscoreValue(
            uint8_t index) const;

        StatesRenderer _statesRenderer;

        std::array<std::string, NUMBER_OF_LINES> _lines;

        // NOLINTBEGIN(cppcoreguidelines-avoid-const-or-ref-data-members)
        const ApplicationsManager& _applicationsManager;
        M27::States::States& _states;
        // NOLINTEND(cppcoreguidelines-avoid-const-or-ref-data-members)

        std::array<std::string, NUMBER_OF_LINES> _previousResult;
        std::array<std::string, NUMBER_OF_LINES> _currentResult;

        /// @brief Contains (upto) three items for the user to select from
        struct IterationLine
        {
            char symbol;
            /// @brief -1 when not existing
            int16_t index;
        };

        std::array<IterationLine, 3U> _iterationLines;
    };
}
