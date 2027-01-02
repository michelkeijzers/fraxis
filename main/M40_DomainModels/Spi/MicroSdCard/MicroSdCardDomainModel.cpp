// @file MicroSdCardDomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MicroSdCardDomainModel.hpp"
#include "../../../M50_DeviceModels/Spi/MicroSdCard/MicroSdCardDeviceModel.hpp"
#include "../../../M90_Utilities/Assert/Assert.hpp"

namespace M40::SpiService
{
    MicroSdCardDomainModel::MicroSdCardDomainModel(
        M50::IDeviceModel& deviceModel,
        M50::SpiService::IMicroSdCardDeviceModel& microSdCardDeviceModel,
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    : 
        DomainModel(deviceModel, assert, log),
        _isInitialized(false),
        _microSdCardDeviceModel(microSdCardDeviceModel)
    {
        // No functionality required
    }

    void MicroSdCardDomainModel::Initialize()
    {
        _isInitialized = true;
    }

    bool MicroSdCardDomainModel::IsInitialized() const
    {
        return _isInitialized;
    }

    bool MicroSdCardDomainModel::IsMounted() const
    {
        return _microSdCardDeviceModel.IsMounted();
    }

    M90::Dirty::Dirty& MicroSdCardDomainModel::GetDirty()
    {
        return _dirty;
    }

    bool MicroSdCardDomainModel::OpenFile(
        std::string_view filePath)
    {
        return GetMicroSdCardDeviceModel().OpenFile(filePath);
    }

    bool MicroSdCardDomainModel::CloseFile()
    {
        return GetMicroSdCardDeviceModel().CloseFile();
    }

    bool MicroSdCardDomainModel::ReadFile(
        uint8_t* buffer,
        size_t length,
        size_t* bytesRead)
    {
        return GetMicroSdCardDeviceModel().ReadFile(buffer, length, bytesRead);
    }

    bool MicroSdCardDomainModel::WriteFile(
        const uint8_t* buffer,
        size_t length,
        size_t* bytesWritten)
    {
        const bool result =
            GetMicroSdCardDeviceModel().WriteFile(buffer, length, bytesWritten);
        if (result)
        {
            _dirty.MarkDirty();
        }
        return result;
    }

    bool MicroSdCardDomainModel::SeekFile(
        size_t offset,
        uint8_t origin)
    {
        return GetMicroSdCardDeviceModel().SeekFile(offset, origin);
    }

    size_t MicroSdCardDomainModel::GetFileSize()
    {
        return GetMicroSdCardDeviceModel().GetFileSize();
    }

    bool MicroSdCardDomainModel::FileExists(
        std::string_view filePath)
    {
        return GetMicroSdCardDeviceModel().FileExists(filePath);
    }

    bool MicroSdCardDomainModel::DeleteFile(
        std::string_view filePath)
    {
        return GetMicroSdCardDeviceModel().DeleteFile(filePath);
    }

    bool MicroSdCardDomainModel::ListFiles(
        std::vector<std::string>& fileList)
    {
        return GetMicroSdCardDeviceModel().ListFiles(fileList);
    }

    M50::SpiService::IMicroSdCardDeviceModel& MicroSdCardDomainModel::GetMicroSdCardDeviceModel()
    {
        return _microSdCardDeviceModel;
    }
}
