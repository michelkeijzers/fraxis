// @file IStatesRenderer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <string_view>
#include <vector>

namespace M27::Renderer
{
    class Renderer;

    class IStatesRenderer
    {
    protected:
        IStatesRenderer() = default;

    public:
        IStatesRenderer(
            const IStatesRenderer&) = default;

        IStatesRenderer& operator=(
            const IStatesRenderer&) = default;

        IStatesRenderer(
            IStatesRenderer&&) = default;

        IStatesRenderer& operator=(
            IStatesRenderer&&) = default;

        virtual ~IStatesRenderer() = default;

        virtual void RenderS000() = 0;

        virtual void RenderS010() = 0;
    
        virtual void RenderS020() = 0;
    
        virtual void RenderS021() = 0;
    
        virtual void RenderS030() = 0;
    
        virtual void RenderS040() = 0;
    
        //virtual void RenderS041() = 0; // NOSONAR VCR001 TODO Menu
    
        //virtual void RenderS043() = 0;
    
        //virtual void RenderS044() = 0;
    
        //virtual void RenderS045() = 0;
    
        virtual void RenderS050() = 0;

        virtual void RenderS903() = 0;
    
        virtual void RenderS060() = 0;

        virtual void RenderS061() = 0;

        virtual void RenderS062() = 0;
    
        //virtual void RenderS070() = 0;
    
        //virtual void RenderS071() = 0;
    
        //virtual void RenderS072() = 0;
    
        //virtual void RenderS080() = 0;
    
        //virtual void RenderS090() = 0;
    
        virtual void RenderDefault() = 0;

        virtual void Clear() = 0;

        virtual uint16_t GetRenderedSelectedIndex() const = 0;

        virtual bool GetRenderItems() const = 0;

        virtual std::vector<std::string_view> GetItemsToRender() const = 0;

        virtual std::string_view GetRenderedLine(
            uint8_t lineNumber) const = 0;

        virtual bool GetSubstituteLine0WithApplicationName() const = 0;
    };
}
