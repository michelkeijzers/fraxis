// @file MicroSdCardDeviceDriver.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MicroSdCardDeviceDriver.hpp"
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
        // No functionality required.
    }

    bool MicroSdCardDeviceDriver::OpenFile( // NOSONAR S5817: const
        std::string_view /* filePath */)
    {
        // NOSONAR TODO SD
        return true;
    }

    bool MicroSdCardDeviceDriver::CloseFile() // NOSONAR S5817: const
    {
        // NOSONAR TODO SD
        return true;
    }

    bool MicroSdCardDeviceDriver::ReadFile( // NOSONAR S5817: const
        uint8_t* /* buffer */,
        size_t /* length */,
        size_t* bytesRead)
    {
        // NOSONAR TODO SD
        if (bytesRead != nullptr)
        {
            *bytesRead = 0;
        }
        return false;
    }

    bool MicroSdCardDeviceDriver::WriteFile( // NOSONAR const TODO
        const uint8_t* /* buffer */,
        size_t length,
        size_t* bytesWritten)
    {
        // NOSONAR TODO SD
        if (bytesWritten != nullptr)
        {
            *bytesWritten = length;
        }
        return true;
    }

    bool MicroSdCardDeviceDriver::SeekFile( // NOSONAR const TODO
        size_t /* offset */,
        uint8_t /* origin */)
    {
        // NOSONAR TODO SD
        return true;
    }

    size_t MicroSdCardDeviceDriver::GetFileSize() const
    {
        // NOSONAR TODO SD
        return 0;
    }

    bool MicroSdCardDeviceDriver::FileExists(
        std::string_view /* filePath */) const
    {
        // NOSONAR TODO SD
        return false;
    }

    bool MicroSdCardDeviceDriver::DeleteFile( // NOSONAR S5817 const
        std::string_view /* filePath */)
    {
        // NOSONAR TODO SD
        return false;
    }

    bool MicroSdCardDeviceDriver::ListFiles(// NOSONAR S5817 const
        std::vector<std::string>& fileList)
    {
        // NOSONAR TODO SD
        fileList.clear();
        return true;
    }
}
