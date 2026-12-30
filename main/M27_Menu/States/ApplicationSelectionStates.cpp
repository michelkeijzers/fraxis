// @file ApplicationSelectionStates.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationSelectionStates.hpp"
#include "../../M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../M20_Applications/ApplicationsManager.hpp"
#include "../../M20_Applications/Nvs/INvsMenu.hpp"
#include "../../M80_Services/RandomService/RandomService.hpp"
#include "../../M90_Utilities/Math/MathUtilities.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include <algorithm>
#include <random>

namespace M27::States
{
    using M20::Applications::ApplicationsInfo;

    ApplicationSelectionStates::ApplicationSelectionStates(
        States& states,
        M20::Nvs::INvsMenu& nvsMenu,
        M80::RandomService::IRandomService& randomService,
        M90::Assert::IAssert& assert)
    :
        _nvsMenu(nvsMenu),
        _states(states),
        _selectableApplicationIndices({}),
        _selectableTags({}),
        _randomService(randomService),
        _assert(assert)
    {
        // No functionality required.
    }

    std::vector<Application::ETag> ApplicationSelectionStates::GetSelectableTags() const
    {
        return _selectableTags;
    }

    std::vector<uint16_t> ApplicationSelectionStates::GetSelectableApplicationIndices() const
    {
        return _selectableApplicationIndices;
    }

    void ApplicationSelectionStates::SetSelectableApplicationIndices(
        std::vector<uint16_t> selectableApplicationIndices)
    {
        _selectableApplicationIndices = selectableApplicationIndices;
        ClampSelectedApplicationIndex();
    }

    uint16_t ApplicationSelectionStates::GetSelectedApplicationIndex() const
    {
        return _nvsMenu.GetLastSelectedApplicationIndex();
    }

    void ApplicationSelectionStates::SetSelectedApplicationIndex(
        uint16_t index)
    {
        _nvsMenu.SetLastSelectedApplicationIndex(index);
    }

    ApplicationSelectionStates::EViewMode ApplicationSelectionStates::GetSelectedViewMode() const
    {
        return static_cast<EViewMode>(_nvsMenu.GetLastSelectedViewModeIndex());
    }

    void ApplicationSelectionStates::SetSelectedViewMode(
        EViewMode selectedViewMode)
    {
        _nvsMenu.SetLastSelectedViewModeIndex(static_cast<uint8_t>(selectedViewMode));
    }

    void ApplicationSelectionStates::ModifySelectedViewMode(
        bool increase)
    {
        const auto last = static_cast<uint8_t>(EViewMode::Last);
        const int delta = increase ? 1 : -1;
        const int current = static_cast<int>(GetSelectedViewMode());
        const int count = static_cast<int>(last);
        const int wrapped = ((current + delta) % count + count) % count;
        const auto applicationViewModeIndex = static_cast<uint8_t>(wrapped);

        _nvsMenu.SetLastSelectedViewModeIndex(applicationViewModeIndex);
    }

    uint8_t ApplicationSelectionStates::GetSelectedTagIndex() const
    {
        return _nvsMenu.GetLastSelectedTagIndex();
    }

    void ApplicationSelectionStates::SetSelectedTagIndex(
        uint8_t selectedTagIndex)
    {
        _nvsMenu.SetLastSelectedTagIndex(selectedTagIndex);
    }

    Application::EType ApplicationSelectionStates::GetSelectedApplicationType() const
    {
        return static_cast<Application::EType>(_nvsMenu.GetLastSelectedApplicationTypeIndex());
    }

    void ApplicationSelectionStates::SetSelectedApplicationType(
        Application::EType applicationType)
    {
        _nvsMenu.SetLastSelectedApplicationTypeIndex(static_cast<uint8_t>(applicationType));
    }

    void ApplicationSelectionStates::ModifySelectedApplicationType(
        bool increase)
    {
        const auto last = static_cast<uint8_t>(Application::EType::Last);
        const int delta = increase ? 1 : -1;
        const int current = static_cast<int>(GetSelectedApplicationType());
        const int count = static_cast<int>(last);
        const int wrapped = ((current + delta) % count + count) % count;
        const auto applicationTypeIndex = static_cast<uint8_t>(wrapped);

        _nvsMenu.SetLastSelectedApplicationTypeIndex(applicationTypeIndex);
    }

    void ApplicationSelectionStates::FilterSelectableTags()
    {
        _selectableTags.clear();
        for (uint16_t applicationIndex = 0; 
            applicationIndex < ApplicationsInfo::GetNumberOfApplications();
            applicationIndex++)
        {
            FilterSelectableTagFromApplicationIndex(applicationIndex);
        }
    }

    void ApplicationSelectionStates::FilterSelectableTagFromApplicationIndex(
        uint16_t applicationIndex)
    {

        if (ApplicationsInfo::GetTypeByIndex(applicationIndex) == GetSelectedApplicationType())
        {
            for (IApplication::ETag tag : ApplicationsInfo::GetTagsByIndex(applicationIndex))
            {
                if (std::find(_selectableTags.begin(), _selectableTags.end(), tag) ==
                    _selectableTags.end())
                {
                    _selectableTags.push_back(tag);
                }
            }
        }
    }

    void ApplicationSelectionStates::FilterSelectableApplications()
    {
        _selectableApplicationIndices.clear();
        for (uint16_t applicationIndex = 0; 
            applicationIndex < ApplicationsInfo::GetNumberOfApplications();
            applicationIndex++)
        {
            if (const std::string_view menuName(M27::MenuApplication::NAME.data(),
                M27::MenuApplication::NAME.size());
                ApplicationsInfo::GetNameByIndex(applicationIndex) == menuName)
            {
                continue;
            }

            if (ApplicationsInfo::GetTypeByIndex(applicationIndex) != GetSelectedApplicationType())
            {
                continue;
            }

            bool append = false;
            switch (GetSelectedViewMode())
            {
            using enum EViewMode;
            case All: 
                append = true;
                break;

            case Alphabetic:
                append = true;
                break;

            case Favorites:
                append = ApplicationsInfo::GetFavoriteByIndex(applicationIndex);
                break;

            case New: 
                append = true;
                break;

            case MostUsed:
                append = true;
                break;

            case Random:
                append = true;
                break;

            case Recent:
                append = true;
                break;

            case Tag:
            {
                FilterSelectableApplicationsByTags(applicationIndex, append);
                break;
            }
        
            default:
                _assert.Fail(M30::Types::ETaskId::ApplicationsTask, "Unknown tag");
                break;
            }

            if (append)
            {
                _selectableApplicationIndices.push_back(applicationIndex);
            }
        }
        ClampSelectedApplicationIndex();
    }

    void ApplicationSelectionStates::ClampSelectedApplicationIndex()
    {
        const uint16_t maxIndex = _selectableApplicationIndices.empty()
            ? 0
            : static_cast<uint16_t>(_selectableApplicationIndices.size() - 1);
        if (GetSelectedApplicationIndex() > maxIndex)
        {
            SetSelectedApplicationIndex(maxIndex);
        }
    }

    void ApplicationSelectionStates::FilterSelectableApplicationsByTags(
        uint16_t applicationIndex, 
        bool& append)
    {
        const uint8_t selectedTagIndex = GetSelectedTagIndex();
        if (static_cast<size_t>(selectedTagIndex) >= _selectableTags.size())
        {
            return;
        }

        const IApplication::ETag selectedTag = _selectableTags[selectedTagIndex];
        for (IApplication::ETag tag : ApplicationsInfo::GetTagsByIndex(applicationIndex))
        {
            if (tag == selectedTag)
            {
                append = true;
                break;
            }
        }
    }

    void ApplicationSelectionStates::SortSelectableApplications()
    {
        switch (GetSelectedViewMode())
        {
        using enum EViewMode;
        // Sort All, Alphabetic (obvious), Favorites and Tag view mode alphabetically.
        case All: // fallthrough
        case Alphabetic: // fallthrough
        case Favorites: // fallthrough
        case Tag: // fallthrough
            std::sort(
                _selectableApplicationIndices.begin(),
                _selectableApplicationIndices.end(),
                [](uint16_t a, uint16_t b)
                {
                    return 
                        ApplicationsInfo::GetNameByIndex(a) <
                        ApplicationsInfo::GetNameByIndex(b);
                }
            );
            break;

        case Recent:
        {
            std::sort(
                _selectableApplicationIndices.begin(),
                _selectableApplicationIndices.end(),
                [](uint16_t a, uint16_t b)
                {
                    return
                        ApplicationsInfo::GetLastStartTimeByIndex(a) >
                        ApplicationsInfo::GetLastStartTimeByIndex(b);
                }
            );
        }
        break;

        case New:
        {
            std::sort(
                _selectableApplicationIndices.begin(),
                _selectableApplicationIndices.end(),
                [](uint16_t a, uint16_t b)
                {
                    return
                        ApplicationsInfo::GetReleaseDateByIndex(a) >
                        ApplicationsInfo::GetReleaseDateByIndex(b);
                }
            );
        }
        break;

        case MostUsed:
        {
            std::sort(
                _selectableApplicationIndices.begin(),
                _selectableApplicationIndices.end(),
                [](uint16_t a, uint16_t b)
                {
                    return 
                        ApplicationsInfo::GetNumberOfStartsByIndex(a) >
                        ApplicationsInfo::GetNumberOfStartsByIndex(b);
                }
            );
        }
        break;

        case Random:
        {
            /// @details S2245: not for security reasons, but for randomizing the order of 
            /// applications.
            std::mt19937 rng{ _randomService.GetNext() }; // NOSONAR S2245

            std::shuffle( // NOSONAR S2245
                _selectableApplicationIndices.begin(),
                _selectableApplicationIndices.end(),
                rng
            );
        }
        break;

        default:
            _assert.Fail(M30::Types::ETaskId::ApplicationsTask, "Unknown tag");
            break;
        }
    }
}
