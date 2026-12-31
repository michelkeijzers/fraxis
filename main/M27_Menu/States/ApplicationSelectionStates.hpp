// @file ApplicationSelectionStates.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../M20_Applications/Applications/Application.hpp"
#include <cstdint>
#include <vector>

namespace M20
{
    class ApplicationsManager;
}

namespace M20::Nvs
{
    class INvsMenu;
}

namespace M80::RandomService
{
    class IRandomService;
}

namespace M90::Assert
{
    class IAssert;
}

namespace M27::States
{
    using M20::ApplicationsManager;
    using M20::Applications::Application;
    using M20::Applications::IApplication;

    class States;

    class ApplicationSelectionStates
    {
    public:
        ApplicationSelectionStates(
            States& states,
            M20::Nvs::INvsMenu& nvsMenu,
            M80::RandomService::IRandomService& randomService,
            M90::Assert::IAssert& assert);

        ApplicationSelectionStates(
            const ApplicationSelectionStates&) = delete;
    
        ApplicationSelectionStates& operator=(
            const ApplicationSelectionStates&) = delete;
    
        ApplicationSelectionStates(
            ApplicationSelectionStates&&) = delete;
    
        ApplicationSelectionStates& operator=(
            ApplicationSelectionStates&&) = delete;

        ~ApplicationSelectionStates() = default;

        enum class EViewMode : uint8_t
        {
            All,
            Recent,
            MostUsed,
            Favorites,
            Alphabetic,
            Tag,
            New,
            Random,
            Last
        };

        static constexpr uint8_t NUMBER_OF_VIEW_MODES = static_cast<uint8_t>(EViewMode::Last);

        [[nodiscard]] uint16_t GetSelectedApplicationIndex() const;

        void SetSelectedApplicationIndex(
            uint16_t selectedApplicationIndex);

        [[nodiscard]] EViewMode GetSelectedViewMode() const;

        void SetSelectedViewMode(
            EViewMode selectedViewMode);

        void ModifySelectedViewMode(
            bool increase);

        [[nodiscard]] uint8_t GetSelectedTagIndex() const;

        void SetSelectedTagIndex(
            uint8_t selectedTagIndex);

        [[nodiscard]] std::vector<Application::ETag> GetSelectableTags() const;

        [[nodiscard]] Application::EType GetSelectedApplicationType() const;

        void SetSelectedApplicationType(
            Application::EType applicationType);

        void ModifySelectedApplicationType(
            bool increase);

        void FilterSelectableTags();

        void FilterSelectableApplications();

        [[nodiscard]] std::vector<uint16_t> GetSelectableApplicationIndices() const;

        void SetSelectableApplicationIndices(
            std::vector<uint16_t> selectableApplicationIndices);

        void SortSelectableApplications();

    private:
        void FilterSelectableTagFromApplicationIndex(
            uint16_t applicationIndex);

        void FilterSelectableApplicationsByTags(
            uint16_t applicationIndex,
            bool& append);

        void ClampSelectedApplicationIndex();
        
        M20::Nvs::INvsMenu& _nvsMenu;

        States& _states;

        std::vector<uint16_t> _selectableApplicationIndices;

        std::vector<Application::ETag> _selectableTags;

        M80::RandomService::IRandomService& _randomService;

        M90::Assert::IAssert& _assert;
    };
}
