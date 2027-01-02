// @file MicroSdCardDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IMicroSdCardDeviceModel.hpp"
#include "../../DeviceModel.hpp"
#include <cstdint>
#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
    class ILog;
}

namespace M90::String
{
    class IStringUtilities;
}

namespace M50::SpiService
{
    class MicroSdCardDeviceModel : public DeviceModel, public IMicroSdCardDeviceModel
    {
    public:
        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        MicroSdCardDeviceModel(
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log,
            M90::String::IStringUtilities& stringUtilities);

        MicroSdCardDeviceModel(
            const MicroSdCardDeviceModel&) = delete;

        MicroSdCardDeviceModel& operator=(
            const MicroSdCardDeviceModel&) = delete;

        MicroSdCardDeviceModel(
            MicroSdCardDeviceModel&&) = delete;

        MicroSdCardDeviceModel& operator=(
            MicroSdCardDeviceModel&&) = delete;

        // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
        ~MicroSdCardDeviceModel() override;

        /// @brief Mounts the card (ESP) or creates the storage folder (host),
        /// then configures the file system.
        void Initialize() override;

        [[nodiscard]] bool IsMounted() const override;

        void SetMounted(
            bool mounted) override;

        [[nodiscard]] uint8_t GetSpiPort() const override;

        void SetSpiPort(
            uint8_t spiPort) override;

        [[nodiscard]] uint8_t GetCsPin() const override;

        void SetCsPin(
            uint8_t csPin) override;

        [[nodiscard]] uint8_t GetMosiPin() const override;

        void SetMosiPin(
            uint8_t mosiPin) override;

        [[nodiscard]] uint8_t GetMisoPin() const override;

        void SetMisoPin(
            uint8_t misoPin) override;

        [[nodiscard]] uint8_t GetSclkPin() const override;

        void SetSclkPin(
            uint8_t sclkPin) override;

        [[nodiscard]] uint32_t GetFrequency() const override;

        void SetFrequency(
            uint32_t frequency) override;

        /// @brief Overrides the root folder used to map logical paths.
        /// @details Must be called before Initialize.
        void SetRootPath(
            std::string_view rootPath);

        bool OpenFile(
            std::string_view filePath) override;

        bool CloseFile() override;

        bool ReadFile(
            uint8_t* buffer,
            size_t length,
            size_t* bytesRead) override;

        bool WriteFile(
            const uint8_t* buffer,
            size_t length,
            size_t* bytesWritten) override;

        bool SeekFile(
            size_t offset,
            uint8_t origin) override;

        size_t GetFileSize() override;

        [[nodiscard]] bool FileExists(
            std::string_view filePath) override;

        bool DeleteFile(
            std::string_view filePath) override;

        bool ListFiles(
            std::vector<std::string>& fileList) override;

    private:
        [[nodiscard]] std::string GetFullPath(
            std::string_view filePath) const;

        bool MountCard();

        bool CreateAppsFolder() const;

        uint8_t _spiPort;

        uint8_t _csPin;

        uint8_t _mosiPin;

        uint8_t _misoPin;

        uint8_t _sclkPin;

        uint32_t _frequency;

        std::string _rootPath;

        std::string _currentFilePath;

        std::FILE* _file;

        bool _isFileOpen;

        bool _isMounted;
    };
}
