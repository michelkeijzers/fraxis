// @file TestDoubles.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only
//
// Shared test doubles and fixture for the M27 menu unit tests.

#pragma once

#include "../../../main/M20_Applications/ApplicationCommandsResolver.hpp"
#include "../../../main/M20_Applications/IApplicationCommands.hpp"
#include "../../../main/M20_Applications/Applications/ApplicationsInfo.hpp"
#include "../../../main/M20_Applications/Nvs/INvsMenu.hpp"
#include "../../../main/M20_Applications/Nvs/NvsApplicationsInfo.hpp"
#include "../../../main/M27_Menu/States/States.hpp"
#include "../../../main/M80_Services/NvsService/INvsService.hpp"
#include "../../../main/M80_Services/RandomService/RandomService.hpp"
#include "../../../main/M90_Utilities/Math/MathUtilities.hpp"
#include "../../../main/M90_Utilities/Time/ITimeUtilities.hpp"
#include "../M90_Utilities/TestDoubles.hpp"

#include <chrono>
#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace M27::MenuTests
{
    class TestNvsMenu final : public M20::Nvs::INvsMenu
    {
    public:
        [[nodiscard]] uint16_t GetLastSelectedApplicationIndex() const override
        {
            return lastSelectedApplicationIndex;
        }

        void SetLastSelectedApplicationIndex(
            uint16_t value) override
        {
            lastSelectedApplicationIndex = value;
        }

        [[nodiscard]] uint8_t GetLastSelectedViewModeIndex() const override
        {
            return lastSelectedViewModeIndex;
        }

        void SetLastSelectedViewModeIndex(
            uint8_t value) override
        {
            lastSelectedViewModeIndex = value;
        }

        [[nodiscard]] uint8_t GetLastSelectedApplicationTypeIndex() const override
        {
            return lastSelectedApplicationTypeIndex;
        }

        void SetLastSelectedApplicationTypeIndex(
            uint8_t value) override
        {
            lastSelectedApplicationTypeIndex = value;
        }

        [[nodiscard]] uint8_t GetLastSelectedTagIndex() const override
        {
            return lastSelectedTagIndex;
        }

        void SetLastSelectedTagIndex(
            uint8_t value) override
        {
            lastSelectedTagIndex = value;
        }

        uint16_t lastSelectedApplicationIndex = 0;
        uint8_t lastSelectedViewModeIndex = 0;
        uint8_t lastSelectedApplicationTypeIndex = 0;
        uint8_t lastSelectedTagIndex = 0;
    };

    class TestApplicationCommands final : public M20::IApplicationCommands
    {
    public:
        M20::Applications::Application* GetActiveApplication() override
        {
            return activeApplication;
        }

        [[nodiscard]] bool IsPaused() const override
        {
            return paused;
        }

        void StartApplication(
            M20::Applications::EApplicationId applicationId) override
        {
            ++startApplicationCalls;
            lastStartedApplicationId = applicationId;
        }

        void PauseApplication() override
        {
            ++pauseApplicationCalls;
        }

        void ResumeApplication() override
        {
            ++resumeApplicationCalls;
        }

        void StopApplication(
            M20::Applications::EApplicationId applicationId) override
        {
            ++stopApplicationCalls;
            lastStoppedApplicationId = applicationId;
        }

        void SyncNvsSettings() override
        {
            ++syncNvsSettingsCalls;
        }

        void SyncNvsApplicationsInfo() override
        {
            ++syncNvsApplicationsInfoCalls;
        }

        M20::Applications::Application* activeApplication = nullptr;
        bool paused = false;
        int startApplicationCalls = 0;
        int pauseApplicationCalls = 0;
        int resumeApplicationCalls = 0;
        int stopApplicationCalls = 0;
        int syncNvsSettingsCalls = 0;
        int syncNvsApplicationsInfoCalls = 0;
        M20::Applications::EApplicationId lastStartedApplicationId =
            M20::Applications::EApplicationId::Menu;
        M20::Applications::EApplicationId lastStoppedApplicationId =
            M20::Applications::EApplicationId::Menu;
    };

    class TestTimeUtilities final : public M90::Time::ITimeUtilities
    {
    public:
        [[nodiscard]] std::chrono::microseconds GetCurrentTimeInUs() const override
        {
            return currentTime;
        }

        [[nodiscard]] std::chrono::microseconds GetUsBetween(
            std::chrono::microseconds fromUs,
            std::chrono::microseconds toUs) const override
        {
            return toUs - fromUs;
        }

        [[nodiscard]] std::chrono::microseconds GetUsSince(
            std::chrono::microseconds startUs) const override
        {
            return currentTime - startUs;
        }

        [[nodiscard]] std::chrono::microseconds FrequencyToIntervalUs(
            uint32_t frequencyInHz) const override
        {
            return std::chrono::microseconds(1'000'000 / frequencyInHz);
        }

        void Advance(
            std::chrono::microseconds duration)
        {
            currentTime += duration;
        }

        std::chrono::microseconds currentTime{ 0 };
    };

    class TestRandomService final : public M80::RandomService::RandomService
    {
    public:
        explicit TestRandomService(M90::Assert::IAssert& assertion)
        : RandomService(assertion)
        {
        }

        uint32_t GetRandom() override
        {
            return randomValue;
        }

        uint32_t randomValue = 0;
    };

    class TestNvsService final : public M80::NvsService::INvsService
    {
    public:
        esp_err_t Initialize() override
        {
            return ESP_OK;
        }

        void SetPartition(std::string_view) override
        {
        }

        void SetNamespace(std::string_view) override
        {
        }

        esp_err_t ReadString(std::string_view, std::string&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteString(std::string_view, std::string_view) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint8(std::string_view, uint8_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint8(std::string_view, uint8_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint16(std::string_view, uint16_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint16(std::string_view, uint16_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadUint32(std::string_view, uint32_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteUint32(std::string_view, uint32_t) override
        {
            return ESP_OK;
        }

        esp_err_t ReadBlob(
            std::string_view,
            uint8_t*,
            size_t&) override
        {
            return ESP_OK;
        }

        esp_err_t WriteBlob(
            std::string_view,
            const uint8_t*,
            size_t) override
        {
            return ESP_OK;
        }

        esp_err_t EraseKey(std::string_view) override
        {
            return ESP_OK;
        }

        esp_err_t EraseNamespace() override
        {
            return ESP_OK;
        }

        esp_err_t Close() override
        {
            return ESP_OK;
        }

        esp_err_t CommitAndClose() override
        {
            return ESP_OK;
        }
    };

    class CommandsFixture
    {
    public:
        M90::UnitTests::TestAssert assertion;
        TestApplicationCommands commands;
        TestTimeUtilities time;
        M20::ApplicationCommandsResolver resolver =
            [this]() -> M20::IApplicationCommands& { return commands; };
    };

    class StatesFixture
    {
    public:
        StatesFixture()
        {
            M20::Applications::ApplicationsInfo::SetAssert(assertion);
            M20::Applications::ApplicationsInfo::SetNvsApplicationsInfo(
                applicationsInfo);
        }

        void GoToTypeSelection()
        {
            states.OnJoystickUp();
        }

        void GoToViewModeSelection()
        {
            states.OnJoystickButtonPressed();
        }

        void GoToApplicationSelection()
        {
            states.OnJoystickButtonPressed();
        }

        void GoToApplicationModes()
        {
            states.OnJoystickUp();
            states.OnJoystickButtonPressed();
            states.OnJoystickButtonPressed();
            states.OnJoystickButtonPressed();
        }

        M90::UnitTests::TestAssert assertion;
        TestNvsMenu nvsMenu;
        TestApplicationCommands commands;
        TestTimeUtilities time;
        M90::Math::MathUtilities mathUtilities;
        TestRandomService randomService{ assertion };
        TestNvsService nvsService;
        M20::Nvs::NvsApplicationsInfo applicationsInfo{ nvsService, assertion };
        M20::ApplicationCommandsResolver resolver =
            [this]() -> M20::IApplicationCommands& { return commands; };
        M27::States::States states{
            resolver, nvsMenu, randomService, assertion, mathUtilities, time };
    };
}
