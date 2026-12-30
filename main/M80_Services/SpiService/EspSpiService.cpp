// @file EspSpiService.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#include "EspSpiService.hpp"
#include "driver/spi_master.h"
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include <algorithm>
#include <cstring>

namespace
{
    struct EspSpiTransaction
    {
        spi_transaction_t transaction;
        spi_device_handle_t deviceHandle;
    };

    TickType_t ToTicks(uint32_t timeoutInMs)
    {
        constexpr TickType_t MAX_FINITE_TICKS =
            static_cast<TickType_t>(portMAX_DELAY - 1);
        uint64_t ticks = (static_cast<uint64_t>(timeoutInMs) *
            static_cast<uint64_t>(configTICK_RATE_HZ)) / 1000U;
        if (ticks > MAX_FINITE_TICKS)
        {
            ticks = MAX_FINITE_TICKS;
        }
        if ((timeoutInMs > 0U) && (ticks == 0U))
        {
            ticks = 1U;
        }
        return static_cast<TickType_t>(ticks);
    }
}

namespace M80::SpiService
{
    EspSpiService::EspSpiService(
        M90::Assert::IAssert& assert)
    :
        SpiService(assert)
    {
        // No functionality required.
    }

    EspSpiService::~EspSpiService()
    {
        for (spi_device_handle_t deviceHandle : _deviceHandles)
        {
            if (deviceHandle != nullptr)
            {
                ReapCompletedTransactions(deviceHandle);
            }
        }
        // Transactions still owned by the SPI driver stay pending and are
        // not deleted here.
    }

    bool EspSpiService::IsValidPort(
        uint8_t port)
    {
        return (port == SPI2_HOST) || (port == SPI3_HOST);
    }

    spi_device_handle_t EspSpiService::GetDeviceHandle(
        uint8_t port)
    {
        if (!IsValidPort(port) ||
            (static_cast<size_t>(port) >= SPI_PORT_COUNT))
        {
            return nullptr;
        }
        return _deviceHandles[static_cast<size_t>(port)];
    }

    bool EspSpiService::ParamConfig(
        uint8_t port,
        uint8_t mosiPin,
        uint8_t misoPin,
        uint8_t sclkPin,
        uint8_t csPin,
        uint32_t frequency)
    {
        if (!IsValidPort(port))
        {
            return false;
        }

        spi_bus_config_t buscfg;
        std::memset(&buscfg, 0, sizeof(buscfg));
        buscfg.miso_io_num = misoPin;
        buscfg.mosi_io_num = mosiPin;
        buscfg.sclk_io_num = sclkPin;
        buscfg.quadwp_io_num = -1;
        buscfg.quadhd_io_num = -1;
        buscfg.max_transfer_sz = 512;

        spi_device_interface_config_t devcfg;
        std::memset(&devcfg, 0, sizeof(devcfg));
        devcfg.clock_speed_hz = static_cast<int>(frequency);
        devcfg.mode = 0;
        devcfg.spics_io_num = csPin;
        devcfg.queue_size = 7;
        devcfg.cs_ena_pretrans = 3;

        const spi_host_device_t host = static_cast<spi_host_device_t>(port);
        esp_err_t result = spi_bus_initialize(host, &buscfg, SPI_DMA_CH_AUTO);
        if (result != ESP_OK)
        {
            return false;
        }

        spi_device_handle_t deviceHandle = nullptr;
        result = spi_bus_add_device(host, &devcfg, &deviceHandle);
        if (result != ESP_OK)
        {
            spi_bus_free(host);
            return false;
        }

        _deviceHandles[static_cast<size_t>(port)] = deviceHandle;
        return true;
    }

    bool EspSpiService::DriverInstall(
        uint8_t port)
    {
        return GetDeviceHandle(port) != nullptr;
    }

    bool EspSpiService::ExecuteTransaction(
        spi_device_handle_t deviceHandle,
        const spi_transaction_t& transaction,
        uint32_t timeoutInMs)
    {
        if (deviceHandle == nullptr)
        {
            return false;
        }

        ReapCompletedTransactions(deviceHandle);
        if (!_pendingTransactions.empty())
        {
            // A previous transaction did not finish yet. Fail fast and keep
            // the queued descriptor valid for the SPI driver.
            return false;
        }

        auto* queued = new PendingTransaction();
        queued->transaction = transaction;

        const size_t txBytes = (transaction.length + 7U) / 8U;
        if ((transaction.tx_buffer != nullptr) && (txBytes > 0U))
        {
            queued->txBuffer.resize(txBytes);
            std::memcpy(
                queued->txBuffer.data(), transaction.tx_buffer, txBytes);
            queued->transaction.tx_buffer = queued->txBuffer.data();
        }

        const size_t rxBits = (transaction.rxlength != 0U)
            ? transaction.rxlength
            : transaction.length;
        const size_t rxBytes = (rxBits + 7U) / 8U;
        if ((transaction.rx_buffer != nullptr) && (rxBytes > 0U))
        {
            queued->callerRxBuffer =
                static_cast<uint8_t*>(transaction.rx_buffer);
            queued->rxBuffer.resize(rxBytes);
            queued->transaction.rx_buffer = queued->rxBuffer.data();
        }

        esp_err_t result = spi_device_queue_trans(
            deviceHandle, &queued->transaction, 0);
        if (result != ESP_OK)
        {
            delete queued;
            return false;
        }

        const TickType_t ticksToWait = ToTicks(timeoutInMs);
        spi_transaction_t* completed = nullptr;
        result = spi_device_get_trans_result(
            deviceHandle, &completed, ticksToWait);
        if (result != ESP_OK)
        {
            // The driver still owns the transaction and its buffers until it
            // completes. Do not write to the caller's buffer after timing out.
            queued->callerRxBuffer = nullptr;
            _pendingTransactions.push_back(queued);
            return false;
        }

        if ((completed == &queued->transaction) &&
            (queued->callerRxBuffer != nullptr) && !queued->rxBuffer.empty())
        {
            std::memcpy(
                queued->callerRxBuffer, queued->rxBuffer.data(),
                queued->rxBuffer.size());
        }
        delete queued;
        return true;
    }

    void EspSpiService::ReapCompletedTransactions(
        spi_device_handle_t deviceHandle)
    {
        while (!_pendingTransactions.empty())
        {
            spi_transaction_t* completed = nullptr;
            if (spi_device_get_trans_result(deviceHandle, &completed, 0) != ESP_OK)
            {
                break;
            }

            auto it = std::find_if(
                _pendingTransactions.begin(),
                _pendingTransactions.end(),
                [completed](const PendingTransaction* pending)
                {
                    return &pending->transaction == completed;
                });
            if (it != _pendingTransactions.end())
            {
                delete *it;
                _pendingTransactions.erase(it);
            }
        }
    }

    bool EspSpiService::Transfer(
        uint8_t port,
        const uint8_t* dataOut,
        uint8_t* dataIn,
        size_t length,
        uint32_t timeoutInMs)
    {
        spi_device_handle_t deviceHandle = GetDeviceHandle(port);
        if (deviceHandle == nullptr)
        {
            return false;
        }

        spi_transaction_t t;
        std::memset(&t, 0, sizeof(t));
        t.length = length * 8;
        t.tx_buffer = dataOut;
        t.rx_buffer = dataIn;

        return ExecuteTransaction(deviceHandle, t, timeoutInMs);
    }

    bool EspSpiService::Write(
        uint8_t port,
        const uint8_t* data,
        size_t length,
        uint32_t timeoutInMs)
    {
        spi_device_handle_t deviceHandle = GetDeviceHandle(port);
        if (deviceHandle == nullptr)
        {
            return false;
        }

        spi_transaction_t t;
        std::memset(&t, 0, sizeof(t));
        t.length = length * 8;
        t.tx_buffer = data;

        return ExecuteTransaction(deviceHandle, t, timeoutInMs);
    }

    bool EspSpiService::Read(
        uint8_t port,
        uint8_t* data,
        size_t length,
        uint32_t timeoutInMs)
    {
        spi_device_handle_t deviceHandle = GetDeviceHandle(port);
        if (deviceHandle == nullptr)
        {
            return false;
        }

        spi_transaction_t t;
        std::memset(&t, 0, sizeof(t));
        t.length = length * 8;
        t.rx_buffer = data;

        return ExecuteTransaction(deviceHandle, t, timeoutInMs);
    }

    void* EspSpiService::TransactionCreate(
        uint8_t port,
        size_t length)
    {
        spi_device_handle_t deviceHandle = GetDeviceHandle(port);
        if (deviceHandle == nullptr)
        {
            return nullptr;
        }

        auto* wrapper = new EspSpiTransaction();
        std::memset(&wrapper->transaction, 0, sizeof(wrapper->transaction));
        wrapper->transaction.length = length * 8;
        wrapper->deviceHandle = deviceHandle;
        return wrapper;
    }

    void EspSpiService::TransactionDelete(
        void* transaction)
    {
        delete static_cast<EspSpiTransaction*>(transaction);
    }

    bool EspSpiService::TransactionAddCommand(
        void* transaction,
        uint16_t command,
        size_t bits)
    {
        (void)transaction;
        (void)command;
        (void)bits;
        return false;
    }

    bool EspSpiService::TransactionAddData(
        void* transaction,
        const uint8_t* data,
        size_t length,
        bool isRead)
    {
        auto* wrapper = static_cast<EspSpiTransaction*>(transaction);
        if (wrapper == nullptr)
        {
            return false;
        }

        spi_transaction_t* t = &wrapper->transaction;
        if (isRead)
        {
            t->rx_buffer = const_cast<uint8_t*>(data);
        }
        else
        {
            t->tx_buffer = data;
        }
        t->length = length * 8;
        return true;
    }

    bool EspSpiService::TransactionExecute(
        void* transaction,
        uint32_t timeoutInMs)
    {
        auto* wrapper = static_cast<EspSpiTransaction*>(transaction);
        if ((wrapper == nullptr) || (wrapper->deviceHandle == nullptr))
        {
            return false;
        }
        return ExecuteTransaction(
            wrapper->deviceHandle, wrapper->transaction, timeoutInMs);
    }
}

#endif // ESP_PLATFORM
