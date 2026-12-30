// @file StatesRenderer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "StatesRenderer.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M27_Menu/States/States.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Container/ContainerUtilities.hpp"
#include <cstdint>

namespace M27::Renderer
{
    using M20::Applications::Application;
    using M20::Applications::ApplicationsInfo;

    StatesRenderer::StatesRenderer(
        M27::States::States& states,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities)
    :
        _states(states),
        _renderedLines({}),
        _itemsToRender({}),
        _renderedSelectedIndex(0),
        _renderItems(false),
        _substituteLine0WithApplicationName(false),
        _assert(assert),
        _containerUtilities(containerUtilities)
    {
        // No functionality required.
    }

    void StatesRenderer::RenderS000()
    {
        _renderedLines[0] = "--------------------";
        _renderedLines[1] = "Welcome to";
        _renderedLines[2] = "FRAXIS v0.1";
        _renderedLines[3] = "--------------------";
    }

    void StatesRenderer::RenderS010()
    {
        _renderedLines[0] = "Select Type";
        _renderedSelectedIndex = static_cast<uint8_t>(
            _states.GetApplicationSelectionStates().GetSelectedApplicationType());
        _itemsToRender =
        { 
            "Game", 
            "Demo", 
            "Tool", 
            "Utility" 
        };
        _assert.Equals(
            M30::Types::ETaskId::ApplicationsTask,
            static_cast<uint16_t>(_itemsToRender.size()),
            static_cast<uint16_t>(Application::EType::Last), "S020 applicationTypesToStrings");
       
        _renderItems = true;
    }

    void StatesRenderer::RenderS020()
    {
        _renderedLines[0] = "Select View Mode";
        _renderedSelectedIndex = static_cast<uint8_t>(
            _states.GetApplicationSelectionStates().GetSelectedViewMode());
        _itemsToRender =
        {
            "All",
            "Recent", 
            "Most Used", 
            "Favorites", 
            "Alphabetic", 
            "Tag", 
            "New", 
            "Random"
        };

        _renderItems = true;
    }

    void StatesRenderer::RenderS021()
    {
        _renderedLines[0] = "Select Tag";
        
        _renderedSelectedIndex = _states.GetApplicationSelectionStates().GetSelectedTagIndex();
        static constexpr std::array<std::string_view, Application::NUMBER_OF_TAGS> tagToStrings =
        {
            "Arcade", 
            "Audio", 
            "Continuous", 
            "Diagnostics", 
            "Displays",
            "DistanceSensors", 
            "HardwareTests", 
            "Horizontal", 
            "Info", 
            "Interactive",
            "Joysticks", 
            "Leds", 
            "LedStrips", 
            "Microphone", 
            "Puzzle",
            "Racing", 
            "ServiceTest", 
            "Shooter", 
            "Speaker", 
            "SinglePlayer", 
            "Static",
            "TimeBased", 
            "TurnBased", 
            "TwoPlayers", 
            "Vertical"
        };

        _itemsToRender.clear();
        for (auto tag : _states.GetApplicationSelectionStates().GetSelectableTags())
        {
            const auto tagIndex = static_cast<size_t>(tag);
            if (tagIndex < tagToStrings.size())
            {
                _itemsToRender.push_back(tagToStrings[tagIndex]);
            }
        }

        _renderItems = true;
    }

    void StatesRenderer::RenderS030()
    {
        _renderedLines[0] = "Select ";

        std::string applicationType = "";

        using enum Application::EType;
        switch (_states.GetApplicationSelectionStates().GetSelectedApplicationType())
        {
        case Game: 
            applicationType = "Game"; 
            break;

        case Demo:
            applicationType = "Demo";
            break;

        case Tool:   
            applicationType = "Tool";     
            break;

        case Utility:
            applicationType = "Utility";  
            break;

        default:                           
            _assert.Fail(
                M30::Types::ETaskId::ApplicationsTask, "Unknown application type index");
            break;
        }

        _renderedLines[0] += " " + applicationType;

        _states.GetApplicationSelectionStates().SortSelectableApplications();

        _itemsToRender.clear();
        for (uint16_t selectableApplicationIndex :
            _states.GetApplicationSelectionStates().GetSelectableApplicationIndices())
        {
            if (selectableApplicationIndex >= ApplicationsInfo::GetNumberOfApplications())
            {
                continue;
            }
            _itemsToRender.push_back(
                ApplicationsInfo::GetNameByIndex(selectableApplicationIndex));
        }
        _assert.Equals(M30::Types::ETaskId::ApplicationsTask,
            static_cast<uint16_t>(_itemsToRender.size()),
            static_cast<uint16_t>(
                _states.GetApplicationSelectionStates().GetSelectableApplicationIndices().size()),
            "S030 application names");

        _renderedSelectedIndex = 
            _states.GetApplicationSelectionStates().GetSelectedApplicationIndex();

        _renderItems = true;
    }

    void StatesRenderer::RenderS040()
    {
        _substituteLine0WithApplicationName = true;

        std::array<
            std::string_view, M27::States::ApplicationModesStates::NUMBER_OF_APPLICATION_MODES>
                applicationModesToStrings =
        {
            "Start",
            "Running", 
            "Resume",
            "Quit", 
            "Settings", 
            "Highscores", 
            "Make Favorite",
            "Reset Settings", 
            "Reset Highscores", 
            "Reset # Started", 
            "Reset Start Time"
        };

        _itemsToRender.clear();
        auto selectableApplicationModes =
            _states.GetApplicationModesStates().GetSelectableApplicationModes();

        // Convert application modes to names and int vector, skipping invalid modes.
        std::vector<int> selectableApplicationModesAsInts{};
        selectableApplicationModesAsInts.reserve(selectableApplicationModes.size());
        for (const auto applicationMode : selectableApplicationModes)
        {
            const auto applicationModeIndex = static_cast<size_t>(applicationMode);
            if (applicationModeIndex >= applicationModesToStrings.size())
            {
                continue;
            }
            _itemsToRender.push_back(applicationModesToStrings[applicationModeIndex]);
            selectableApplicationModesAsInts.push_back(static_cast<int>(applicationMode));
        }

        // Find index.
        _renderedSelectedIndex = static_cast<uint8_t>(
            _containerUtilities.FindFirstIndexOf(
                selectableApplicationModesAsInts,
                static_cast<int>(
                    _states.GetApplicationModesStates().GetSelectedApplicationMode())));

        _renderItems = true;
    }

    /// @brief Format: 01234567890123456789
    ///                > NameOfPl: 12345678
    ///                v Next    :  9834576
    void StatesRenderer::RenderS050()
    {
        _renderedLines[0] = "Highscores";
        // NOSONAR TODO highscores
        //std::vector<std::string> lookupTable; // NOSONAR S125 Commented code
        //lookupTable.reserve(Highscores::MAX_NUMBER_OF_ENTRIES);
        //uint16_t applicationIndex = 
        // _states.GetApplicationSelectionStates().GetSelectableApplicationIndices()
        //     [_states.GetApplicationSelectionStates().GetSelectedApplicationIndex()];
        // const Game* game = static_cast<const Game*>(application);
        //Assert::IsNotNullptr(M30::Types::ETaskId::ApplicationsTask, static_cast<const void*>(game), "game");
        //
        // for (uint8_t entryIndex = 0; entryIndex < game->GetHighscores().GetEntries().size(); entryIndex++)
        //{
            //HS: use new application / load highscores
            //Highscore highscore = game->GetHighscores().GetEntries()[entryIndex];
            //std::string line;
            //line.reserve(Lcd2004::LINE_WIDTH);
            //line.append(highscore.GetName()); // NOSONAR TODO: -> pad left
            //line.append(":");
            //line.append(std::to_string(highscore.GetScore())); // NOSONAR TODO: -> pad right
            //lookupTable.push_back(std::move(line));
         //};
        //RenderItems(lookupTable, _states.GetSelectedHighscoreIndex());

        _renderItems = true;
    }

    void StatesRenderer::RenderDefault()
    {
        _renderedLines[0] = "NOT IMPLEMENTED";
        _renderedLines[1] = "YET";
    }

    void StatesRenderer::Clear()
    {
        _renderItems = false;
        _substituteLine0WithApplicationName = false;
    }

    bool StatesRenderer::GetRenderItems() const
    {
        return _renderItems;
    }

    std::vector<std::string_view> StatesRenderer::GetItemsToRender() const
    {
        return _itemsToRender;
    }

    std::string_view StatesRenderer::GetRenderedLine(
        uint8_t lineNumber) const
    {
        if (lineNumber >= _renderedLines.size())
        {
            return {};
        }
        return _renderedLines[lineNumber];
    }

    uint16_t StatesRenderer::GetRenderedSelectedIndex() const
    {
        return _renderedSelectedIndex;
    }

    bool StatesRenderer::GetSubstituteLine0WithApplicationName() const
    {
        return _substituteLine0WithApplicationName;
    }
}
