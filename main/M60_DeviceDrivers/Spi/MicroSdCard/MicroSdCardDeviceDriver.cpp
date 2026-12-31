// @file MicroSdCardDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MicroSdCardDeviceDriver.hpp"
#include "../../../M50_DeviceModels/Spi/MicroSdCard/IMicroSdCardDeviceModel.hpp"
#include "../../../M90_Utilities/Assert/IAssert.hpp"

namespace M60::SpiService
{
    MicroSdCardDeviceDriver::MicroSdCardDeviceDriver(
        M50::IDeviceModel& deviceModel,
        M50::SpiService::IMicroSdCardDeviceModel& microSdCardDeviceModel,
        ISpiDeviceDriver& spiDeviceDriver,
        M90::Assert::IAssert& assert,
        M90::String::IStringUtilities& stringUtilities)
    :
        DeviceDriver(deviceModel,assert, stringUtilities),
        _microSdCardDeviceModel(microSdCardDeviceModel),
        _spiDeviceDriver(spiDeviceDriver)
    {
        // No actions required.
    }

    // Do not make =default in .hpp file because of unique_ptr needing complete (sub) types.
    MicroSdCardDeviceDriver::~MicroSdCardDeviceDriver() = default;

    void MicroSdCardDeviceDriver::Initialize()
    {
        MarkInitialized();
    }

    bool MicroSdCardDeviceDriver::OpenFile( // NOSONAR S5817: const
        std::string_view filePath)
    {
        return _microSdCardDeviceModel.OpenFile(filePath);
    }

    bool MicroSdCardDeviceDriver::CloseFile() // NOSONAR S5817: const
    {
        return _microSdCardDeviceModel.CloseFile();
    }

    bool MicroSdCardDeviceDriver::ReadFile( // NOSONAR S5817: const
        uint8_t* buffer,
        size_t length,
        size_t* bytesRead)
    {
        return _microSdCardDeviceModel.ReadFile(buffer, length, bytesRead);
    }

    bool MicroSdCardDeviceDriver::WriteFile( // NOSONAR const TODO
        const uint8_t* buffer,
        size_t length,
        size_t* bytesWritten)
    {
        return _microSdCardDeviceModel.WriteFile(buffer, length, bytesWritten);
    }

    bool MicroSdCardDeviceDriver::SeekFile( // NOSONAR const TODO
        size_t offset,
        uint8_t origin)
    {
        return _microSdCardDeviceModel.SeekFile(offset, origin);
    }

    size_t MicroSdCardDeviceDriver::GetFileSize() const
    {
        return _microSdCardDeviceModel.GetFileSize();
    }

    bool MicroSdCardDeviceDriver::FileExists(
        std::string_view filePath) const
    {
        return _microSdCardDeviceModel.FileExists(filePath);
    }

    bool MicroSdCardDeviceDriver::DeleteFile( // NOSONAR S5817 const
        std::string_view filePath)
    {
        return _microSdCardDeviceModel.DeleteFile(filePath);
    }

    bool MicroSdCardDeviceDriver::ListFiles(// NOSONAR S5817 const
        std::vector<std::string>& fileList)
    {
        return _microSdCardDeviceModel.ListFiles(fileList);
    }
}
