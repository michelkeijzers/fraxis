// @file SerialPort.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SerialPort.hpp"

#include <cstdint>
#include <string>
#include <utility>

namespace
{
    bool IsSpace(wchar_t character)
    {
        return (character == L' ') || (character == L'\t') ||
            (character == L'\r') || (character == L'\n');
    }

    std::wstring TrimWhitespace(const std::wstring& text)
    {
        size_t begin = 0u;
        while ((begin < text.size()) && IsSpace(text[begin]))
        {
            ++begin;
        }

        size_t end = text.size();
        while ((end > begin) && IsSpace(text[end - 1u]))
        {
            --end;
        }

        return text.substr(begin, end - begin);
    }

    std::wstring BuildDevicePath(const std::wstring& portName)
    {
        if ((portName.rfind(L"\\\\.\\", 0u) == 0u) ||
            (portName.rfind(L"\\\\?\\", 0u) == 0u))
        {
            return portName;
        }
        return L"\\\\.\\" + portName;
    }

    std::wstring FormatWindowsError(DWORD errorCode)
    {
        LPWSTR buffer = nullptr;
        const DWORD length = FormatMessageW(
            FORMAT_MESSAGE_ALLOCATE_BUFFER |
                FORMAT_MESSAGE_FROM_SYSTEM |
                FORMAT_MESSAGE_IGNORE_INSERTS,
            nullptr,
            errorCode,
            0u,
            reinterpret_cast<LPWSTR>(&buffer),
            0u,
            nullptr);

        std::wstring message;
        if ((length > 0u) && (buffer != nullptr))
        {
            message.assign(buffer, length);
            LocalFree(buffer);
            while (!message.empty() && IsSpace(message.back()))
            {
                message.pop_back();
            }
        }

        if (message.empty())
        {
            message = L"Windows error " + std::to_wstring(errorCode);
        }
        return message;
    }
}

namespace M78
{
    SerialPort::~SerialPort()
    {
        Close();
    }

    bool SerialPort::Open(const std::wstring& portName, std::wstring& error)
    {
        Close();
        error.clear();
        {
            std::lock_guard<std::mutex> lock(_mutex);
            _received.clear();
            _error.clear();
        }

        const std::wstring trimmed = TrimWhitespace(portName);
        if (trimmed.empty())
        {
            error = L"Enter a COM port name, for example COM5.";
            return false;
        }

        const std::wstring devicePath = BuildDevicePath(trimmed);
        HANDLE handle = CreateFileW(
            devicePath.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            0u,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
        if (handle == INVALID_HANDLE_VALUE)
        {
            error = L"Cannot open " + trimmed + L": " +
                FormatWindowsError(GetLastError());
            return false;
        }

        DCB dcb{};
        dcb.DCBlength = sizeof(dcb);
        if (!GetCommState(handle, &dcb))
        {
            error = L"Cannot read port settings for " + trimmed + L": " +
                FormatWindowsError(GetLastError());
            CloseHandle(handle);
            return false;
        }

        dcb.BaudRate = 921600u;
        dcb.ByteSize = 8u;
        dcb.Parity = NOPARITY;
        dcb.StopBits = ONESTOPBIT;
        dcb.fBinary = TRUE;
        dcb.fParity = FALSE;
        dcb.fOutxCtsFlow = FALSE;
        dcb.fOutxDsrFlow = FALSE;
        dcb.fDtrControl = DTR_CONTROL_DISABLE;
        dcb.fDsrSensitivity = FALSE;
        dcb.fOutX = FALSE;
        dcb.fInX = FALSE;
        dcb.fRtsControl = RTS_CONTROL_DISABLE;
        dcb.fAbortOnError = FALSE;
        if (!SetCommState(handle, &dcb))
        {
            error = L"Cannot configure " + trimmed + L": " +
                FormatWindowsError(GetLastError());
            CloseHandle(handle);
            return false;
        }

        COMMTIMEOUTS timeouts{};
        timeouts.ReadIntervalTimeout = 50u;
        timeouts.ReadTotalTimeoutMultiplier = 0u;
        timeouts.ReadTotalTimeoutConstant = 100u;
        timeouts.WriteTotalTimeoutMultiplier = 0u;
        timeouts.WriteTotalTimeoutConstant = 500u;
        if (!SetCommTimeouts(handle, &timeouts))
        {
            error = L"Cannot set port timeouts for " + trimmed + L": " +
                FormatWindowsError(GetLastError());
            CloseHandle(handle);
            return false;
        }

        SetupComm(handle, 8192u, 8192u);
        PurgeComm(handle, PURGE_RXCLEAR | PURGE_TXCLEAR);

        {
            std::lock_guard<std::mutex> writeLock(_writeMutex);
            _bytesReceived.store(0u);
            _stopRequested.store(false);
            _handle = handle;
            _running.store(true);
        }

        try
        {
            _thread = std::thread(&SerialPort::ReaderLoop, this);
        }
        catch (...)
        {
            _running.store(false);
            {
                std::lock_guard<std::mutex> writeLock(_writeMutex);
                _handle = INVALID_HANDLE_VALUE;
            }
            CloseHandle(handle);
            error = L"Cannot start the serial reader thread.";
            return false;
        }
        return true;
    }

    void SerialPort::Close()
    {
        _stopRequested.store(true);
        if (_thread.joinable())
        {
            _thread.join();
        }

        {
            std::lock_guard<std::mutex> writeLock(_writeMutex);
            std::lock_guard<std::mutex> lock(_mutex);
            if (_handle != INVALID_HANDLE_VALUE)
            {
                CloseHandle(_handle);
                _handle = INVALID_HANDLE_VALUE;
            }
        }
        _running.store(false);
    }

    bool SerialPort::IsOpen() const
    {
        return _running.load();
    }

    bool SerialPort::TakeError(std::wstring& error)
    {
        std::lock_guard<std::mutex> lock(_mutex);
        if (_error.empty())
        {
            return false;
        }
        error.swap(_error);
        return true;
    }

    std::string SerialPort::TakeReceived()
    {
        std::lock_guard<std::mutex> lock(_mutex);
        std::string received;
        received.swap(_received);
        return received;
    }

    bool SerialPort::Write(std::string_view data, std::wstring& error)
    {
        error.clear();
        std::lock_guard<std::mutex> writeLock(_writeMutex);
        HANDLE handle = INVALID_HANDLE_VALUE;
        {
            std::lock_guard<std::mutex> lock(_mutex);
            handle = _handle;
        }
        if ((handle == INVALID_HANDLE_VALUE) || !_running.load())
        {
            error = L"The COM port is not open.";
            return false;
        }

        size_t writtenTotal = 0u;
        while (writtenTotal < data.size())
        {
            DWORD written = 0u;
            const DWORD remaining =
                static_cast<DWORD>(data.size() - writtenTotal);
            if (!WriteFile(
                handle,
                data.data() + writtenTotal,
                remaining,
                &written,
                nullptr))
            {
                error = L"Write failed: " +
                    FormatWindowsError(GetLastError());
                return false;
            }
            if (written == 0u)
            {
                error = L"Write failed: no bytes were written.";
                return false;
            }
            writtenTotal += static_cast<size_t>(written);
        }
        return true;
    }

    uint64_t SerialPort::GetBytesReceived() const
    {
        return _bytesReceived.load();
    }

    void SerialPort::ReaderLoop()
    {
        const HANDLE handle = _handle;
        char buffer[4096];

        while (!_stopRequested.load())
        {
            DWORD bytesRead = 0u;
            if (!ReadFile(
                handle,
                buffer,
                static_cast<DWORD>(sizeof(buffer)),
                &bytesRead,
                nullptr))
            {
                const DWORD errorCode = GetLastError();
                if (!_stopRequested.load())
                {
                    std::lock_guard<std::mutex> lock(_mutex);
                    _error = L"Read failed: " + FormatWindowsError(errorCode);
                }
                break;
            }

            if (bytesRead > 0u)
            {
                {
                    std::lock_guard<std::mutex> lock(_mutex);
                    _received.append(buffer, bytesRead);
                }
                _bytesReceived.fetch_add(static_cast<uint64_t>(bytesRead));
            }
        }
        _running.store(false);
    }
}
