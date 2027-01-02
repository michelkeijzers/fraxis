// @file EspSpiService.hpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#ifdef ESP_PLATFORM

#pragma once

#include "SpiService.hpp"
#include "driver/spi_master.h"
#include <array>
#include <cstddef>

namespace M90::Assert
{
    class IAssert;
}

namespace M90::Log
{
class ILog;
}

namespace M80::SpiService
{
    class EspSpiService : public SpiService
    {
    public:
      explicit EspSpiService(M90::Assert::IAssert &assert,
                             M90::Log::ILog *log = nullptr);

      EspSpiService(const EspSpiService &) = delete;

      EspSpiService &operator=(const EspSpiService &) = delete;

      EspSpiService(EspSpiService &&) = delete;

      EspSpiService &operator=(EspSpiService &&) = delete;

      ~EspSpiService() override;

    private:
        bool IsValidPort(
            uint8_t port) override;

        bool ParamConfig(
            uint8_t port,
            uint8_t mosiPin,
            uint8_t misoPin,
            uint8_t sclkPin,
            uint8_t csPin,
            uint32_t frequency) override;

        bool DriverInstall(uint8_t port) override;

        bool Transfer(
            uint8_t port,
            const uint8_t* dataOut,
            uint8_t* dataIn,
            size_t length,
            uint32_t timeoutInMs) override;

        bool Write(
            uint8_t port,
            const uint8_t* data,
            size_t length,
            uint32_t timeoutInMs) override;

        bool Read(
            uint8_t port,
            uint8_t* data,
            size_t length,
            uint32_t timeoutInMs) override;

        void* TransactionCreate(
            uint8_t port,
            size_t length) override;

        void TransactionDelete(
            void* transaction) override;

        bool TransactionAddCommand(
            void* transaction,
            uint16_t command,
            size_t bits) override;

        bool TransactionAddData(
            void* transaction,
            const uint8_t* data,
            size_t length,
            bool isRead) override;

        bool TransactionExecute(
            void* transaction,
            uint32_t timeoutInMs) override;

    private:
      static constexpr size_t MAX_TRANSACTION_BYTES = 512;
      static constexpr size_t MAX_PENDING_TRANSACTIONS = 1;
      static constexpr size_t MAX_TRANSACTION_COUNT = 4;

      struct PendingTransaction
      {
          spi_transaction_t transaction{};
          std::array<uint8_t, MAX_TRANSACTION_BYTES> txBuffer{};
          std::array<uint8_t, MAX_TRANSACTION_BYTES> rxBuffer{};
          size_t rxLength = 0;
          uint8_t *callerRxBuffer = nullptr;
          bool inUse = false;
      };

      struct EspSpiTransaction
      {
          spi_transaction_t transaction{};
          spi_device_handle_t deviceHandle = nullptr;
          bool inUse = false;
      };

        static constexpr size_t SPI_PORT_COUNT = 3;

        spi_device_handle_t GetDeviceHandle(
            uint8_t port);

        bool ExecuteTransaction(
            spi_device_handle_t deviceHandle,
            const spi_transaction_t& transaction,
            uint32_t timeoutInMs);

        bool ExecuteWithRetry(spi_device_handle_t deviceHandle,
                              const spi_transaction_t &transaction,
                              uint32_t timeoutInMs, const char *failureText);

        void ReapCompletedTransactions(
            spi_device_handle_t deviceHandle);

        EspSpiTransaction *FindTransaction(void *transaction);

        spi_device_handle_t _deviceHandles[SPI_PORT_COUNT] = {};

        std::array<PendingTransaction, MAX_PENDING_TRANSACTIONS>
            _pendingTransactions{};

        std::array<EspSpiTransaction, MAX_TRANSACTION_COUNT> _transactions{};

        M90::Log::ILog *_log;
    };
}

#endif
