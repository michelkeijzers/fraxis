// @file ApplicationsInfo.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "ApplicationsInfo.hpp"
#include "../../M21_Games/Pong/Pong.hpp"
#include "../../M22_Demos/ColorPatterns/ColorPatterns.hpp"
#include "../../M24_Utilities/AutoRun/AutoRun.hpp"
#include "../../M27_Menu/MenuApplication.hpp"
#include "../../M30_Messages/Types.hpp"
#include "../../M90_Utilities/Assert/Assert.hpp"
#include "../Nvs/NvsApplicationsInfo.hpp"
#include "IApplication.hpp"
#include <array>

namespace M20::Applications
{
    M20::Nvs::NvsApplicationsInfo *ApplicationsInfo::_nvsApplicationsInfo =
        nullptr;

    M90::Assert::IAssert *ApplicationsInfo::_assert = nullptr;

    static constexpr std::array<IApplication::ETag, 8> PongTags{
        IApplication::ETag::Arcade, IApplication::ETag::Interactive,
        IApplication::ETag::TimeBased, IApplication::ETag::TwoPlayers,
        IApplication::ETag::DualMatrix, IApplication::ETag::Ball,
        IApplication::ETag::Bounce, IApplication::ETag::Famous};

    static constexpr std::array<IApplication::ETag, 2> AutoRunTags{
        IApplication::ETag::LedStrips, IApplication::ETag::Continuous};

    static constexpr std::array<IApplication::ETag, 3> ColorPatternsTags{
        IApplication::ETag::LedStrips,
        IApplication::ETag::Displays,
        IApplication::ETag::Interactive};

    /* static */ const std::array<
        ApplicationsInfo::ApplicationsInfoStruct, ApplicationsInfo::NUMBER_OF_APPLICATIONS>
        ApplicationsInfo::_applicationsInfo{
        {
            {
                EApplicationId::Menu,
                "Menu",
                IApplication::EType::Menu,
                {},
                 23424 // TODO: Replace by DS3231 date/time, e.g. Jan 1, 2026
            },
            {
                EApplicationId::Pong, "Pong", IApplication::EType::Game,
                std::span<const IApplication::ETag>{PongTags},
                 23111 // TODO: Replace by DS3231 date/time, e.g. Feb 1, 2026
            },
            {
                EApplicationId::AutoRun, "AutoRun",
                IApplication::EType::Utility,
                std::span<const IApplication::ETag>{AutoRunTags},
                13424 // TODO: Replace by DS3231 date/time, e.g. Jan 1, 2025
            },
            {
                EApplicationId::ColorPatterns, "Color Patterns",
                IApplication::EType::Demo,
                std::span<const IApplication::ETag>{ColorPatternsTags},
                10127 // TODO: Replace by DS3231 date/time, e.g. Jan 1, 2027
            }
        }
    };

    /* static */ void ApplicationsInfo::SetAssert(M90::Assert::IAssert& assert)
    {
        _assert = &assert;
    }

    /* static */ void ApplicationsInfo::SetNvsApplicationsInfo(
        M20::Nvs::NvsApplicationsInfo& applicationsInfo)
    {
        _nvsApplicationsInfo = &applicationsInfo;
    }

    /* static */ uint16_t ApplicationsInfo::GetNumberOfApplications()
    {
        return static_cast<uint16_t>(_applicationsInfo.size());
    }

    /* static */ EApplicationId
    ApplicationsInfo::GetIdByIndex(uint16_t applicationIndex)
    {
        return _applicationsInfo[applicationIndex].id;
    }

    /* static */ uint16_t ApplicationsInfo::GetIndexById(EApplicationId id)
    {
        for (uint16_t applicationIndex = 0;
            applicationIndex < ApplicationsInfo::GetNumberOfApplications();
            applicationIndex++)
        {
            if (_applicationsInfo[applicationIndex].id == id)
            {
                return applicationIndex;
            }
        }

        _assert->Fail(M30::Types::ETaskId::ApplicationsTask, "Illegal id");
        return 0;
    }

    /* static */ std::string_view
    ApplicationsInfo::GetNameByIndex(uint16_t applicationIndex)
    {
        return _applicationsInfo[applicationIndex].name;
    }

    /* static */ std::string_view
    ApplicationsInfo::GetNameById(EApplicationId id)
    {
        return _applicationsInfo[GetIndexById(id)].name;
    }

    /* static */ Application::EType
    ApplicationsInfo::GetTypeByIndex(uint16_t applicationIndex)
    {
        return _applicationsInfo[applicationIndex].type;
    }

    /* static */ Application::EType
    ApplicationsInfo::GetTypeById(EApplicationId id)
    {
        return _applicationsInfo[GetIndexById(id)].type;
    }

    /* static */ std::span<const Application::ETag>
    ApplicationsInfo::GetTagsByIndex(uint16_t applicationIndex)
    {
        return _applicationsInfo[applicationIndex].tags;
    }

    /* static */ std::span<const Application::ETag>
    ApplicationsInfo::GetTagsById(EApplicationId id)
    {
        return _applicationsInfo[GetIndexById(id)].tags;
    }

    /* static */ bool
    ApplicationsInfo::GetFavoriteByIndex(uint16_t applicationIndex)
    {

        return _nvsApplicationsInfo->GetFavorite(applicationIndex);
    }

    /* static */ bool
    ApplicationsInfo::GetFavoriteById(EApplicationId applicationId)
    {
        return _nvsApplicationsInfo->GetFavorite(
            GetIndexById(applicationId));
    }

    /* static */ uint32_t
    ApplicationsInfo::GetReleaseDateByIndex( // TODO: return DS3231 type
        uint16_t applicationIndex)
    {
        return _applicationsInfo[applicationIndex].releaseDate;
    }

    /* static */ uint32_t
    ApplicationsInfo::GetReleaseDateById( // TODO: return DS3231 type
        EApplicationId applicationId)
    {
        return _applicationsInfo[GetIndexById(applicationId)].releaseDate;
    }

    /* static */ uint16_t
    ApplicationsInfo::GetNumberOfStartsByIndex(uint16_t applicationIndex)
    {
        return _nvsApplicationsInfo->GetNumberOfTimesStarted(applicationIndex);
    }

    /* static */ uint16_t
    ApplicationsInfo::GetNumberOfStartsById(EApplicationId applicationId)
    {
        return _nvsApplicationsInfo->GetNumberOfTimesStarted(
            GetIndexById(applicationId));
    }

    /* static */ uint32_t
    ApplicationsInfo::GetLastStartTimeByIndex(uint16_t applicationIndex)
    {
        return _nvsApplicationsInfo->GetLastStartTime(applicationIndex);
    }

    /* static */ uint32_t
    ApplicationsInfo::GetLastStartTimeById(EApplicationId applicationId)
    {
        return _nvsApplicationsInfo->GetLastStartTime(
            GetIndexById(applicationId));
    }
} // namespace M20::Applications
