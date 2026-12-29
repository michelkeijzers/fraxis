// @file WindowsSpiService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "WindowsSpiService.hpp"

namespace M80::SpiService
{
    WindowsSpiService::WindowsSpiService(
        M90::Assert::IAssert& assert)
    :
        SpiService(assert)
    {
        // No functionality required.
    }

    bool WindowsSpiService::IsValidPort(
        uint8_t port)
    {
        return (port == 0) || (port == 1);
    }

    bool WindowsSpiService::ParamConfig(
        uint8_t /* port */,
        uint8_t /* mosiPin */,
        uint8_t /* misoPin */,
        uint8_t /* sclkPin */,
        uint8_t /* csPin */,
        uint32_t /* frequency */)
    {
        // NOSONAR TODO SPI
        return true;
    }

    bool WindowsSpiService::DriverInstall(
        uint8_t /* port */)
    {
        // NOSONAR TODO SPI
        return true;
    }

    bool WindowsSpiService::Transfer(
        uint8_t /* port */,
        const uint8_t* dataOut,
        uint8_t* dataIn,
        size_t length,
        uint32_t /* timeoutInMs */)
    {
        if (dataIn != nullptr)
        {
            for (size_t i = 0; i < length; i++)
            {
                dataIn[i] = dataOut != nullptr ? dataOut[i] : 0;
            }
        }
        return true;
    }

    // NOSONAR TODO SPI
    bool WindowsSpiService::Write(
        uint8_t /* port */,
        const uint8_t* /* data */,
        size_t /* length */,
        uint32_t /* timeoutInMs */)
    {
        return true;
    }

    // NOSONAR TODO SPI
    bool WindowsSpiService::Read( // NOSONAR: TODO SPI replace to std::span
        uint8_t /* port */,
        uint8_t* data,
        size_t length,
        uint32_t /* timeoutInMs */)
    {
        for (size_t i = 0; i < length; i++)
        {
            data[i] = 0;
        }
        return true;
    }

    void* WindowsSpiService::TransactionCreate( // NOSONAR: S5008: void * NOSONAR TODO Change type
        uint8_t /* port */,
        size_t /* length */)
    {
        // NOSONAR TODO SPI
        return nullptr;
    }

    void WindowsSpiService::TransactionDelete(
        void* /* transaction */) // NOSONAR: S5008: void * NOSONAR TODO Change type
    {
        // NOSONAR TODO SPI
    }

    bool WindowsSpiService::TransactionAddCommand(
        void* /* transaction */, // NOSONAR: S5008: void * NOSONAR TODO Change type
        uint16_t /* command */,
        size_t /* bits */)
    {
        // NOSONAR TODO SPI
        return true;
    }

    bool WindowsSpiService::TransactionAddData(
        void* /* transaction */, // NOSONAR: S5008: void * NOSONAR TODO Change type
        const uint8_t* /* data */,
        size_t /* length */,
        bool /* isRead */)
    {
        return true;
    }

    bool WindowsSpiService::TransactionExecute(
        void* /* transaction */, // NOSONAR: S5008: void * NOSONAR TODO: Change type
        uint32_t /* timeoutInMs */)
    {
        return true;
    }
}

