// @file MicroSdCardDeviceModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "IMicroSdCardDeviceModel.hpp"
#include "../../../M60_DeviceDrivers/Spi/MicroSdCard/MicroSdCardDeviceDriver.hpp"
#include "../../DeviceModel.hpp"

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

        void Initialize() override;

        [[nodiscard]] uint8_t GetSpiPort() const override;

        void SetSpiPort(
            uint8_t spiPort) override;

        [[nodiscard]] uint8_t GetCsPin() const override;

        void SetCsPin(
            uint8_t csPin) override;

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
        uint8_t _spiPort;

        uint8_t _csPin;

        std::string _currentFilePath;

        bool _isFileOpen;
    };
}
