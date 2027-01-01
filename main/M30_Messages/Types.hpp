// @file Types.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M40::SevenSegmentsDisplays
{
    class Tm1637DomainModel;
}

namespace M30
{
    class Types
    {
    public:
        enum class ETaskId : uint8_t
        {
            /// @brief Use for non tasks, such as initialization/boot.
            System,
            /// @brief Only use for Windows
            Windows,
            ApplicationsTask,
            DiagnosticsTask,
            I2cTask,
            LedStripsTask,
            PassiveBuzzerTask,
            SevenSegmentsDisplaysTask,
            SpiTask,
            I2sTask,
        };

        enum class ELogLevel : uint8_t
        {
            Debug = 1 << 0,
            Info = 1 << 1,
            Warning = 1 << 2,
            Error = 1 << 3,
            Critical = 1 << 4
        };

        enum class EApplicationState : uint8_t
        {
            Idle,
            Running,
            Paused
        };

        enum class ELedId : uint8_t
        {
            Player1 = 0,
            Player2 = 1,
            PlayPause = 2,
            Select = 3,
            Setup = 4
        };

        enum class EJoystickId : uint8_t
        {
            Player1 = 0,
            Player2 = 1
        };

        enum class EInputId : uint8_t
        {
            Player1JoystickUp = 0,
            Player1JoystickDown = 1,
            Player1JoystickLeft = 2,
            Player1JoystickRight = 3,
            Player1JoystickButton = 4,
            Player2JoystickUp = 5,
            Player2JoystickDown = 6,
            Player2JoystickLeft = 7,
            Player2JoystickRight = 8,
            Player2JoystickButton = 9,
            SystemButton = 10,
            Last
        };

        enum class EJoystickDirection : uint8_t
        {
            Centered = 0,
            Up = 1,
            UpRight = 2,
            Right = 3,
            DownRight = 4,
            Down = 5,
            DownLeft = 6,
            Left = 7,
            UpLeft = 8
        };

        enum class ETm1637Id : uint8_t
        {
            CentralPanel = 0,
            Player1 = 1,
            Player2 = 2,
            Last
        };

        enum class EDateTimeId : uint8_t
        {
            Rtc = 0
        };

        /// @brief Orientation of the led strips.
        /// @details The default is Horizontal.
        enum class ELedStripsOrientation : uint8_t
        {
            Horizontal = 0,
            Vertical = 1
        };

        /// @brief Led panel identifier.
        /// @details The values match the panel indexes in
        /// DeviceSettings::LED_PANELS.
        enum class ELedPanelId : uint8_t
        {
            Strips5x72 = 0,
            MatrixPlayer1 = 1,
            MatrixPlayer2 = 2,
            Last
        };

        enum class EPassiveBuzzerId : uint8_t
        {
            SystemPassiveBuzzer = 0
        };

        // Passive buzzer duty cycle is used as volume control. A square wave is
        // loudest at 50%; above 50% the volume drops again.
        static constexpr uint8_t PASSIVE_BUZZER_DEFAULT_DUTY_CYCLE_PERCENTAGE =
            50;
        static constexpr uint8_t PASSIVE_BUZZER_MAX_DUTY_CYCLE_PERCENTAGE =
            50;

        enum class EI2sDeviceId : uint8_t
        {
            Microphone = 0,
            Dac = 1
        };

        struct DateTimeStamp
        {
            uint16_t year;
            uint8_t month;
            uint8_t day;
            uint8_t hour;
            uint8_t minute;
            uint8_t second;
            uint8_t dayOfWeek; // 1-7 (Sunday = 1)
        };
    };
}
