// @file StatesRenderer.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "StatesRenderer.hpp"
#include "Renderer.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M90_Utilities/Assert/IAssert.hpp"
#include "../../M90_Utilities/Container/ContainerUtilities.hpp"
#include <cstdint>
#include <vector>

namespace M27::Renderer
{
    using M20::Applications::Application;
    using M20::Applications::ApplicationsInfo;

    StatesRenderer::StatesRenderer(
        Renderer& renderer,
        M27::States::States& states,
        M90::Assert::IAssert& assert,
        M90::Container::IContainerUtilities& containerUtilities)
    :
        _renderer(renderer),
        _states(states),
        _assert(assert),
        _containerUtilities(containerUtilities)
    {
    }

    void StatesRenderer::RenderS000()
    {
        _renderer.SetCurrentResultLine(0, "--------------------");
        _renderer.SetCurrentResultLine(1, "Welcome to");
        _renderer.SetCurrentResultLine(2, "FRAXIS v0.1");
        _renderer.SetCurrentResultLine(3, "--------------------");
    }

    void StatesRenderer::RenderS010()
    {
        _renderer.SetCurrentResultLine(0, "Select Type");
        auto applicationTypeIndex = static_cast<uint8_t>(
            _states.GetApplicationSelectionStates().GetSelectedApplicationType());
        const std::array<std::string_view, Application::NUMBER_OF_TYPES> applicationTypesToStrings =
        { 
            "Game", 
            "Demo", 
            "Tool", 
            "Utility" 
        };
        _assert.Equals(
            M30::Types::ETaskId::ApplicationsTask,
            static_cast<uint16_t>(applicationTypesToStrings.size()), 
            static_cast<uint16_t>(Application::EType::Last), "S020 applicationTypesToStrings");
        _renderer.RenderItems(applicationTypesToStrings, applicationTypeIndex);
    }

    void StatesRenderer::RenderS020()
    {
        _renderer.SetCurrentResultLine(0, "Select View Mode");
        auto viewModeIndex = static_cast<uint8_t>(
            _states.GetApplicationSelectionStates().GetSelectedViewMode());
        const std::array<std::string_view, M27::States::ApplicationSelectionStates::NUMBER_OF_VIEW_MODES>
            viewModesToStrings = 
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
        _renderer.RenderItems(viewModesToStrings, viewModeIndex);
    }

    void StatesRenderer::RenderS021()
    {
        _renderer.SetCurrentResultLine(0, "Select Tag");
        auto selectedTagIndex = _states.GetApplicationSelectionStates().GetSelectedTagIndex();

        const std::array<std::string_view, Application::NUMBER_OF_TAGS> tagToStrings =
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

        std::vector<std::string_view> stringFilteredTags;
        for (auto tag : _states.GetApplicationSelectionStates().GetSelectableTags())
        {
            stringFilteredTags.push_back(tagToStrings[static_cast<uint16_t>(tag)]);
        }

        _renderer.RenderItems(stringFilteredTags, selectedTagIndex);
    }

    void StatesRenderer::RenderS030()
    {
        _renderer.SetCurrentResultLine(0, "Select ");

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

        _renderer.AppendToCurrentResultLine(0, applicationType);

        std::vector<std::string_view> applicationNames;
        for (uint16_t selectableApplicationIndex :
            _states.GetApplicationSelectionStates().GetSelectableApplicationIndices())
        {
            applicationNames.push_back(ApplicationsInfo::GetNameByIndex(selectableApplicationIndex));
        }
        _states.GetApplicationSelectionStates().SortSelectableApplications();
        _assert.Equals(M30::Types::ETaskId::ApplicationsTask,
            static_cast<uint16_t>(applicationNames.size()), 
            static_cast<uint16_t>(
                _states.GetApplicationSelectionStates().GetSelectableApplicationIndices().size()),
            "S030 application names");
        _renderer.RenderItems(
            applicationNames, _states.GetApplicationSelectionStates().GetSelectedApplicationIndex());
    }

    void StatesRenderer::RenderS040()
    {
        _renderer.SetCurrentResultLine(0, _renderer.GetCurrentApplicationName());

        std::array<std::string_view, M27::States::ApplicationModesStates::NUMBER_OF_APPLICATION_MODES>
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

        std::vector<std::string_view> stringFilteredApplicationModes;
        auto selectableApplicationModes =
            _states.GetApplicationModesStates().GetSelectableApplicationModes();
        for (auto applicationMode : selectableApplicationModes)
        {
            stringFilteredApplicationModes.push_back(
                applicationModesToStrings[static_cast<uint16_t>(applicationMode)]);
        }

        // Convert application modes to int vector.
        std::vector<int> selectableApplicationModesAsInts{};
        selectableApplicationModesAsInts.reserve(selectableApplicationModes.size());
        for (const auto mode : selectableApplicationModes)
        {
            selectableApplicationModesAsInts.push_back(static_cast<int>(mode));
        }

        // Find index.
        auto selectedApplicationModeIndex = static_cast<uint8_t>(
            _containerUtilities.FindFirstIndexOf(
                selectableApplicationModesAsInts,
                static_cast<int>(_states.GetApplicationModesStates().GetSelectedApplicationMode())));

        _renderer.RenderItems(stringFilteredApplicationModes, selectedApplicationModeIndex);
    }

    /// @brief Format: 01234567890123456789
    ///                > NameOfPl: 12345678
    ///                v Next    :  9834576
    void StatesRenderer::RenderS050()
    {
        _renderer.SetCurrentResultLine(0, "Highscores");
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
    }

    void StatesRenderer::RenderDefault()
    {
        _renderer.SetCurrentResultLine(0, "NOT IMPLEMENTED");
        _renderer.SetCurrentResultLine(1, "YET");
    }
}
