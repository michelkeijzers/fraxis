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
#include <string>

namespace M27::Renderer
{
    namespace
    {
        constexpr uint32_t MAX_DISPLAYED_SCORE = 999'999'999U;
        constexpr size_t SCORE_DIGITS = 9U;

        std::string FormatScore(uint32_t score)
        {
            if (score > MAX_DISPLAYED_SCORE)
            {
                score = MAX_DISPLAYED_SCORE;
            }
            std::string text = std::to_string(score);
            if (text.size() < SCORE_DIGITS)
            {
                text.insert(0, SCORE_DIGITS - text.size(), ' ');
            }
            return text;
        }

        std::string FormatHighscore(
            const M20::Games::Highscore& highscore)
        {
            std::string name(highscore.GetName());
            name.resize(M20::Games::Highscore::MAX_NAME_LENGTH, ' ');
            return name + ":" + FormatScore(highscore.GetScore());
        }
    }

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
        _formattedItems({}),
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
        Clear();
        _renderedLines[0] = "--------------------";
        _renderedLines[1] = "Welcome to";
        _renderedLines[2] = "FRAXIS v0.1";
        _renderedLines[3] = "--------------------";
    }

    void StatesRenderer::RenderS010()
    {
        Clear();
        _renderedLines[0] = "Select Type";
        _renderedSelectedIndex = _states.IsSystemSettingsSelected()
            ? static_cast<uint8_t>(Application::EType::Last)
            : static_cast<uint8_t>(
                _states.GetApplicationSelectionStates().GetSelectedApplicationType());
        _itemsToRender =
        { 
            "Game", 
            "Demo", 
            "Tool", 
            "Utility",
            "Settings"
        };
        _assert.Equals(
            M30::Types::ETaskId::ApplicationsTask,
            static_cast<uint32_t>(_itemsToRender.size()),
            static_cast<uint32_t>(Application::EType::Last) + 1U,
            "S020 applicationTypesToStrings");
       
        _renderItems = true;
    }

    void StatesRenderer::RenderS020()
    {
        Clear();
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
        Clear();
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
            "Vertical",
            "Ball",
            "Bounce",
            "DualMatrix",
            "Famous"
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
        Clear();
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

        if (_states.GetApplicationModesStates().IsConfirmResetHighscores())
        {
            _renderedLines[0] = "";
            _renderedLines[1] = "  Reset highscores";
            _renderedLines[2] = "Press again: confirm";
            _renderedLines[3] = "Up/Down: cancel";
            _itemsToRender.clear();
            _renderItems = false;
            return;
        }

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
        _renderedLines[1] = "";
        _renderedLines[2] = "";
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = 0;
        _renderItems = false;

        auto& highscoresStates = _states.GetHighscoresStates();
        _renderedSelectedIndex = highscoresStates.GetSelectedIndex();

        using M20::Games::EHighscoresStatus;
        switch (highscoresStates.GetStatus())
        {
        case EHighscoresStatus::NotLoaded:
        case EHighscoresStatus::Loading:
            _renderedLines[1] = "Loading...";
            return;

        case EHighscoresStatus::NoCard:
            _renderedLines[1] = "No SD card";
            return;

        case EHighscoresStatus::Error:
            _renderedLines[1] = "Read error";
            return;

        case EHighscoresStatus::Loaded:
        default:
            break;
        }

        const M20::Games::Highscores& highscores =
            highscoresStates.GetHighscores();
        const uint8_t count = highscores.GetCount();
        if (count == 0)
        {
            _renderedLines[1] = "No highscores";
            return;
        }

        _formattedItems.reserve(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES);
        for (uint8_t index = 0; index < count; index++)
        {
            _formattedItems.push_back(
                FormatHighscore(highscores.GetEntries()[index]));
        }
        for (const std::string& item : _formattedItems)
        {
            _itemsToRender.push_back(std::string_view(item));
        }

        _renderItems = true;
    }

    /// @brief Preset list of S060.
    /// Format: line 0 application name, lines 1..3 preset names.
    void StatesRenderer::RenderS060()
    {
        auto& settingsStates = _states.GetSettingsMenuStates();
        _renderedLines[0] = "";
        _renderedLines[1] = "";
        _renderedLines[2] = "";
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = settingsStates.GetSelectedPresetIndex();
        _renderItems = false;
        _substituteLine0WithApplicationName = true;

        if (settingsStates.IsRenaming())
        {
            _substituteLine0WithApplicationName = false;
            _renderedLines[0] = "Rename preset";
            std::string name(
                M20::Settings::Presets::MAX_NAME_LENGTH, ' ');
            const std::string_view current = settingsStates.GetRenameName();
            for (size_t index = 0;
                 (index < current.size()) && (index < name.size()); index++)
            {
                name[index] = current[index];
            }
            _renderedLines[1] = name;
            std::string cursor(name.size(), ' ');
            const uint8_t position = settingsStates.GetRenameCursor();
            if (static_cast<size_t>(position) < cursor.size())
            {
                cursor[position] = '^';
            }
            _renderedLines[2] = cursor;
            _renderedLines[3] = "Btn:Save Sys:Cancel";
            return;
        }

        if (settingsStates.GetStatus() == M20::Games::EHighscoresStatus::NoCard)
        {
            _renderedLines[1] = "No SD card";
            return;
        }

        const std::string_view message = settingsStates.GetMessage();
        if (!message.empty())
        {
            _renderedLines[1] = std::string(message);
            _renderedLines[2] = "Up/Down: select";
            _renderedLines[3] = "Left: back";
            return;
        }

        const M20::Settings::Presets* presets = settingsStates.GetPresets();
        if ((presets == nullptr) || (presets->GetCount() == 0U))
        {
            _renderedLines[1] = "No presets";
            return;
        }

        const uint8_t lastSelected = presets->GetLastSelectedIndex();
        _formattedItems.reserve(presets->GetCount());
        for (uint8_t index = 0; index < presets->GetCount(); index++)
        {
            std::string text(presets->GetPreset(index).GetName());
            if (index == lastSelected)
            {
                text += " *";
            }
            _formattedItems.push_back(std::move(text));
        }
        for (const std::string& item : _formattedItems)
        {
            _itemsToRender.push_back(std::string_view(item));
        }
        _renderItems = true;
    }

    /// @brief Setting list of S061.
    /// Format: line 0 preset name, items "Name: value".
    void StatesRenderer::RenderS061()
    {
        auto& settingsStates = _states.GetSettingsMenuStates();
        _renderedLines[0] = "Settings";
        _renderedLines[1] = "";
        _renderedLines[2] = "";
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = settingsStates.GetSelectedSettingIndex();
        _renderItems = false;
        _substituteLine0WithApplicationName = false;

        const M20::Settings::Presets* presets = settingsStates.GetPresets();
        const uint8_t presetIndex = settingsStates.GetSelectedPresetIndex();
        if ((presets == nullptr) || !presets->IsValidIndex(presetIndex))
        {
            _renderedLines[1] = "No presets";
            return;
        }

        const M20::Settings::Preset& preset = presets->GetPreset(presetIndex);
        _renderedLines[0] = std::string(preset.GetName());

        const M20::Settings::Settings& settings = preset.GetSettings();
        if (settings.GetCount() == 0U)
        {
            _renderedLines[1] = "No settings";
            return;
        }

        _formattedItems.reserve(settings.GetCount());
        for (uint8_t index = 0; index < settings.GetCount(); index++)
        {
            const M20::Settings::SettingValue* value = settings.GetValue(index);
            if (value == nullptr)
            {
                continue;
            }
            const M20::Settings::SettingDefinition* definition =
                value->GetDefinition();
            std::string text = (definition != nullptr)
                ? std::string(definition->name)
                : std::string("?");
            text += ": ";
            text += M27::States::SettingsMenuStates::FormatValue(*value);
            _formattedItems.push_back(std::move(text));
        }
        for (const std::string& item : _formattedItems)
        {
            _itemsToRender.push_back(std::string_view(item));
        }
        _renderItems = true;
    }

    /// @brief Edit screen of S062.
    /// Format: line 0 setting name, line 1 value, line 2 limits,
    /// line 3 cursor marker for Int, Float and String.
    void StatesRenderer::RenderS062()
    {
        auto& settingsStates = _states.GetSettingsMenuStates();
        _renderedLines[0] = "Edit setting";
        _renderedLines[1] = "";
        _renderedLines[2] = "";
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = 0;
        _renderItems = false;
        _substituteLine0WithApplicationName = false;

        const M20::Settings::SettingValue* value = settingsStates.GetEditValue();
        if ((value == nullptr) || !value->IsValid())
        {
            _renderedLines[0] = "No setting";
            return;
        }

        const M20::Settings::SettingDefinition* definition =
            value->GetDefinition();
        if (definition != nullptr)
        {
            _renderedLines[0] = std::string(definition->name);
        }

        const std::string valueText = settingsStates.FormatEditValue();
        _renderedLines[1] = "  " + valueText;
        _renderedLines[2] = "  " + settingsStates.FormatEditLimit();

        using M20::Settings::ESettingType;
        if ((value->GetType() == ESettingType::String) ||
            (value->GetType() == ESettingType::Int) ||
            (value->GetType() == ESettingType::Float))
        {
            std::string cursor(2U + settingsStates.GetEditCursor(), ' ');
            cursor += '^';
            _renderedLines[3] = cursor;
        }
    }

    /// @brief System settings list of S070.
    /// Format: line 0 title, items "Name: value".
    void StatesRenderer::RenderS070()
    {
        const auto& systemStates = _states.GetSystemSettingsStates();
        _renderedLines[0] = "System settings";
        _renderedLines[1] = "";
        _renderedLines[2] = "";
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = systemStates.GetSelectedSettingIndex();
        _renderItems = false;
        _substituteLine0WithApplicationName = false;

        if (systemStates.IsConfirmResetSystemSettings())
        {
            _renderedLines[0] = "System settings";
            _renderedLines[1] = "  Reset Defaults";
            _renderedLines[2] = "Press again: confirm";
            _renderedLines[3] = "Up/Down: cancel";
            return;
        }

        _formattedItems.reserve(
            M27::States::SystemSettingsStates::NUMBER_OF_SETTINGS);
        for (uint8_t index = 0;
            index < M27::States::SystemSettingsStates::NUMBER_OF_SETTINGS; index++)
        {
            std::string text(
                M27::States::SystemSettingsStates::GetSettingName(index));
            if (!M27::States::SystemSettingsStates::IsActionSetting(index))
            {
                text += ": ";
                text += M27::States::SystemSettingsStates::FormatValue(
                    index, systemStates.GetSettingValue(index));
            }
            _formattedItems.push_back(std::move(text));
        }
        for (const std::string& item : _formattedItems)
        {
            _itemsToRender.push_back(std::string_view(item));
        }
        _renderItems = true;
    }

    /// @brief Edit screen of S071.
    /// Format: line 0 setting name, line 1 value, line 2 limits.
    void StatesRenderer::RenderS071()
    {
        const auto& systemStates = _states.GetSystemSettingsStates();
        const uint8_t settingIndex = systemStates.GetEditSettingIndex();
        _renderedLines[0] = std::string(
            M27::States::SystemSettingsStates::GetSettingName(settingIndex));
        _renderedLines[1] = "  " + systemStates.FormatEditValue();
        _renderedLines[2] = "  " + systemStates.FormatEditLimit();
        _renderedLines[3] = "";
        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = 0;
        _renderItems = false;
        _substituteLine0WithApplicationName = false;
    }

    void StatesRenderer::RenderS903()
    {
        auto& playerIdStates = _states.GetPlayerIdStates();
        _renderedLines[0] = "Enter initials";
        _renderedLines[1] = std::string(playerIdStates.GetName());

        std::string cursor(
            M27::States::PlayerIdStates::NAME_LENGTH, ' ');
        const uint8_t cursorPosition = playerIdStates.GetCursorPosition();
        if (static_cast<size_t>(cursorPosition) < cursor.size())
        {
            cursor[cursorPosition] = '^';
        }
        _renderedLines[2] = cursor;
        _renderedLines[3] = "Score: " +
            std::to_string(playerIdStates.GetScore());

        _itemsToRender.clear();
        _formattedItems.clear();
        _renderedSelectedIndex = 0;
        _renderItems = false;
        _substituteLine0WithApplicationName = false;
    }

    void StatesRenderer::RenderDefault()
    {
        Clear();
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
