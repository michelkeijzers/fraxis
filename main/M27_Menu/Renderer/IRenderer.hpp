// @file IRenderer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <array>
#include <span>
#include <string>
#include <string_view>

namespace M27::Renderer
{
    class IRenderer
    {
    public:
        static constexpr uint8_t NUMBER_OF_LINES = 4;

        virtual ~IRenderer() = default;

        virtual std::array<std::string, NUMBER_OF_LINES> Render() = 0;

        [[nodiscard]] virtual bool IsDirty() const = 0;

        [[nodiscard]] virtual std::array<std::string, NUMBER_OF_LINES> GetCurrentResult() const = 0;

        virtual void RenderItems(
            std::span<const std::string_view> stringsToShow,
            uint16_t selectedIndex) = 0;
    };
}
