#pragma once

#include "../../DomainModel.hpp"
#include <cstdint>
#include <string>
#include <vector>
#include "../../../M90_Utilities/Dirty/Dirty.hpp"

namespace M50::Spi
{
    class IMicroSdCardDeviceModel;
    class MicroSdCardDeviceModel;
}

namespace M40::Spi
{
    class MicroSdCard : public DomainModel
    {
    public:
        static constexpr size_t MAX_FILE_PATH_LENGTH = 256;
    
        static constexpr size_t MAX_FILE_NAME_LENGTH = 256;
    
        static constexpr size_t MAX_READ_BUFFER_SIZE = 512;

        MicroSdCard(
            M50::IDeviceModel& deviceModel,
            M50::Spi::IMicroSdCardDeviceModel& microSdCardDeviceModel,
            M90::Assert::IAssert& assert,
            M90::Log::ILog& log);
       
        MicroSdCard(
            const MicroSdCard&) = delete;
    
        MicroSdCard& operator=(
            const MicroSdCard&) = delete;
    
        MicroSdCard(
            MicroSdCard&&) = delete;
    
        MicroSdCard& operator=(
            MicroSdCard&&) = delete;
    
        ~MicroSdCard() override = default;

        void Initialize();
        [[nodiscard]] bool IsInitialized() const;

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

        M50::Spi::IMicroSdCardDeviceModel& GetMicroSdCardDeviceModel();

    private:
        bool _isInitialized;

        M90::Dirty::Dirty _dirty;

        M50::Spi::IMicroSdCardDeviceModel& _microSdCardDeviceModel;
    };
}
