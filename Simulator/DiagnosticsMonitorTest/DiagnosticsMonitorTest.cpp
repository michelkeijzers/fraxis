// @file DiagnosticsMonitorTest.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MonitorWindow.hpp"

#include <Windows.h>

#include <cstdio>
#include <string>

namespace
{
    constexpr int IDC_PORT_EDIT = 1001;
    constexpr int IDC_CONNECT_BUTTON = 1002;
    constexpr int IDC_REQUEST_BUTTON = 1003;
    constexpr int IDC_RECORD_BUTTON = 1004;
    constexpr int IDC_EXPORT_BUTTON = 1005;
    constexpr int IDC_LEVEL_COMBO = 1006;
    constexpr int IDC_SOURCE_EDIT = 1007;
    constexpr int IDC_SEARCH_EDIT = 1008;
    constexpr int IDC_CLEAR_FILTER_BUTTON = 1009;
    constexpr DWORD WAIT_TIMEOUT_MS = 5000u;
    constexpr DWORD FEED_TIME_MS = 1200u;

    HANDLE OpenPort(const std::wstring& portName)
    {
        const std::wstring path = L"\\\\.\\" + portName;
        HANDLE handle = CreateFileW(
            path.c_str(),
            GENERIC_READ | GENERIC_WRITE,
            0u,
            nullptr,
            OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL,
            nullptr);
        if (handle == INVALID_HANDLE_VALUE)
        {
            return handle;
        }

        DCB dcb{};
        dcb.DCBlength = sizeof(dcb);
        if (!GetCommState(handle, &dcb))
        {
            CloseHandle(handle);
            return INVALID_HANDLE_VALUE;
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
            CloseHandle(handle);
            return INVALID_HANDLE_VALUE;
        }

        COMMTIMEOUTS timeouts{};
        timeouts.ReadIntervalTimeout = 20u;
        timeouts.ReadTotalTimeoutMultiplier = 0u;
        timeouts.ReadTotalTimeoutConstant = 20u;
        timeouts.WriteTotalTimeoutMultiplier = 0u;
        timeouts.WriteTotalTimeoutConstant = 500u;
        if (!SetCommTimeouts(handle, &timeouts))
        {
            CloseHandle(handle);
            return INVALID_HANDLE_VALUE;
        }
        SetupComm(handle, 8192u, 8192u);
        PurgeComm(handle, PURGE_RXCLEAR | PURGE_TXCLEAR);
        return handle;
    }

    bool WriteAll(HANDLE handle, const std::string& text)
    {
        size_t writtenTotal = 0u;
        while (writtenTotal < text.size())
        {
            DWORD written = 0u;
            const DWORD remaining =
                static_cast<DWORD>(text.size() - writtenTotal);
            if (!WriteFile(
                handle,
                text.data() + writtenTotal,
                remaining,
                &written,
                nullptr) || (written == 0u))
            {
                return false;
            }
            writtenTotal += static_cast<size_t>(written);
        }
        return true;
    }

    std::wstring BuildTempFilePath(const wchar_t* fileName)
    {
        wchar_t directory[MAX_PATH] = {};
        const DWORD length = GetTempPathW(MAX_PATH, directory);
        if ((length == 0u) || (length >= MAX_PATH))
        {
            return std::wstring(fileName);
        }
        return std::wstring(directory) + fileName;
    }

    bool ReadFileBytes(const std::wstring& path, std::string& contents)
    {
        FILE* file = nullptr;
        if ((_wfopen_s(&file, path.c_str(), L"rb") != 0) || (file == nullptr))
        {
            return false;
        }
        contents.clear();
        char buffer[512];
        size_t count = 0u;
        while ((count = fread(buffer, 1u, sizeof(buffer), file)) > 0u)
        {
            contents.append(buffer, count);
        }
        fclose(file);
        return true;
    }

    void PumpMessages()
    {
        MSG message{};
        while (PeekMessageW(&message, nullptr, 0u, 0u, PM_REMOVE) != FALSE)
        {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }

    void PumpFor(DWORD milliseconds)
    {
        const ULONGLONG deadline = GetTickCount64() + milliseconds;
        while (GetTickCount64() < deadline)
        {
            PumpMessages();
            Sleep(10u);
        }
    }

    bool WaitForText(
        HANDLE partner,
        std::string& buffer,
        const std::string& expected,
        std::string& received)
    {
        const ULONGLONG deadline = GetTickCount64() + WAIT_TIMEOUT_MS;
        while (true)
        {
            PumpMessages();
            char chunk[256];
            DWORD bytesRead = 0u;
            if (ReadFile(
                partner,
                chunk,
                static_cast<DWORD>(sizeof(chunk)),
                &bytesRead,
                nullptr) && (bytesRead > 0u))
            {
                buffer.append(chunk, bytesRead);
            }

            const size_t position = buffer.find(expected);
            if (position != std::string::npos)
            {
                buffer.erase(0u, position + expected.size());
                return true;
            }
            if (GetTickCount64() >= deadline)
            {
                received = buffer;
                return false;
            }
            Sleep(10u);
        }
    }

    bool ReadStreamFile(
        const wchar_t* path,
        std::string& beforeReset,
        std::string& afterReset)
    {
        FILE* file = nullptr;
        if ((_wfopen_s(&file, path, L"rb") != 0) || (file == nullptr))
        {
            return false;
        }

        std::string contents;
        char buffer[512];
        size_t count = 0u;
        while ((count = fread(buffer, 1u, sizeof(buffer), file)) > 0u)
        {
            contents.append(buffer, count);
        }
        fclose(file);

        bool after = false;
        bool foundMarker = false;
        size_t lineStart = 0u;
        while (lineStart <= contents.size())
        {
            size_t lineEnd = contents.find('\n', lineStart);
            if (lineEnd == std::string::npos)
            {
                lineEnd = contents.size();
            }
            std::string line =
                contents.substr(lineStart, lineEnd - lineStart);
            if (!line.empty() && (line.back() == '\r'))
            {
                line.pop_back();
            }
            if (!line.empty() && (line.rfind("//", 0u) != 0u))
            {
                if (line == "--RESET--")
                {
                    after = true;
                    foundMarker = true;
                }
                else
                {
                    (after ? afterReset : beforeReset) += line + "\n";
                }
            }
            if (lineEnd == contents.size())
            {
                break;
            }
            lineStart = lineEnd + 1u;
        }
        return foundMarker;
    }

    bool Check(bool condition, const wchar_t* name)
    {
        if (condition)
        {
            wprintf(L"PASS: %ls\n", name);
            return true;
        }
        fwprintf(stderr, L"FAIL: %ls\n", name);
        return false;
    }

    bool CheckResponse(
        HANDLE partner,
        std::string& buffer,
        const wchar_t* name)
    {
        std::string received;
        const bool found = WaitForText(partner, buffer, "#Y\n", received);
        if (!found)
        {
            fwprintf(
                stderr,
                L"  bytes received on the partner port: %hs\n",
                received.c_str());
        }
        return Check(found, name);
    }
}

int wmain(int argc, wchar_t** argv)
{
    if (argc < 4)
    {
        fwprintf(
            stderr,
            L"Usage: DiagnosticsMonitorTest <stream file> "
            L"<monitor port> <partner port>\n");
        return 2;
    }

    std::string beforeReset;
    std::string afterReset;
    if (!ReadStreamFile(argv[1], beforeReset, afterReset))
    {
        fwprintf(
            stderr,
            L"FAIL: cannot read the stream file %ls\n",
            argv[1]);
        return 1;
    }

    HANDLE partner = OpenPort(argv[3]);
    if (partner == INVALID_HANDLE_VALUE)
    {
        fwprintf(
            stderr,
            L"FAIL: cannot open partner port %ls (error %lu)\n",
            argv[3],
            GetLastError());
        return 1;
    }

    bool ok = true;
    M78::MonitorWindow window(GetModuleHandleW(nullptr));
    if (!window.Create(SW_SHOWNOACTIVATE))
    {
        fwprintf(stderr, L"FAIL: cannot create the monitor window\n");
        CloseHandle(partner);
        return 1;
    }

    HWND hwnd = window.GetHwnd();
    HWND portEdit = GetDlgItem(hwnd, IDC_PORT_EDIT);
    HWND connectButton = GetDlgItem(hwnd, IDC_CONNECT_BUTTON);
    HWND requestButton = GetDlgItem(hwnd, IDC_REQUEST_BUTTON);
    HWND recordButton = GetDlgItem(hwnd, IDC_RECORD_BUTTON);
    HWND exportButton = GetDlgItem(hwnd, IDC_EXPORT_BUTTON);
    HWND levelCombo = GetDlgItem(hwnd, IDC_LEVEL_COMBO);
    HWND sourceEdit = GetDlgItem(hwnd, IDC_SOURCE_EDIT);
    HWND searchEdit = GetDlgItem(hwnd, IDC_SEARCH_EDIT);
    HWND clearFilterButton = GetDlgItem(hwnd, IDC_CLEAR_FILTER_BUTTON);
    if ((portEdit == nullptr) || (connectButton == nullptr) ||
        (requestButton == nullptr) || (recordButton == nullptr) ||
        (exportButton == nullptr) || (levelCombo == nullptr) ||
        (sourceEdit == nullptr) || (searchEdit == nullptr) ||
        (clearFilterButton == nullptr))
    {
        fwprintf(stderr, L"FAIL: monitor window controls not found\n");
        DestroyWindow(hwnd);
        CloseHandle(partner);
        return 1;
    }

    ok &= Check(
        IsWindowEnabled(requestButton) == FALSE,
        L"Send #Y button is disabled before Connect");
    ok &= Check(
        IsWindowEnabled(recordButton) == FALSE,
        L"Record button is disabled before Connect");
    ok &= Check(
        IsWindowEnabled(exportButton) != FALSE,
        L"Export CSV button is enabled before Connect");
    ok &= Check(
        SendMessageW(levelCombo, CB_GETCURSEL, 0u, 0) == 0,
        L"Level filter starts at All");
    SetWindowTextW(sourceEdit, L"I2C");
    SetWindowTextW(searchEdit, L"timeout");
    SendMessageW(clearFilterButton, BM_CLICK, 0u, 0);
    wchar_t filterText[32] = {};
    const int sourceLength = GetWindowTextW(
        sourceEdit,
        filterText,
        static_cast<int>(sizeof(filterText) / sizeof(filterText[0])));
    ok &= Check(sourceLength == 0, L"Clear filters empties the source field");
    const int searchLength = GetWindowTextW(
        searchEdit,
        filterText,
        static_cast<int>(sizeof(filterText) / sizeof(filterText[0])));
    ok &= Check(searchLength == 0, L"Clear filters empties the search field");

    SetWindowTextW(portEdit, argv[2]);
    SendMessageW(connectButton, BM_CLICK, 0u, 0);
    PumpFor(100u);
    ok &= Check(
        IsWindowEnabled(requestButton) != FALSE,
        L"Send #Y button is enabled after Connect");
    ok &= Check(
        IsWindowEnabled(recordButton) != FALSE,
        L"Record button is enabled after Connect");

    std::string buffer;
    ok &= CheckResponse(partner, buffer, L"Connect sends #Y");

    const std::wstring recordingPath =
        BuildTempFilePath(L"diagnostics_monitor_test_stream.txt");
    std::wstring error;
    const bool recordingStarted = window.StartRecording(recordingPath, error);
    if (!recordingStarted)
    {
        fwprintf(stderr, L"  %ls\n", error.c_str());
    }
    ok &= Check(recordingStarted, L"Recording starts");
    ok &= Check(window.IsRecording(), L"Recording is active");

    if (!WriteAll(partner, beforeReset))
    {
        fwprintf(stderr, L"FAIL: cannot write the recorded stream\n");
        ok = false;
    }
    PumpFor(FEED_TIME_MS);
    buffer.clear();

    window.StopRecording();
    ok &= Check(!window.IsRecording(), L"Recording stops");
    std::string recorded;
    ok &= Check(
        ReadFileBytes(recordingPath, recorded) && (recorded == beforeReset),
        L"Recording holds the received stream bytes");

    SendMessageW(requestButton, BM_CLICK, 0u, 0);
    ok &= CheckResponse(partner, buffer, L"Send #Y button sends #Y");

    const std::wstring csvPath =
        BuildTempFilePath(L"diagnostics_monitor_test_session.csv");
    const bool exported = window.ExportCsv(csvPath, error);
    if (!exported)
    {
        fwprintf(stderr, L"  %ls\n", error.c_str());
    }
    ok &= Check(exported, L"CSV export writes a file");
    std::string csv;
    ok &= Check(ReadFileBytes(csvPath, csv), L"CSV file can be read");
    ok &= Check(
        csv.find("category,timeMs,name,metric,value,unit,level,text\r\n") !=
            std::string::npos,
        L"CSV has the header row");
    ok &= Check(
        csv.find("system,,chip,") != std::string::npos,
        L"CSV contains system facts");
    ok &= Check(
        csv.find("taskStack,") != std::string::npos,
        L"CSV contains task stack history");
    ok &= Check(
        csv.find("queueFill,") != std::string::npos,
        L"CSV contains queue fill history");
    ok &= Check(
        csv.find("memory,") != std::string::npos,
        L"CSV contains memory history");
    ok &= Check(
        csv.find("log,3000,DIAG") != std::string::npos,
        L"CSV contains log entries");

    buffer.clear();
    if (!WriteAll(partner, afterReset))
    {
        fwprintf(stderr, L"FAIL: cannot write the reset stream\n");
        ok = false;
    }
    ok &= CheckResponse(partner, buffer, L"Reset resends #Y");

    DestroyWindow(hwnd);
    PumpMessages();
    DeleteFileW(recordingPath.c_str());
    DeleteFileW(csvPath.c_str());
    CloseHandle(partner);

    wprintf(ok ? L"All diagnostics monitor tests passed.\n"
               : L"One or more diagnostics monitor tests failed.\n");
    return ok ? 0 : 1;
}
