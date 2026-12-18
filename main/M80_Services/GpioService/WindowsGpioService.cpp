// @file WindowsGpioService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "../../M00_System/DeviceSettings.hpp"
using M00::DeviceSettings;
#include "../../M60_DeviceDrivers/I2c/I2cTaskDeviceDriversDelegate.hpp"
#include "../../M60_DeviceDrivers/SevenSegmentsDisplays/SevenSegmentsDisplaysTaskDeviceDriversDelegate.hpp"
#include "../../M70_WindowsGdi/GdiSimulator.hpp"
#include "../../M90_Utilities/Time/TimeUtilities.hpp"
#include "WindowsGpioService.hpp"
#include "windows.h" // NOSONAR S3806 non portable path

namespace M80::GpioService
{
    WindowsGpioService::WindowsGpioService(
        M90::Assert::IAssert& assert)
    :
        GpioService(assert),
        _lastTimeSentTm1637CentralPanel(0),
        _lastTimeSentTm1637Player1(0),
        _lastTimeSentTm1637Player2(0)
    {
        // No functionality required.
    }

    esp_err_t WindowsGpioService::ConfigAsOutput(
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    esp_err_t WindowsGpioService::ConfigAsInterruptInput(
        uint8_t /* pin */)
    {
        return ESP_OK;
    }

    /// @brief Sends message to Gdi Simulator.
    /// @details To prevent too many post messages to be sent, it will only sent at a maximum 
    /// frequency as the refresh frequency. This will work because it does not matter what exactly 
    /// has been sent by the pins as the GDI simulator always updates the entire control.
    /// The update times will be kept per item (e.g. three different times for the TM1637's.
    esp_err_t WindowsGpioService::SetLevel(
        uint8_t pin,
        bool /* level */)
    {
        M90::Time::TimeUtilities timeUtilities;

        switch (pin)
        {
        case DeviceSettings::PIN_TM1637_CENTRAL_PANEL_DATA:
        {
            std::chrono::microseconds now = timeUtilities.GetCurrentTimeInUs();
            std::chrono::microseconds timeToElapse = timeUtilities.FrequencyToIntervalUs(
                M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate::
                    TM1637_WRITE_DISPLAY_FREQUENCY);
            if (now >= _lastTimeSentTm1637CentralPanel + timeToElapse)
            {
                PostMessage(
                    M70::simulatorContext.hWndMain, 
                    M70::WM_TM1637_CENTRAL_PANEL_UPDATE, 0, 0);
            }
        }
        break;

        case DeviceSettings::PIN_TM1637_PLAYER_1_DATA:
        {
            std::chrono::microseconds now = timeUtilities.GetCurrentTimeInUs();
            std::chrono::microseconds timeToElapse = 
                timeUtilities.FrequencyToIntervalUs(
                    M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate::
                        TM1637_WRITE_DISPLAY_FREQUENCY);
            if (now >= _lastTimeSentTm1637Player1 + timeToElapse)
            {
                PostMessage(
                    M70::simulatorContext.hWndMain, 
                    M70::WM_TM1637_PLAYER1_UPDATE, 0, 0);
            }
        }
        break;

        case DeviceSettings::PIN_TM1637_PLAYER_2_DATA:
        {
            std::chrono::microseconds now = timeUtilities.GetCurrentTimeInUs();
            std::chrono::microseconds timeToElapse = timeUtilities.FrequencyToIntervalUs(
                M60::SevenSegmentsDisplays::SevenSegmentsDisplaysTaskDeviceDriversDelegate::
                    TM1637_WRITE_DISPLAY_FREQUENCY);
            if (now >= _lastTimeSentTm1637Player2 + timeToElapse)
            {
                PostMessage(
                    M70::simulatorContext.hWndMain,
                    M70::WM_TM1637_PLAYER2_UPDATE, 0, 0);
            }
        }
        break;

        default:
            // Ignore others.
            break;
        }
        return ESP_OK;
    }


    esp_err_t WindowsGpioService::InstallIsrServiceWhenNotInstalledYet()
    {
        return ESP_OK;
    }

    esp_err_t WindowsGpioService::AddMcp23017InterruptHandler(
        int /* pin */,
        void (* /* interruptCallbackFunction */)(void*), // NOSONAR S5008: void more meaningful name
        void* /* arg */) // NOSONAR: S5008: void *
    {
        return ESP_OK;
    }

    void WindowsGpioService::DelayUs(
        uint32_t /* us */)
    {
        // Ignore us delay.
    }
}
