// @file Tm1637DomainModel.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "Tm1637DomainModel.hpp"
#include "../../M50_DeviceModels/SevenSegmentsDisplays/Tm1637/Tm1637DeviceModel.hpp"
#include "../../M90_Utilities/Log/Log.hpp"

namespace M40::SevenSegmentsDisplays
{
    Tm1637DomainModel::Tm1637DomainModel(
        M50::SevenSegmentsDisplays::ITm1637DeviceModel& tm1637DeviceModel,
        M50::IDeviceModel& deviceModel, 
        M90::Assert::IAssert& assert,
        M90::Log::ILog& log)
    :   
        DomainModel(deviceModel, assert, log),
        _format(Tm1637DomainModel::EFormat::Value), 
        _value(0),
        _first(0),
        _second(0),
        _tm1637DeviceModel(tm1637DeviceModel)
    {
        // No functionality required
    }

    M50::SevenSegmentsDisplays::ITm1637DeviceModel& Tm1637DomainModel::GetTm1637DeviceModel()
    {
        return _tm1637DeviceModel;
    }

    void Tm1637DomainModel::Enable(
        bool on)
    {
        auto& tm1637DeviceModel = GetTm1637DeviceModel();
        tm1637DeviceModel.Enable(on);
    }

    void Tm1637DomainModel::SetBrightness(
        uint8_t brightness)
    {
        auto& tm1637DeviceModel = GetTm1637DeviceModel();
        tm1637DeviceModel.SetBrightness(brightness);
    }

    /// @brief Sets a value with format 12345678 where indices are: 7,6,5,4,3,2,1,0
    /// @param value 
    void Tm1637DomainModel::SetValue(
        uint32_t value)
    {
        _format = EFormat::Value;
        _value = value;
        auto& tm1637DeviceModel = GetTm1637DeviceModel();

        uint8_t numberOfDigits = tm1637DeviceModel.GetNumberOfDigits();
        for (uint8_t index = 0; index < numberOfDigits; index++)
        {
            if ((value == 0) && (index != 0))
            {
                tm1637DeviceModel.SetCharacter(index, ' ');
            }
            else
            {
                tm1637DeviceModel.SetAuxiliarySegment(index, false);   
                tm1637DeviceModel.SetDigit(index, static_cast<uint8_t>(value % 10));
                value /= 10;
            }
        }
    }

    /// @brief Sets time
    /// @details Format:
    /// Index:    765432 10
    /// Example:  ____12:34 Note that the colon is always at index 2
    /// @param first 
    /// @param second 
    void Tm1637DomainModel::SetTime(
        uint8_t first, 
        uint8_t second)
    {
        _format = EFormat::Time;
        _first = first;
        _second = second;
        auto&  tm1637DeviceModel = GetTm1637DeviceModel();

        for (uint8_t index = 0; index < 4; index++)
        {
            tm1637DeviceModel.SetAuxiliarySegment(index, index == 2);
            tm1637DeviceModel.SetCharacter(index, ' ');
        }
    
        if (first >= 10)
        {
            tm1637DeviceModel.SetDigit(3, first / 10);
        }
        tm1637DeviceModel.SetDigit(2, first % 10);
        tm1637DeviceModel.SetDigit(1, second / 10);
        tm1637DeviceModel.SetDigit(0, second % 10); 
    }
}
