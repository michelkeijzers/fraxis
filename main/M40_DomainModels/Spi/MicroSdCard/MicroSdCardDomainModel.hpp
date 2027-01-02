// @file MicroSdCardDomainModel.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../DomainModel.hpp"
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>
#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M50::SpiService
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}

namespace M40::SpiService
{
    class MicroSdCardDomainModel : public DomainModel
    {
    public:
        static constexpr size_t MAX_FILE_PATH_LENGTH = 256;
    
        static constexpr size_t MAX_FILE_NAME_LENGTH = 256;
    
        static constexpr size_t MAX_READ_BUFFER_SIZE = 512;

        MicroSdCardDomainModel(
            M50::IDeviceModel& deviceModel,
            M50::SpiService::IMicroSdCardDeviceModel& microSdCardDeviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);
       
        MicroSdCardDomainModel(
            const MicroSdCardDomainModel&) = delete;
    
        MicroSdCardDomainModel& operator=(
            const MicroSdCardDomainModel&) = delete;
    
        MicroSdCardDomainModel(
            MicroSdCardDomainModel&&) = delete;
    
        MicroSdCardDomainModel& operator=(
            MicroSdCardDomainModel&&) = delete;
    
        ~MicroSdCardDomainModel() override = default;

        void Initialize();
        [[nodiscard]] bool IsInitialized() const;

        /// @brief True when a card is mounted and file access is possible.
        [[nodiscard]] bool IsMounted() const;

        M90::Dirty::Dirty& GetDirty();

        bool OpenFile(
            std::string_view filePath);

        bool CloseFile();

        bool ReadFile(
            uint8_t* buffer,
            size_t length,
            size_t* bytesRead);

        bool WriteFile(
            const uint8_t* buffer,
            size_t length,
            size_t* bytesWritten);

        bool SeekFile(
            size_t offset,
            uint8_t origin);

        size_t GetFileSize();

        bool FileExists(
            std::string_view filePath);

        bool DeleteFile(
            std::string_view filePath);

        bool ListFiles(
            std::vector<std::string>& fileList);

        M50::SpiService::IMicroSdCardDeviceModel& GetMicroSdCardDeviceModel();

    private:
        bool _isInitialized;

        M90::Dirty::Dirty _dirty;

        M50::SpiService::IMicroSdCardDeviceModel& _microSdCardDeviceModel;
    };
}
