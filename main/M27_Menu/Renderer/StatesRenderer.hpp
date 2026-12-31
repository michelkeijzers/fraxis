// @file StatesRenderer.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IStatesRenderer.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include <array>
#include <vector>
#include <string>
#include <string_view>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Container
{
    class IContainerUtilities;
}

namespace M27::States
{
    class States;
}

namespace M27::Renderer
{
    class Renderer;

    class StatesRenderer : public IStatesRenderer
    {
    public:
        StatesRenderer(
            M27::States::States& states,
            M90::Assert::IAssert& assert,
            M90::Container::IContainerUtilities& containerUtilities);

        StatesRenderer(
            const StatesRenderer&) = default;
    
        StatesRenderer& operator=(
            const StatesRenderer&) = default;
    
        StatesRenderer(
            StatesRenderer&&) = default;
    
        StatesRenderer& operator=(
            StatesRenderer&&) = default;

        virtual ~StatesRenderer() = default;

        void RenderS000() override;
    
        void RenderS010() override;
    
        void RenderS020() override;
    
        void RenderS021() override;
    
        void RenderS030() override;
    
        void RenderS040() override;
    
        //void RenderS041() override; // NOSONAR VCR001 TODO Menu
    
        //void RenderS043() override;
    
        //void RenderS044() override;
    
        //void RenderS045() override;
    
        void RenderS050() override;

        void RenderS903() override;
    
        void RenderS060() override;

        void RenderS061() override;

        void RenderS062() override;
    
        //void RenderS070() override;
    
        //void RenderS071() override;
    
        //void RenderS072() override;
    
        //void RenderS080() override;
    
        //void RenderS090() override;
    
        void RenderDefault() override;

        void Clear() override;

        std::string_view GetRenderedLine(
            uint8_t lineNumber) const override;

        bool GetRenderItems() const override;

        std::vector<std::string_view> GetItemsToRender() const override; 

        uint16_t GetRenderedSelectedIndex() const override;

        bool GetSubstituteLine0WithApplicationName() const override;

    private:
        M27::States::States& _states;

        std::array<std::string, M40::I2c::Lcd2004DomainModelConstants::NUMBER_OF_LINES> 
            _renderedLines;

        std::vector<std::string_view> _itemsToRender;

        std::vector<std::string> _formattedItems;

        uint16_t _renderedSelectedIndex;

        bool _renderItems;

        bool _substituteLine0WithApplicationName;

        M90::Assert::IAssert& _assert;

        M90::Container::IContainerUtilities& _containerUtilities;
    };
}
