// @file MicroSdCardDeviceModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#if defined(_MSC_VER) && !defined(_CRT_SECURE_NO_WARNINGS)
#define _CRT_SECURE_NO_WARNINGS
#endif

#include "MicroSdCardDeviceModel.hpp"
#include "../../../M30_Messages/Types.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"

#ifdef ESP_PLATFORM
#include "driver/sdspi_host.h"
#include "driver/spi_common.h"
#include "esp_vfs_fat.h"
#include "sdmmc_cmd.h"
#include <sys/stat.h>
#else
#include <filesystem>
#include <system_error>
#endif

#include <algorithm>
#include <cstdio>

namespace M50::SpiService
{
    namespace
    {
        constexpr uint8_t FILE_SEEK_SET = 0;
        constexpr uint8_t FILE_SEEK_CUR = 1;
        constexpr uint8_t FILE_SEEK_END = 2;
    }

    MicroSdCardDeviceModel::MicroSdCardDeviceModel(
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log,
        M90::String::IStringUtilities& stringUtilities)
    :
        M50::DeviceModel(assert, log, stringUtilities),
        _spiPort(0),
        _csPin(0),
        _mosiPin(0),
        _misoPin(0),
        _sclkPin(0),
        _frequency(0),
#ifdef ESP_PLATFORM
        _rootPath("/sdcard"),
#else
        _rootPath("sdcard"),
#endif
        _currentFilePath(),
        _file(nullptr),
        _isFileOpen(false),
        _isMounted(false)
    {
        // No functionality required
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    MicroSdCardDeviceModel::~MicroSdCardDeviceModel()
    {
        if (_file != nullptr)
        {
            std::fclose(_file);
            _file = nullptr;
        }
    }

    void MicroSdCardDeviceModel::Initialize()
    {
        if (_file != nullptr)
        {
            std::fclose(_file);
            _file = nullptr;
        }
        _isFileOpen = false;
        _currentFilePath.clear();

        _isMounted = MountCard();
        MarkInitialized();
    }

    bool MicroSdCardDeviceModel::IsMounted() const
    {
        return _isMounted;
    }

    bool MicroSdCardDeviceModel::MountCard()
    {
#ifdef ESP_PLATFORM
        spi_bus_config_t busConfig{};
        busConfig.mosi_io_num = _mosiPin;
        busConfig.miso_io_num = _misoPin;
        busConfig.sclk_io_num = _sclkPin;
        busConfig.quadwp_io_num = -1;
        busConfig.quadhd_io_num = -1;
        busConfig.max_transfer_sz = 4000;

        // The SD-SPI driver is the owner of the SPI bus for the card.
        const esp_err_t busResult = spi_bus_initialize(
            static_cast<spi_host_device_t>(_spiPort), &busConfig, SPI_DMA_CH_AUTO);
        // The bus may already be initialized; the mount result decides below.
        (void)busResult;

        sdmmc_host_t host = SDSPI_HOST_DEFAULT();
        host.slot = static_cast<int>(_spiPort);
        if (_frequency > 0U)
        {
            host.max_freq_khz = static_cast<int>(_frequency / 1000U);
        }

        sdspi_device_config_t slotConfig = SDSPI_DEVICE_CONFIG_DEFAULT();
        slotConfig.host_id = static_cast<spi_host_device_t>(_spiPort);
        slotConfig.gpio_cs = static_cast<gpio_num_t>(_csPin);

        esp_vfs_fat_sdmmc_mount_config_t mountConfig{};
        mountConfig.format_if_mount_failed = false;
        mountConfig.max_files = 4;
        mountConfig.allocation_unit_size = 16U * 1024U;

        sdmmc_card_t* card = nullptr;
        const esp_err_t result = esp_vfs_fat_sdspi_mount(
            _rootPath.c_str(), &host, &slotConfig, &mountConfig, &card);
        if (result != ESP_OK)
        {
            return false;
        }
        return CreateAppsFolder();
#else
        std::error_code error;
        std::filesystem::create_directories(_rootPath, error);
        if (error)
        {
            return false;
        }
        return CreateAppsFolder();
#endif
    }

    bool MicroSdCardDeviceModel::CreateAppsFolder() const
    {
        const std::string appsPath = _rootPath + "/apps";
#ifdef ESP_PLATFORM
        struct stat info{};
        if (stat(appsPath.c_str(), &info) == 0)
        {
            return true;
        }
        return mkdir(appsPath.c_str(), static_cast<mode_t>(0777)) == 0;
#else
        std::error_code error;
        std::filesystem::create_directories(appsPath, error);
        return !error;
#endif
    }

    uint8_t MicroSdCardDeviceModel::GetSpiPort() const
    {
        return _spiPort;
    }

    void MicroSdCardDeviceModel::SetSpiPort(
        uint8_t spiPort)
    {
        _spiPort = spiPort;
    }

    uint8_t MicroSdCardDeviceModel::GetCsPin() const
    {
        return _csPin;
    }

    void MicroSdCardDeviceModel::SetCsPin(
        uint8_t csPin)
    {
        _csPin = csPin;
    }

    uint8_t MicroSdCardDeviceModel::GetMosiPin() const
    {
        return _mosiPin;
    }

    void MicroSdCardDeviceModel::SetMosiPin(
        uint8_t mosiPin)
    {
        _mosiPin = mosiPin;
    }

    uint8_t MicroSdCardDeviceModel::GetMisoPin() const
    {
        return _misoPin;
    }

    void MicroSdCardDeviceModel::SetMisoPin(
        uint8_t misoPin)
    {
        _misoPin = misoPin;
    }

    uint8_t MicroSdCardDeviceModel::GetSclkPin() const
    {
        return _sclkPin;
    }

    void MicroSdCardDeviceModel::SetSclkPin(
        uint8_t sclkPin)
    {
        _sclkPin = sclkPin;
    }

    uint32_t MicroSdCardDeviceModel::GetFrequency() const
    {
        return _frequency;
    }

    void MicroSdCardDeviceModel::SetFrequency(
        uint32_t frequency)
    {
        _frequency = frequency;
    }

    void MicroSdCardDeviceModel::SetRootPath(
        std::string_view rootPath)
    {
        _rootPath = std::string(rootPath);
        while ((_rootPath.size() > 1U) && (_rootPath.back() == '/'))
        {
            _rootPath.pop_back();
        }
    }

    std::string MicroSdCardDeviceModel::GetFullPath(
        std::string_view filePath) const
    {
        std::string fullPath = _rootPath;
        if (filePath.empty() || (filePath[0] != '/'))
        {
            fullPath.push_back('/');
        }
        fullPath.append(filePath);
        return fullPath;
    }

    bool MicroSdCardDeviceModel::OpenFile(
        std::string_view filePath)
    {
        GetAssert().IsTrue(M30::Types::ETaskId::SpiTask, IsInitialized());
        if (!_isMounted || filePath.empty())
        {
            return false;
        }

        if (_file != nullptr)
        {
            std::fclose(_file);
            _file = nullptr;
        }

        const std::string fullPath = GetFullPath(filePath);
        _file = std::fopen(fullPath.c_str(), "r+b");
        if (_file == nullptr)
        {
            // Create the file when it does not exist yet.
            _file = std::fopen(fullPath.c_str(), "w+b");
        }
        if (_file == nullptr)
        {
            return false;
        }

        _currentFilePath = std::string(filePath);
        _isFileOpen = true;
        return true;
    }

    bool MicroSdCardDeviceModel::CloseFile()
    {
        GetAssert().IsTrue(M30::Types::ETaskId::SpiTask, IsInitialized());
        if (_file != nullptr)
        {
            std::fclose(_file);
            _file = nullptr;
        }
        _isFileOpen = false;
        _currentFilePath.clear();
        return true;
    }

    bool MicroSdCardDeviceModel::ReadFile( // NOSONAR S5817: const
        uint8_t* buffer,
        size_t length,
        size_t* bytesRead)
    {
        if (bytesRead != nullptr)
        {
            *bytesRead = 0;
        }
        if (!_isFileOpen || (_file == nullptr))
        {
            return false;
        }
        if (length == 0U)
        {
            return true;
        }
        if (buffer == nullptr)
        {
            return false;
        }

        const size_t read = std::fread(buffer, 1, length, _file);
        if (bytesRead != nullptr)
        {
            *bytesRead = read;
        }
        return std::ferror(_file) == 0;
    }

    bool MicroSdCardDeviceModel::WriteFile( // NOSONAR S5817: const
        const uint8_t* buffer,
        size_t length,
        size_t* bytesWritten)
    {
        if (bytesWritten != nullptr)
        {
            *bytesWritten = 0;
        }
        if (!_isFileOpen || (_file == nullptr))
        {
            return false;
        }
        if (length == 0U)
        {
            return true;
        }
        if (buffer == nullptr)
        {
            return false;
        }

        const size_t written = std::fwrite(buffer, 1, length, _file);
        if (bytesWritten != nullptr)
        {
            *bytesWritten = written;
        }
        return (std::ferror(_file) == 0) && (written == length);
    }

    bool MicroSdCardDeviceModel::SeekFile( // NOSONAR S5817: const
        size_t offset,
        uint8_t origin)
    {
        if (!_isFileOpen || (_file == nullptr))
        {
            return false;
        }

        int whence = SEEK_SET;
        switch (origin)
        {
        case FILE_SEEK_SET:
            whence = SEEK_SET;
            break;

        case FILE_SEEK_CUR:
            whence = SEEK_CUR;
            break;

        case FILE_SEEK_END:
            whence = SEEK_END;
            break;

        default:
            return false;
        }

        return std::fseek(_file, static_cast<long>(offset), whence) == 0;
    }

    size_t MicroSdCardDeviceModel::GetFileSize() // NOSONAR S5817: const
    {
        if (!_isFileOpen || (_file == nullptr))
        {
            return 0;
        }

        const long currentPosition = std::ftell(_file);
        if ((std::fseek(_file, 0, SEEK_END) != 0) || (currentPosition < 0))
        {
            return 0;
        }
        const long size = std::ftell(_file);
        (void)std::fseek(_file, currentPosition, SEEK_SET);
        if (size < 0)
        {
            return 0;
        }
        return static_cast<size_t>(size);
    }

    bool MicroSdCardDeviceModel::FileExists( // NOSONAR S5817: const
        std::string_view filePath)
    {
        if (!_isMounted || filePath.empty())
        {
            return false;
        }

        const std::string fullPath = GetFullPath(filePath);
        std::FILE* file = std::fopen(fullPath.c_str(), "rb");
        if (file == nullptr)
        {
            return false;
        }
        std::fclose(file);
        return true;
    }

    bool MicroSdCardDeviceModel::DeleteFile( // NOSONAR S5817: const
        std::string_view filePath)
    {
        if (!_isMounted || filePath.empty())
        {
            return false;
        }

        const std::string fullPath = GetFullPath(filePath);
        return std::remove(fullPath.c_str()) == 0;
    }

    bool MicroSdCardDeviceModel::ListFiles( // NOSONAR S5817: const
        std::vector<std::string>& fileList)
    {
        fileList.clear();
        return true;
    }
}
