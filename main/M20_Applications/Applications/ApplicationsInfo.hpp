// @file ApplicationsInfo.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Application.hpp"
#include "IApplication.hpp"

namespace M90::Assert
{
    class IAssert;
}

namespace M20::Nvs
{
    class NvsApplicationsInfo;
}

namespace M20::Applications
{
    // TODO: DO NOT MAKE static
    class ApplicationsInfo
    {
    public:
        static constexpr uint8_t NUMBER_OF_APPLICATIONS = 3;

        struct ApplicationsInfoStruct
        {
            EApplicationId id = EApplicationId::Count;
            const char *name = "";
            IApplication::EType type = IApplication::EType::Last;
            std::span<const IApplication::ETag> tags = {};
            uint32_t releaseDate = 0; // TODO: Replace by DS3231 date/time
        };

        static void SetAssert(M90::Assert::IAssert& assert);

        static void
        SetNvsApplicationsInfo(M20::Nvs::NvsApplicationsInfo& applicationsInfo);

        static uint16_t GetNumberOfApplications();

        static EApplicationId GetIdByIndex(uint16_t applicationIndex);

        static uint16_t GetIndexById(EApplicationId applicationId);

        static std::string_view GetNameByIndex(uint16_t applicationIndex);

        static std::string_view GetNameById(EApplicationId applicationId);

        static Application::EType GetTypeByIndex(uint16_t applicationIndex);

        static Application::EType GetTypeById(EApplicationId applicationId);

        static std::span<const Application::ETag>
        GetTagsByIndex(uint16_t applicationIndex);

        static std::span<const Application::ETag>
        GetTagsById(EApplicationId applicationId);

        static bool GetFavoriteByIndex(uint16_t applicationIndex);

        static bool GetFavoriteById(EApplicationId applicationId);

        static uint32_t GetReleaseDateByIndex(uint16_t applicationIndex);

        static uint32_t GetReleaseDateById(EApplicationId applicationId);

        static uint16_t GetNumberOfStartsByIndex(uint16_t applicationIndex);

        static uint16_t GetNumberOfStartsById(EApplicationId applicationId);

        static uint32_t GetLastStartTimeByIndex(uint16_t applicationIndex);

        static uint32_t GetLastStartTimeById(EApplicationId applicationId);

    private:
        ApplicationsInfo(); // not used

        static M90::Assert::IAssert *_assert;

        static const std::array<ApplicationsInfoStruct, NUMBER_OF_APPLICATIONS>
            _applicationsInfo;

        static M20::Nvs::NvsApplicationsInfo *_nvsApplicationsInfo;
    };
} // namespace M20::Applications
