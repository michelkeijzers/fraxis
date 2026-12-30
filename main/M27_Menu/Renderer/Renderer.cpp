// @file Renderer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Renderer.hpp"
#include "StatesRenderer.hpp"
#include "../../M20_Applications/Games/Game.hpp"
#include "../../M20_Applications/Applications/Application.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModel.hpp"
#include "../../M40_DomainModels/I2c/Lcd2004/Lcd2004DomainModelConstants.hpp"
#include "../../M90_Utilities/String/IStringUtilities.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Math/MathUtilities.hpp"
#include <cstdio>
#include <cstdlib>
#include <algorithm>

namespace M27::Renderer
{
    using M20::Applications::ApplicationsInfo;

    Renderer::Renderer(
        IStatesRenderer& statesRenderer,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities,
        M27::States::States& states)
    :
        _assert(assert),
        _stringUtilities(stringUtilities),
        _statesRenderer(statesRenderer),
        _states(states),
        _previousResult({}),
        _currentResult({}),
        _iterationLines({})
    {
        // No functioality required.
    }

    std::array<std::string, Renderer::NUMBER_OF_LINES> Renderer::Render()
    {
        _previousResult = _currentResult; // Copy by value
    
        using enum M27::States::States::EState;
        switch (_states.GetCurrentState())
        {
        case S000_Welcome:                   
            _statesRenderer.RenderS000(); 
            break;

        case S010_SelectApplicationType:     
            _statesRenderer.RenderS010(); 
            break;

        case S020_SelectViewMode:   
            _statesRenderer.RenderS020(); 
            break;

        case S021_SelectTag:   
            _statesRenderer.RenderS021(); 
            break;

        case S030_SelectApplication:  
            _statesRenderer.RenderS030(); 
            break;

        case S040_ApplicationMode:
            _statesRenderer.RenderS040(); 
            break;

        case S050_Highscores:  
            _statesRenderer.RenderS050(); 
            break;

        default:            
            _statesRenderer.RenderDefault();
            break;
        }

        for (uint8_t index = 0; index < NUMBER_OF_LINES; index++)
        {
            _currentResult[index] = _statesRenderer.GetRenderedLine(index);
        }

        if (_statesRenderer.GetRenderItems())
        {
            for (uint8_t index = 1; index < NUMBER_OF_LINES; index++)
            {
                _currentResult[index] = "";
            }

            RenderItems(
                _statesRenderer.GetItemsToRender(), _statesRenderer.GetRenderedSelectedIndex());
        }

        for (uint8_t index = 0; index < NUMBER_OF_LINES; index++)
        {
            if ((index == 0) && (_statesRenderer.GetSubstituteLine0WithApplicationName()))
            {
                const auto& selectionStates =
                    _states.GetApplicationSelectionStates();
                const uint16_t selectedIndex =
                    selectionStates.GetSelectedApplicationIndex();
                const auto selectableIndices =
                    selectionStates.GetSelectableApplicationIndices();
                auto applicationName = ApplicationsInfo::GetNameByIndex(0);
                if ((selectedIndex < selectableIndices.size()) &&
                    (selectableIndices[selectedIndex] <
                        ApplicationsInfo::NUMBER_OF_APPLICATIONS))
                {
                    applicationName =
                        ApplicationsInfo::GetNameByIndex(selectableIndices[selectedIndex]);
                }

                _currentResult[index] = 
                    _stringUtilities.Center(
                        applicationName,
                        M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH);
            }
            else
            {
                _currentResult[index] = _stringUtilities.LeftAlign(
                    _currentResult[index], M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH);
            }

            _assert.Equals(
                M30::Types::ETaskId::ApplicationsTask,
                static_cast<uint8_t>(_currentResult[index].size()),
                M40::I2c::Lcd2004DomainModelConstants::LINE_WIDTH,
                "_currentResult.line" + std::to_string(index + 1)); // NOSONAR: No std::format
        }

        return _currentResult;
    }

    char Renderer::CalculateSymbol(
        uint8_t lineIndex,
        int16_t itemIndex,
        uint16_t selectedItemIndex,
        size_t numberOfItems) const
    {
        if (itemIndex == selectedItemIndex)
        {
            return '>';
        }
        else if (lineIndex == 0)
        {
            if (itemIndex == 0) return '-';
            return '^';
        }
        else if (lineIndex == 1)
        {
            if ((itemIndex >= 0) &&
                (static_cast<size_t>(itemIndex) + 1U == numberOfItems))
            {
                return '_';
            }
        }
        else if (lineIndex == 2)
        {
            if ((itemIndex >= 0) &&
                (static_cast<size_t>(itemIndex) + 1U == numberOfItems))
            {
                return '_';
            }
            return 'v';
        }

        return ' ';
    };

    std::string Renderer::GetHighscoreName(
        uint8_t index) const
    {
        // Implement your logic to get the highscore name based on the index
        const char* name;
        switch (index)
        {
        case 0: 
            name = "PM10"; 
            break;

        case 1: 
            name = "PM20"; 
            break;

        case 2: 
            name = "PM30"; 
            break;

        case 3:
            name = "PM40";
            break;

        default: name = 
            "UNKNOWN"; 
            break;
        }

        return name;
    }

    uint32_t Renderer::GetHighscoreValue(
        uint8_t index) const
    {
        // NOSONAR TODO: highscore. Implement your logic to get the highscore value based on the
        // index.
        return 100'000U - 1000U * static_cast<uint32_t>(index + 1U);
    }

    bool Renderer::IsDirty() const
    {
        return (_previousResult != _currentResult);
    }

    std::array<std::string, Renderer::NUMBER_OF_LINES> Renderer::GetCurrentResult() const
    {
        return _currentResult;
    }

    void Renderer::RenderItems(
        std::span<const std::string_view> stringsToShow,
        uint16_t selectedIndex)
    {
        std::array<int16_t, NUMBER_OF_ITEM_LINES> lineItemIndices = {};
        const size_t numberOfItems = stringsToShow.size();

        if ((numberOfItems == 0U) || (selectedIndex >= numberOfItems))
        {
            lineItemIndices.fill(-1);
            FillCurrentResult(lineItemIndices, selectedIndex, numberOfItems, stringsToShow);
            return;
        }

        if (selectedIndex == 0)
        {
            lineItemIndices[0] = 0;
            lineItemIndices[1] = 1;
            lineItemIndices[2] = 2;
        }
        else if (selectedIndex == numberOfItems - 1U)
        {
            lineItemIndices[0] = static_cast<int16_t>(selectedIndex - 2U);
            lineItemIndices[1] = static_cast<int16_t>(selectedIndex - 1U);
            lineItemIndices[2] = static_cast<int16_t>(selectedIndex);
        }
        else
        {
            lineItemIndices[0] = static_cast<int16_t>(selectedIndex - 1U);
            lineItemIndices[1] = static_cast<int16_t>(selectedIndex);
            lineItemIndices[2] = static_cast<int16_t>(selectedIndex + 1U);
        }

        while (lineItemIndices[0] < 0)
        {
            lineItemIndices[0]++;
            lineItemIndices[1]++;
            lineItemIndices[2]++;
        }

        for (uint8_t index = 0; index < NUMBER_OF_ITEM_LINES; index++)
        {
            if ((lineItemIndices[index] < 0) ||
                (static_cast<size_t>(lineItemIndices[index]) >= stringsToShow.size()))
            {
                lineItemIndices[index] = -1;
            }
        }

        FillCurrentResult(lineItemIndices, selectedIndex, numberOfItems, stringsToShow);
    }

    void Renderer::FillCurrentResult(
        const std::array<int16_t, NUMBER_OF_ITEM_LINES>& lineItemIndices,
        uint16_t selectedItemIndex,
        size_t numberOfItems,
        std::span<const std::string_view> stringsToShow)
    {
        for (uint8_t lineIndex = 0; lineIndex < NUMBER_OF_ITEM_LINES; lineIndex++)
        {
            _iterationLines[lineIndex] =
            {
                CalculateSymbol(
                    lineIndex, 
                    lineItemIndices[lineIndex],
                    selectedItemIndex, 
                    numberOfItems),
                lineItemIndices[lineIndex]
            };

            const int16_t itemIndex = _iterationLines[lineIndex].index;

            if ((itemIndex >= 0) &&
                (static_cast<size_t>(itemIndex) < stringsToShow.size()))
            {
                _currentResult[static_cast<size_t>(lineIndex) + 1] =
                    std::string(1, _iterationLines[lineIndex].symbol) + " " +
                    std::string(stringsToShow[static_cast<size_t>(itemIndex)]);
            }
        }
    }
}
