// @file IMicroSdCardDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace M50::SpiService
{
    class IMicroSdCardDeviceModel
    {
    public:
        virtual ~IMicroSdCardDeviceModel() = default;

        /// @brief True when the card is mounted and ready for file access.
        [[nodiscard]] virtual bool IsMounted() const = 0;

        /// @brief Marks the card as mounted or unavailable.
        virtual void SetMounted(
            bool mounted)
        {
            (void)mounted;
        }

        [[nodiscard]] virtual uint8_t GetSpiPort() const = 0;

        virtual void SetSpiPort(
            uint8_t spiPort) = 0;

        [[nodiscard]] virtual uint8_t GetCsPin() const = 0;

        virtual void SetCsPin(
            uint8_t csPin) = 0;

        [[nodiscard]] virtual uint8_t GetMosiPin() const = 0;

        virtual void SetMosiPin(
            uint8_t mosiPin) = 0;

        [[nodiscard]] virtual uint8_t GetMisoPin() const = 0;

        virtual void SetMisoPin(
            uint8_t misoPin) = 0;

        [[nodiscard]] virtual uint8_t GetSclkPin() const = 0;

        virtual void SetSclkPin(
            uint8_t sclkPin) = 0;

        [[nodiscard]] virtual uint32_t GetFrequency() const = 0;

        virtual void SetFrequency(
            uint32_t frequency) = 0;

        virtual bool OpenFile(
            std::string_view filePath) = 0;

        virtual bool CloseFile() = 0;

        virtual bool ReadFile(
            uint8_t* buffer,
            size_t length,
            size_t* bytesRead) = 0;

        virtual bool WriteFile(
            const uint8_t* buffer,
            size_t length,
            size_t* bytesWritten) = 0;

        virtual bool SeekFile(
            size_t offset,
            uint8_t origin) = 0;

        virtual size_t GetFileSize() = 0;

        [[nodiscard]] virtual bool FileExists(
            std::string_view filePath) = 0;

        virtual bool DeleteFile(
            std::string_view filePath) = 0;

        virtual bool ListFiles(
            std::vector<std::string>& fileList) = 0;
    };
}
