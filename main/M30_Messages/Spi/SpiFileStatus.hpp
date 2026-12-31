// @file SpiFileStatus.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>

namespace M30::Spi
{
    /// @brief Result of a micro SD card file operation.
    enum class EFileStatus : uint8_t
    {
        Ok = 0,
        Busy,
        FileAlreadyOpen,
        NoFileOpened,
        InvalidFileName,
        InvalidParameter,
        FileNotFound,
        CannotCreateFile,
        AccessError,
        ReadError,
        WriteError,
        DiskFull,
        CrcError,
        NoCard
    };

    static constexpr uint16_t MAX_FILE_PATH_LENGTH = 32;
}
