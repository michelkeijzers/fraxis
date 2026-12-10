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
        I2sTask,
        LedStripsTask,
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
};
