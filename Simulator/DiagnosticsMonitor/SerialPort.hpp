// @file SerialPort.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif

#include <Windows.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <string>
#include <string_view>
#include <thread>

namespace M78
{
    /// @brief Reads bytes from a Windows COM port on a background thread.
    /// @details The port is opened with 921600 baud, 8 data bits, no parity
    /// and one stop bit. The reader loop uses short ReadFile timeouts, so
    /// Close stops the thread quickly.
    class SerialPort
    {
    public:
        SerialPort() = default;
        ~SerialPort();

        SerialPort(const SerialPort&) = delete;
        SerialPort& operator=(const SerialPort&) = delete;
        SerialPort(SerialPort&&) = delete;
        SerialPort& operator=(SerialPort&&) = delete;

        /// @brief Opens the port and starts the reader thread.
        /// @param portName COM port name, for example COM5.
        /// @param error Error text in English when opening fails.
        /// @return True when the port is open and the thread has started.
        bool Open(const std::wstring& portName, std::wstring& error);

        /// @brief Stops the reader thread and closes the port.
        void Close();

        /// @return True while the reader thread runs.
        bool IsOpen() const;

        /// @brief Takes the reader thread error, if one occurred.
        /// @return True when an error was stored.
        bool TakeError(std::wstring& error);

        /// @brief Takes all bytes received since the last call.
        std::string TakeReceived();

        /// @brief Writes text to the port.
        /// @param data Bytes to write.
        /// @param error Error text in English when writing fails.
        /// @return True when all bytes were written.
        bool Write(std::string_view data, std::wstring& error);

        /// @return Total number of bytes received since Open.
        uint64_t GetBytesReceived() const;

    private:
        void ReaderLoop();

        HANDLE _handle = INVALID_HANDLE_VALUE;
        std::thread _thread;
        std::atomic<bool> _stopRequested{ false };
        std::atomic<bool> _running{ false };
        std::atomic<uint64_t> _bytesReceived{ 0u };
        mutable std::mutex _mutex;
        std::mutex _writeMutex;
        std::string _received;
        std::wstring _error;
    };
}
