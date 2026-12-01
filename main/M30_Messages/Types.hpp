#pragma once

#include <cstdint>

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
        I2sTask,
        LedStripsTask,
        PassiveBuzzerTask,
        SevenSegmentsDisplaysTask,
        SpiTask,
    };

    enum class ELogLevel : uint8_t
    {
        Debug = 1 << 0,
        Info = 1 << 1,
        Warning = 1 << 2,
        Error = 1 << 3,
        Critical = 1 << 4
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
        Player2 = 2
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

    enum class EI2sDeviceId : uint8_t
    {
        Microphone = 0,
        Dac = 1
    };

    enum class EPassiveBuzzerId : uint8_t
    {
        SystemPassiveBuzzer = 0
    };

    enum class EI2sSampleId : uint8_t
    {
        None = 0,
        MaxSamples = 50
    };

    enum class EAudioChannel : uint8_t
    {
        Left = 0,
        Right = 1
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
