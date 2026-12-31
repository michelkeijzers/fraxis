// @file MonitorWindow.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "MonitorWindow.hpp"

#include "M78_DiagnosticsMonitor/DiagnosticsCsvExporter.hpp"

#include <commdlg.h>

#include <cstdio>
#include <cwchar>
#include <optional>
#include <string>
#include <string_view>

#pragma comment(lib, "Comdlg32.lib")

namespace
{
    constexpr wchar_t WINDOW_CLASS_NAME[] =
        L"FraxisDiagnosticsMonitorWindow";
    constexpr wchar_t WINDOW_TITLE[] = L"FRAXIS Diagnostics Monitor";

    constexpr UINT_PTR TIMER_ID = 1u;
    constexpr UINT TIMER_INTERVAL_MS = 100u;

    constexpr int IDC_PORT_EDIT = 1001;
    constexpr int IDC_CONNECT_BUTTON = 1002;
    constexpr int IDC_REQUEST_BUTTON = 1003;
    constexpr int IDC_RECORD_BUTTON = 1004;
    constexpr int IDC_EXPORT_BUTTON = 1005;
    constexpr int IDC_LEVEL_COMBO = 1006;
    constexpr int IDC_SOURCE_EDIT = 1007;
    constexpr int IDC_SEARCH_EDIT = 1008;
    constexpr int IDC_CLEAR_FILTER_BUTTON = 1009;
    constexpr wchar_t TEXT_FILE_FILTER[] =
        L"Diagnostics stream (*.txt)\0*.txt\0All files (*.*)\0*.*\0";
    constexpr wchar_t CSV_FILE_FILTER[] =
        L"CSV files (*.csv)\0*.csv\0All files (*.*)\0*.*\0";

    constexpr int TOOLBAR_HEIGHT = 74;
    constexpr int MARGIN = 12;
    constexpr int ROW_HEIGHT = 19;
    constexpr int HEADER_HEIGHT = 24;
    constexpr int SECTION_GAP = 8;
    constexpr int ALERT_ROWS = 7;
    constexpr int MIN_LOG_ROWS = 1;
    constexpr size_t MAX_SYSTEM_FACTS = 8u;
    constexpr int GRAPH_HEIGHT = 132;
    constexpr int GRAPH_MIN_HEIGHT = 88;
    constexpr int GRAPH_GAP = 6;
    constexpr int GRAPH_TITLE_HEIGHT = 20;
    constexpr int GRAPH_LEGEND_HEIGHT = 18;
    constexpr int GRAPH_BOTTOM_PAD = 4;
    constexpr int GRAPH_LABEL_WIDTH = 64;
    constexpr int GRAPH_COUNT = 3;

    const COLORREF COLOR_TEXT = RGB(20, 20, 20);
    const COLORREF COLOR_MUTED = RGB(110, 110, 110);
    const COLORREF COLOR_WARNING = RGB(185, 100, 0);
    const COLORREF COLOR_ERROR = RGB(200, 30, 30);
    const COLORREF COLOR_OK = RGB(0, 120, 60);
    const COLORREF COLOR_LINE = RGB(215, 220, 225);
    const COLORREF COLOR_GRAPH_NORMAL = RGB(30, 90, 160);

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

    std::wstring ToWide(std::string_view text)
    {
        if (text.empty())
        {
            return {};
        }

        const int sourceLength = static_cast<int>(text.size());
        const int length = MultiByteToWideChar(
            CP_UTF8,
            0u,
            text.data(),
            sourceLength,
            nullptr,
            0);
        if (length <= 0)
        {
            return {};
        }

        std::wstring result(static_cast<size_t>(length), L'\0');
        MultiByteToWideChar(
            CP_UTF8,
            0u,
            text.data(),
            sourceLength,
            result.data(),
            length);
        return result;
    }

    std::string ToUtf8(const std::wstring& text)
    {
        if (text.empty())
        {
            return {};
        }

        const int sourceLength = static_cast<int>(text.size());
        const int length = WideCharToMultiByte(
            CP_UTF8,
            0u,
            text.data(),
            sourceLength,
            nullptr,
            0,
            nullptr,
            nullptr);
        if (length <= 0)
        {
            return {};
        }

        std::string result(static_cast<size_t>(length), '\0');
        WideCharToMultiByte(
            CP_UTF8,
            0u,
            text.data(),
            sourceLength,
            result.data(),
            length,
            nullptr,
            nullptr);
        return result;
    }

    std::wstring FormatTimeMs(uint64_t timeMs)
    {
        const uint64_t hours = timeMs / 3600000u;
        const uint64_t minutes = (timeMs / 60000u) % 60u;
        const uint64_t seconds = (timeMs / 1000u) % 60u;
        const uint64_t milliseconds = timeMs % 1000u;

        wchar_t buffer[48];
        swprintf_s(
            buffer,
            48u,
            L"%02llu:%02llu:%02llu.%03llu",
            static_cast<unsigned long long>(hours),
            static_cast<unsigned long long>(minutes),
            static_cast<unsigned long long>(seconds),
            static_cast<unsigned long long>(milliseconds));
        return buffer;
    }

    std::wstring FormatPercent(const std::optional<double>& value)
    {
        if (!value.has_value())
        {
            return L"--";
        }

        wchar_t buffer[32];
        swprintf_s(buffer, 32u, L"%.1f%%", *value);
        return buffer;
    }

    std::wstring FormatPercent(double value)
    {
        wchar_t buffer[32];
        swprintf_s(buffer, 32u, L"%.1f%%", value);
        return buffer;
    }

    std::wstring LogLevelText(M30::Types::ELogLevel level)
    {
        switch (level)
        {
        case M30::Types::ELogLevel::Debug:
            return L"Debug";
        case M30::Types::ELogLevel::Info:
            return L"Info";
        case M30::Types::ELogLevel::Warning:
            return L"Warn";
        case M30::Types::ELogLevel::Error:
            return L"Error";
        case M30::Types::ELogLevel::Critical:
            return L"Crit";
        default:
            return L"?";
        }
    }

    COLORREF LogLevelColor(M30::Types::ELogLevel level)
    {
        switch (level)
        {
        case M30::Types::ELogLevel::Warning:
            return COLOR_WARNING;
        case M30::Types::ELogLevel::Error:
        case M30::Types::ELogLevel::Critical:
            return COLOR_ERROR;
        default:
            return COLOR_TEXT;
        }
    }

    std::optional<double> LatestMaxValue(
        const std::vector<M78::GraphSeries>& series)
    {
        std::optional<double> result;
        for (const M78::GraphSeries& entry : series)
        {
            const M78::History* history = entry.history;
            if ((history == nullptr) || history->Empty())
            {
                continue;
            }
            const double value = history->Latest().value;
            if (!result.has_value() || (value > *result))
            {
                result = value;
            }
        }
        return result;
    }

    std::wstring FormatBytesCompact(double bytes)
    {
        if (bytes >= 1024.0)
        {
            wchar_t buffer[32];
            swprintf_s(buffer, 32u, L"%.0f kB", bytes / 1024.0);
            return buffer;
        }
        return std::to_wstring(static_cast<uint64_t>(bytes)) + L" B";
    }

    std::wstring BuildDefaultFileName(
        const wchar_t* prefix,
        const wchar_t* extension)
    {
        SYSTEMTIME now{};
        GetLocalTime(&now);
        wchar_t buffer[80];
        swprintf_s(
            buffer,
            80u,
            L"%ls_%04u%02u%02u_%02u%02u%02u.%ls",
            prefix,
            static_cast<unsigned int>(now.wYear),
            static_cast<unsigned int>(now.wMonth),
            static_cast<unsigned int>(now.wDay),
            static_cast<unsigned int>(now.wHour),
            static_cast<unsigned int>(now.wMinute),
            static_cast<unsigned int>(now.wSecond),
            extension);
        return buffer;
    }

    bool ShowSaveFileDialog(
        HWND owner,
        const wchar_t* title,
        const wchar_t* filter,
        const wchar_t* defaultExtension,
        const std::wstring& defaultName,
        std::wstring& path)
    {
        wchar_t fileName[512] = {};
        wcsncpy_s(
            fileName,
            sizeof(fileName) / sizeof(fileName[0]),
            defaultName.c_str(),
            _TRUNCATE);
        OPENFILENAMEW dialog{};
        dialog.lStructSize = sizeof(dialog);
        dialog.hwndOwner = owner;
        dialog.lpstrFilter = filter;
        dialog.lpstrFile = fileName;
        dialog.nMaxFile = static_cast<DWORD>(
            sizeof(fileName) / sizeof(fileName[0]));
        dialog.lpstrTitle = title;
        dialog.lpstrDefExt = defaultExtension;
        dialog.Flags = OFN_OVERWRITEPROMPT | OFN_PATHMUSTEXIST |
            OFN_NOCHANGEDIR;
        if (GetSaveFileNameW(&dialog) == FALSE)
        {
            return false;
        }
        path = fileName;
        return true;
    }

    std::wstring ApplicationStateText(M30::Types::EApplicationState state)
    {
        switch (state)
        {
        case M30::Types::EApplicationState::Idle:
            return L"Idle";
        case M30::Types::EApplicationState::Running:
            return L"Running";
        case M30::Types::EApplicationState::Paused:
            return L"Paused";
        default:
            return L"?";
        }
    }
}

namespace M78
{
    MonitorWindow::MonitorWindow(HINSTANCE instance)
    : _instance(instance),
      _statusMessage(L"Not connected. Enter a COM port and click Connect.")
    {
    }

    MonitorWindow::~MonitorWindow()
    {
        _serialPort.Close();
        ReleaseBackBuffer();
        ReleaseDrawingObjects();
    }

    HWND MonitorWindow::GetHwnd() const
    {
        return _hwnd;
    }

    bool MonitorWindow::Create(int showCommand)
    {
        WNDCLASSEXW windowClass{};
        windowClass.cbSize = sizeof(windowClass);
        windowClass.style = CS_HREDRAW | CS_VREDRAW;
        windowClass.lpfnWndProc = &MonitorWindow::WindowProc;
        windowClass.cbClsExtra = 0;
        windowClass.cbWndExtra = 0;
        windowClass.hInstance = _instance;
        windowClass.hIcon = LoadIconW(nullptr, IDI_APPLICATION);
        windowClass.hIconSm = LoadIconW(nullptr, IDI_APPLICATION);
        windowClass.hCursor = LoadCursorW(nullptr, IDC_ARROW);
        windowClass.hbrBackground = static_cast<HBRUSH>(
            GetStockObject(WHITE_BRUSH));
        windowClass.lpszMenuName = nullptr;
        windowClass.lpszClassName = WINDOW_CLASS_NAME;

        if (!RegisterClassExW(&windowClass) &&
            (GetLastError() != ERROR_CLASS_ALREADY_EXISTS))
        {
            return false;
        }

        _hwnd = CreateWindowExW(
            0u,
            WINDOW_CLASS_NAME,
            WINDOW_TITLE,
            WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            1280,
            860,
            nullptr,
            nullptr,
            _instance,
            this);
        if (_hwnd == nullptr)
        {
            return false;
        }

        ShowWindow(_hwnd, showCommand);
        UpdateWindow(_hwnd);
        return true;
    }

    LRESULT CALLBACK MonitorWindow::WindowProc(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam)
    {
        if (message == WM_NCCREATE)
        {
            const auto* createStruct =
                reinterpret_cast<const CREATESTRUCTW*>(lParam);
            MonitorWindow* window =
                reinterpret_cast<MonitorWindow*>(createStruct->lpCreateParams);
            SetWindowLongPtrW(
                hWnd,
                GWLP_USERDATA,
                reinterpret_cast<LONG_PTR>(window));
            if (window != nullptr)
            {
                window->_hwnd = hWnd;
            }
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }

        MonitorWindow* window = reinterpret_cast<MonitorWindow*>(
            GetWindowLongPtrW(hWnd, GWLP_USERDATA));
        if (window != nullptr)
        {
            return window->HandleMessage(hWnd, message, wParam, lParam);
        }
        return DefWindowProcW(hWnd, message, wParam, lParam);
    }

    LRESULT MonitorWindow::HandleMessage(
        HWND hWnd,
        UINT message,
        WPARAM wParam,
        LPARAM lParam)
    {
        switch (message)
        {
        case WM_CREATE:
            return OnCreate() ? 0 : -1;

        case WM_SIZE:
        {
            const int width = LOWORD(lParam);
            const int height = HIWORD(lParam);
            if ((width > 0) && (height > 0))
            {
                EnsureBackBuffer(width, height);
            }
            InvalidateRect(hWnd, nullptr, FALSE);
            return 0;
        }

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            OnPaint();
            return 0;

        case WM_COMMAND:
            OnCommand(wParam);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_ID)
            {
                OnTimer();
            }
            return 0;

        case WM_DESTROY:
            OnDestroy();
            return 0;

        default:
            return DefWindowProcW(hWnd, message, wParam, lParam);
        }
    }

    bool MonitorWindow::OnCreate()
    {
        _headingFont = CreateFontW(
            -18,
            0,
            0,
            0,
            FW_BOLD,
            FALSE,
            FALSE,
            FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Segoe UI");
        _bodyFont = CreateFontW(
            -15,
            0,
            0,
            0,
            FW_NORMAL,
            FALSE,
            FALSE,
            FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"Segoe UI");
        _monoFont = CreateFontW(
            -14,
            0,
            0,
            0,
            FW_NORMAL,
            FALSE,
            FALSE,
            FALSE,
            DEFAULT_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            FIXED_PITCH | FF_MODERN,
            L"Consolas");
        _separatorPen = CreatePen(PS_SOLID, 1, COLOR_LINE);
        _graphNormalPen = CreatePen(PS_SOLID, 2, COLOR_GRAPH_NORMAL);
        _graphWarningPen = CreatePen(PS_SOLID, 2, COLOR_WARNING);
        _graphErrorPen = CreatePen(PS_SOLID, 2, COLOR_ERROR);
        _graphWarningLinePen = CreatePen(PS_DOT, 1, COLOR_WARNING);
        _graphErrorLinePen = CreatePen(PS_DOT, 1, COLOR_ERROR);

        _portEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE,
            L"EDIT",
            L"COM5",
            WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL | WS_TABSTOP,
            88,
            9,
            96,
            24,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_PORT_EDIT)),
            _instance,
            nullptr);
        _connectButton = CreateWindowExW(
            0u,
            L"BUTTON",
            L"Connect",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
            196,
            8,
            100,
            26,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_CONNECT_BUTTON)),
            _instance,
            nullptr);

        _requestButton = CreateWindowExW(
            0u,
            L"BUTTON",
            L"Send #Y",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
            302,
            8,
            92,
            26,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_REQUEST_BUTTON)),
            _instance,
            nullptr);

        _recordButton = CreateWindowExW(
            0u,
            L"BUTTON",
            L"Record",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
            400,
            8,
            110,
            26,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_RECORD_BUTTON)),
            _instance,
            nullptr);

        _exportButton = CreateWindowExW(
            0u,
            L"BUTTON",
            L"Export CSV",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
            516,
            8,
            108,
            26,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_EXPORT_BUTTON)),
            _instance,
            nullptr);

        _levelCombo = CreateWindowExW(
            0u,
            L"COMBOBOX",
            L"",
            WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST | WS_VSCROLL |
                WS_TABSTOP,
            62,
            38,
            96,
            140,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_LEVEL_COMBO)),
            _instance,
            nullptr);

        _sourceEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE,
            L"EDIT",
            L"",
            WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL | WS_TABSTOP,
            230,
            38,
            130,
            24,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_SOURCE_EDIT)),
            _instance,
            nullptr);

        _searchEdit = CreateWindowExW(
            WS_EX_CLIENTEDGE,
            L"EDIT",
            L"",
            WS_CHILD | WS_VISIBLE | ES_LEFT | ES_AUTOHSCROLL | WS_TABSTOP,
            434,
            38,
            220,
            24,
            _hwnd,
            reinterpret_cast<HMENU>(static_cast<INT_PTR>(IDC_SEARCH_EDIT)),
            _instance,
            nullptr);

        _clearFilterButton = CreateWindowExW(
            0u,
            L"BUTTON",
            L"Clear filters",
            WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON | WS_TABSTOP,
            664,
            37,
            100,
            26,
            _hwnd,
            reinterpret_cast<HMENU>(
                static_cast<INT_PTR>(IDC_CLEAR_FILTER_BUTTON)),
            _instance,
            nullptr);

        if ((_portEdit == nullptr) || (_connectButton == nullptr) ||
            (_requestButton == nullptr) || (_recordButton == nullptr) ||
            (_exportButton == nullptr) || (_levelCombo == nullptr) ||
            (_sourceEdit == nullptr) || (_searchEdit == nullptr) ||
            (_clearFilterButton == nullptr))
        {
            return false;
        }

        if (_levelCombo != nullptr)
        {
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"All"));
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"Debug"));
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"Info"));
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"Warning"));
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"Error"));
            SendMessageW(
                _levelCombo,
                CB_ADDSTRING,
                0u,
                reinterpret_cast<LPARAM>(L"Critical"));
            SendMessageW(_levelCombo, CB_SETCURSEL, 0u, 0);
        }

        if (_bodyFont != nullptr)
        {
            SendMessageW(
                _portEdit,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _connectButton,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _requestButton,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _recordButton,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _exportButton,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _levelCombo,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _sourceEdit,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _searchEdit,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
            SendMessageW(
                _clearFilterButton,
                WM_SETFONT,
                reinterpret_cast<WPARAM>(_bodyFont),
                TRUE);
        }

        UpdateConnectionUi();

        if (SetTimer(_hwnd, TIMER_ID, TIMER_INTERVAL_MS, nullptr) == 0u)
        {
            return false;
        }
        return true;
    }

    void MonitorWindow::OnDestroy()
    {
        KillTimer(_hwnd, TIMER_ID);
        _connected = false;
        _serialPort.Close();
        CloseRecording();
        ReleaseBackBuffer();
        ReleaseDrawingObjects();
        PostQuitMessage(0);
    }

    void MonitorWindow::OnPaint()
    {
        PAINTSTRUCT paint{};
        HDC dc = BeginPaint(_hwnd, &paint);
        if (dc == nullptr)
        {
            return;
        }

        RECT client{};
        GetClientRect(_hwnd, &client);
        const int width = client.right - client.left;
        const int height = client.bottom - client.top;
        EnsureBackBuffer(width, height);

        if ((_memDc != nullptr) && (width > 0) && (height > 0))
        {
            Draw(_memDc, width, height);
            BitBlt(dc, 0, 0, width, height, _memDc, 0, 0, SRCCOPY);
        }
        EndPaint(_hwnd, &paint);
    }

    void MonitorWindow::OnTimer()
    {
        bool needsRedraw = false;
        const std::string received = _serialPort.TakeReceived();
        if (!received.empty())
        {
            AppendRecording(received);
            _model.Feed(received);
            needsRedraw = true;
        }

        const uint64_t resetCount = _model.GetResetCount();
        if (resetCount != _handledResetCount)
        {
            _handledResetCount = resetCount;
            if (_connected)
            {
                SendBootFactsRequest();
                needsRedraw = true;
                if (!_statusIsError)
                {
                    _statusMessage =
                        L"Device reset detected. Sent #Y for the boot facts.";
                }
            }
        }

        if (_connected)
        {
            std::wstring error;
            if (_serialPort.TakeError(error))
            {
                CloseConnection();
                _statusMessage = L"Connection error: " + error;
                _statusIsError = true;
                needsRedraw = true;
            }
            else if (!_serialPort.IsOpen())
            {
                CloseConnection();
                _statusMessage = L"Connection closed.";
                _statusIsError = true;
                needsRedraw = true;
            }
        }

        if (needsRedraw)
        {
            InvalidateRect(_hwnd, nullptr, FALSE);
        }
    }

    void MonitorWindow::OnCommand(WPARAM wParam)
    {
        const int id = LOWORD(wParam);
        const int notification = HIWORD(wParam);
        if ((notification == BN_CLICKED) && (id == IDC_CONNECT_BUTTON))
        {
            ToggleConnection();
        }
        else if ((notification == BN_CLICKED) && (id == IDC_REQUEST_BUTTON))
        {
            SendBootFactsRequest();
        }
        else if ((notification == BN_CLICKED) && (id == IDC_RECORD_BUTTON))
        {
            ToggleRecording();
        }
        else if ((notification == BN_CLICKED) && (id == IDC_EXPORT_BUTTON))
        {
            ExportCsvWithDialog();
        }
        else if ((notification == BN_CLICKED) &&
            (id == IDC_CLEAR_FILTER_BUTTON))
        {
            ResetFilters();
        }
        else if (((notification == EN_CHANGE) &&
            ((id == IDC_SOURCE_EDIT) || (id == IDC_SEARCH_EDIT))) ||
            ((notification == CBN_SELCHANGE) && (id == IDC_LEVEL_COMBO)))
        {
            InvalidateRect(_hwnd, nullptr, FALSE);
        }
    }

    void MonitorWindow::ResetFilters()
    {
        if (_levelCombo != nullptr)
        {
            SendMessageW(_levelCombo, CB_SETCURSEL, 0u, 0);
        }
        if (_sourceEdit != nullptr)
        {
            SetWindowTextW(_sourceEdit, L"");
        }
        if (_searchEdit != nullptr)
        {
            SetWindowTextW(_searchEdit, L"");
        }
        InvalidateRect(_hwnd, nullptr, FALSE);
    }

    DiagnosticsFilter MonitorWindow::GetFilter() const
    {
        DiagnosticsFilter filter;
        if (_levelCombo != nullptr)
        {
            const LRESULT selection =
                SendMessageW(_levelCombo, CB_GETCURSEL, 0u, 0);
            switch (selection)
            {
            case 1:
                filter.minimumLevel =
                    DiagnosticsFilter::EMinimumLevel::Debug;
                break;
            case 2:
                filter.minimumLevel =
                    DiagnosticsFilter::EMinimumLevel::Info;
                break;
            case 3:
                filter.minimumLevel =
                    DiagnosticsFilter::EMinimumLevel::Warning;
                break;
            case 4:
                filter.minimumLevel =
                    DiagnosticsFilter::EMinimumLevel::Error;
                break;
            case 5:
                filter.minimumLevel =
                    DiagnosticsFilter::EMinimumLevel::Critical;
                break;
            default:
                filter.minimumLevel = DiagnosticsFilter::EMinimumLevel::All;
                break;
            }
        }

        wchar_t buffer[256] = {};
        if (_sourceEdit != nullptr)
        {
            const int length = GetWindowTextW(
                _sourceEdit,
                buffer,
                static_cast<int>(sizeof(buffer) / sizeof(buffer[0])));
            if (length > 0)
            {
                filter.source = ToUtf8(
                    std::wstring(buffer, static_cast<size_t>(length)));
            }
        }
        if (_searchEdit != nullptr)
        {
            buffer[0] = L'\0';
            const int length = GetWindowTextW(
                _searchEdit,
                buffer,
                static_cast<int>(sizeof(buffer) / sizeof(buffer[0])));
            if (length > 0)
            {
                filter.text = ToUtf8(
                    std::wstring(buffer, static_cast<size_t>(length)));
            }
        }
        return filter;
    }

    void MonitorWindow::ToggleConnection()
    {
        if (_connected)
        {
            CloseConnection();
            _statusMessage = L"Disconnected.";
            _statusIsError = false;
            InvalidateRect(_hwnd, nullptr, FALSE);
            return;
        }

        if (_portEdit == nullptr)
        {
            return;
        }

        wchar_t portName[64] = {};
        const int length = GetWindowTextW(
            _portEdit,
            portName,
            static_cast<int>(sizeof(portName) / sizeof(portName[0])));
        const std::wstring port(
            portName,
            static_cast<size_t>((length > 0) ? length : 0));

        std::wstring error;
        if (!_serialPort.Open(port, error))
        {
            _statusMessage = error;
            _statusIsError = true;
            UpdateConnectionUi();
            InvalidateRect(_hwnd, nullptr, FALSE);
            return;
        }

        _connected = true;
        _statusMessage = L"Connected to " + TrimWhitespace(port) +
            L" at 921600 baud, 8N1.";
        _statusIsError = false;
        UpdateConnectionUi();
        SendBootFactsRequest();
    }

    void MonitorWindow::SendBootFactsRequest()
    {
        if (!_connected)
        {
            return;
        }

        std::wstring error;
        if (!_serialPort.Write("#Y\n", error))
        {
            _statusMessage = L"Cannot send #Y: " + error;
            _statusIsError = true;
        }
        else
        {
            _statusMessage = L"Sent #Y to request the boot facts.";
            _statusIsError = false;
        }
        InvalidateRect(_hwnd, nullptr, FALSE);
    }

    void MonitorWindow::ToggleRecording()
    {
        if (_recordingFile != nullptr)
        {
            const std::wstring path = _recordingPath;
            StopRecording();
            _statusMessage = L"Recording stopped: " + path;
            _statusIsError = false;
            InvalidateRect(_hwnd, nullptr, FALSE);
            return;
        }

        std::wstring path;
        if (!ShowSaveFileDialog(
            _hwnd,
            L"Save diagnostics recording",
            TEXT_FILE_FILTER,
            L"txt",
            BuildDefaultFileName(L"diagnostics", L"txt"),
            path))
        {
            return;
        }

        std::wstring error;
        if (!StartRecording(path, error))
        {
            _statusMessage = error;
            _statusIsError = true;
        }
        else
        {
            _statusMessage = L"Recording to " + path;
            _statusIsError = false;
        }
        InvalidateRect(_hwnd, nullptr, FALSE);
    }

    void MonitorWindow::ExportCsvWithDialog()
    {
        std::wstring path;
        if (!ShowSaveFileDialog(
            _hwnd,
            L"Export diagnostics session as CSV",
            CSV_FILE_FILTER,
            L"csv",
            BuildDefaultFileName(L"diagnostics", L"csv"),
            path))
        {
            return;
        }

        std::wstring error;
        if (!ExportCsv(path, error))
        {
            _statusMessage = error;
            _statusIsError = true;
        }
        else
        {
            _statusMessage = L"Exported CSV to " + path;
            _statusIsError = false;
        }
        InvalidateRect(_hwnd, nullptr, FALSE);
    }

    bool MonitorWindow::StartRecording(
        const std::wstring& path,
        std::wstring& error)
    {
        error.clear();
        if (_recordingFile != nullptr)
        {
            error = L"Recording is already running.";
            return false;
        }
        if (path.empty())
        {
            error = L"No recording file selected.";
            return false;
        }

        FILE* file = nullptr;
        if ((_wfopen_s(&file, path.c_str(), L"wb") != 0) ||
            (file == nullptr))
        {
            error = L"Cannot open the recording file: " + path;
            return false;
        }
        _recordingFile = file;
        _recordingPath = path;
        UpdateConnectionUi();
        return true;
    }

    void MonitorWindow::StopRecording()
    {
        CloseRecording();
    }

    bool MonitorWindow::IsRecording() const
    {
        return _recordingFile != nullptr;
    }

    bool MonitorWindow::ExportCsv(
        const std::wstring& path,
        std::wstring& error)
    {
        error.clear();
        if (path.empty())
        {
            error = L"No CSV file selected.";
            return false;
        }

        const std::string csv = DiagnosticsCsvExporter::Export(_model);
        FILE* file = nullptr;
        if ((_wfopen_s(&file, path.c_str(), L"wb") != 0) ||
            (file == nullptr))
        {
            error = L"Cannot open the CSV file: " + path;
            return false;
        }

        static constexpr unsigned char UTF8_BOM[] = { 0xEFu, 0xBBu, 0xBFu };
        bool ok = fwrite(UTF8_BOM, 1u, sizeof(UTF8_BOM), file) ==
            sizeof(UTF8_BOM);
        if (ok)
        {
            ok = fwrite(csv.data(), 1u, csv.size(), file) == csv.size();
        }
        if (fclose(file) != 0)
        {
            ok = false;
        }
        if (!ok)
        {
            error = L"Cannot write the CSV file: " + path;
            return false;
        }
        return true;
    }

    void MonitorWindow::CloseRecording()
    {
        if (_recordingFile != nullptr)
        {
            fclose(_recordingFile);
            _recordingFile = nullptr;
        }
        _recordingPath.clear();
        UpdateConnectionUi();
    }

    void MonitorWindow::AppendRecording(const std::string& bytes)
    {
        if ((_recordingFile == nullptr) || bytes.empty())
        {
            return;
        }

        const size_t written =
            fwrite(bytes.data(), 1u, bytes.size(), _recordingFile);
        const bool ok = (written == bytes.size()) &&
            (fflush(_recordingFile) == 0);
        if (!ok)
        {
            const std::wstring path = _recordingPath;
            CloseRecording();
            _statusMessage = L"Recording stopped: cannot write " + path;
            _statusIsError = true;
        }
    }

    void MonitorWindow::CloseConnection()
    {
        CloseRecording();
        _serialPort.Close();
        _connected = false;
        UpdateConnectionUi();
    }

    void MonitorWindow::UpdateConnectionUi()
    {
        if (_connectButton != nullptr)
        {
            SetWindowTextW(
                _connectButton,
                _connected ? L"Disconnect" : L"Connect");
        }
        if (_portEdit != nullptr)
        {
            EnableWindow(_portEdit, _connected ? FALSE : TRUE);
        }
        if (_requestButton != nullptr)
        {
            EnableWindow(_requestButton, _connected ? TRUE : FALSE);
        }
        if (_recordButton != nullptr)
        {
            SetWindowTextW(
                _recordButton,
                (_recordingFile != nullptr) ? L"Stop record" : L"Record");
            EnableWindow(
                _recordButton,
                ((_connected || (_recordingFile != nullptr)) ? TRUE : FALSE));
        }
        if (_exportButton != nullptr)
        {
            EnableWindow(_exportButton, TRUE);
        }
    }

    void MonitorWindow::EnsureBackBuffer(int width, int height)
    {
        const int wantedWidth = (width > 0) ? width : 1;
        const int wantedHeight = (height > 0) ? height : 1;
        if ((_memDc != nullptr) && (_memBitmap != nullptr) &&
            (_bufferWidth == wantedWidth) && (_bufferHeight == wantedHeight))
        {
            return;
        }

        ReleaseBackBuffer();
        HDC windowDc = GetDC(_hwnd);
        if (windowDc == nullptr)
        {
            return;
        }

        _memDc = CreateCompatibleDC(windowDc);
        _memBitmap = CreateCompatibleBitmap(windowDc, wantedWidth, wantedHeight);
        ReleaseDC(_hwnd, windowDc);
        if ((_memDc == nullptr) || (_memBitmap == nullptr))
        {
            ReleaseBackBuffer();
            return;
        }

        const HGDIOBJ previous = SelectObject(_memDc, _memBitmap);
        if ((previous == nullptr) || (previous == HGDI_ERROR))
        {
            ReleaseBackBuffer();
            return;
        }
        _bufferWidth = wantedWidth;
        _bufferHeight = wantedHeight;
    }

    void MonitorWindow::ReleaseBackBuffer()
    {
        if (_memDc != nullptr)
        {
            DeleteDC(_memDc);
            _memDc = nullptr;
        }
        if (_memBitmap != nullptr)
        {
            DeleteObject(_memBitmap);
            _memBitmap = nullptr;
        }
        _bufferWidth = 0;
        _bufferHeight = 0;
    }

    void MonitorWindow::ReleaseDrawingObjects()
    {
        if (_separatorPen != nullptr)
        {
            DeleteObject(_separatorPen);
            _separatorPen = nullptr;
        }
        if (_graphNormalPen != nullptr)
        {
            DeleteObject(_graphNormalPen);
            _graphNormalPen = nullptr;
        }
        if (_graphWarningPen != nullptr)
        {
            DeleteObject(_graphWarningPen);
            _graphWarningPen = nullptr;
        }
        if (_graphErrorPen != nullptr)
        {
            DeleteObject(_graphErrorPen);
            _graphErrorPen = nullptr;
        }
        if (_graphWarningLinePen != nullptr)
        {
            DeleteObject(_graphWarningLinePen);
            _graphWarningLinePen = nullptr;
        }
        if (_graphErrorLinePen != nullptr)
        {
            DeleteObject(_graphErrorLinePen);
            _graphErrorLinePen = nullptr;
        }
        if (_headingFont != nullptr)
        {
            DeleteObject(_headingFont);
            _headingFont = nullptr;
        }
        if (_bodyFont != nullptr)
        {
            DeleteObject(_bodyFont);
            _bodyFont = nullptr;
        }
        if (_monoFont != nullptr)
        {
            DeleteObject(_monoFont);
            _monoFont = nullptr;
        }
    }

    void MonitorWindow::Draw(HDC dc, int width, int height) const
    {
        RECT full{ 0, 0, width, height };
        FillRect(dc, &full, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        SetBkMode(dc, TRANSPARENT);
        DrawToolbar(dc, width);

        const int top = TOOLBAR_HEIGHT + 10;
        const int bottom = height - MARGIN;
        const int contentWidth = width - (MARGIN * 2);
        if ((contentWidth < 320) || ((bottom - top) < 80))
        {
            return;
        }

        const int leftWidth = (contentWidth * 54) / 100;
        const int leftX = MARGIN;
        const int rightX = leftX + leftWidth + 14;
        const int rightWidth = width - MARGIN - rightX;
        if (rightWidth < 120)
        {
            return;
        }

        const int savedDc = SaveDC(dc);
        IntersectClipRect(dc, 0, top, width, bottom);
        DrawLeftColumn(dc, leftX, top, leftWidth);
        DrawRightColumn(dc, rightX, top, rightWidth, bottom);
        RestoreDC(dc, savedDc);
    }

    void MonitorWindow::DrawToolbar(HDC dc, int width) const
    {
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _bodyFont));
        DrawCell(dc, 12, 12, 72, 20, L"COM port:", COLOR_TEXT);
        DrawCell(dc, 12, 38, 48, 24, L"Level:", COLOR_TEXT);
        DrawCell(dc, 174, 38, 54, 24, L"Source:", COLOR_TEXT);
        DrawCell(dc, 380, 38, 54, 24, L"Search:", COLOR_TEXT);

        COLORREF statusColor = COLOR_MUTED;
        if (_statusIsError)
        {
            statusColor = COLOR_ERROR;
        }
        else if (_connected)
        {
            statusColor = COLOR_OK;
        }
        DrawCell(
            dc,
            632,
            12,
            width - 632 - MARGIN,
            20,
            _statusMessage,
            statusColor);
        SelectObject(dc, previousFont);

        if (_separatorPen != nullptr)
        {
            const HPEN previousPen =
                static_cast<HPEN>(SelectObject(dc, _separatorPen));
            MoveToEx(dc, 0, TOOLBAR_HEIGHT - 1, nullptr);
            LineTo(dc, width, TOOLBAR_HEIGHT - 1);
            SelectObject(dc, previousPen);
        }
    }

    void MonitorWindow::DrawLeftColumn(
        HDC dc,
        int x,
        int y,
        int width) const
    {
        int currentY = y;
        DrawSystem(dc, x, currentY, width);
        currentY += SECTION_GAP;
        DrawTasks(dc, x, currentY, width);
        currentY += SECTION_GAP;
        DrawQueues(dc, x, currentY, width);
        currentY += SECTION_GAP;
        DrawMemory(dc, x, currentY, width);
        currentY += SECTION_GAP;
        DrawApplication(dc, x, currentY, width);
    }

    void MonitorWindow::DrawRightColumn(
        HDC dc,
        int x,
        int y,
        int width,
        int bottom) const
    {
        const int totalHeight = bottom - y;
        if (totalHeight < (HEADER_HEIGHT + ROW_HEIGHT))
        {
            return;
        }

        const int alertsHeaderHeight = HEADER_HEIGHT + ROW_HEIGHT;
        int alertRows = 0;
        const int halfHeight = totalHeight / 2;
        if (halfHeight > alertsHeaderHeight)
        {
            alertRows = (halfHeight - alertsHeaderHeight) / ROW_HEIGHT;
            if (alertRows > ALERT_ROWS)
            {
                alertRows = ALERT_ROWS;
            }
        }

        int currentY = y;
        DrawAlerts(dc, x, currentY, width, alertRows);
        currentY += alertsHeaderHeight + (alertRows * ROW_HEIGHT);
        if ((currentY + SECTION_GAP) >= bottom)
        {
            return;
        }
        currentY += SECTION_GAP;

        const int remainingHeight = bottom - currentY;
        const int minLogsHeight = HEADER_HEIGHT +
            ((MIN_LOG_ROWS + 1) * ROW_HEIGHT);
        const int graphGapsHeight = (GRAPH_COUNT - 1) * GRAPH_GAP;
        int graphHeight = GRAPH_HEIGHT;
        int graphsHeight = (GRAPH_COUNT * graphHeight) + graphGapsHeight;
        if (remainingHeight < (minLogsHeight + SECTION_GAP + graphsHeight))
        {
            const int availableForGraphs =
                remainingHeight - minLogsHeight - SECTION_GAP;
            graphHeight = (availableForGraphs - graphGapsHeight) /
                GRAPH_COUNT;
            if (graphHeight < GRAPH_MIN_HEIGHT)
            {
                DrawLogs(dc, x, currentY, width, bottom);
                return;
            }
            graphsHeight = (GRAPH_COUNT * graphHeight) + graphGapsHeight;
        }

        const int graphsTop = bottom - graphsHeight;
        const int logsBottom = graphsTop - SECTION_GAP;
        DrawLogs(dc, x, currentY, width, logsBottom);
        DrawGraphs(dc, x, graphsTop, width, graphHeight);
    }

    void MonitorWindow::DrawSystem(
        HDC dc,
        int x,
        int& y,
        int width) const
    {
        y = DrawSectionHeader(dc, x, y, width, L"System");
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));
        const auto& facts = _model.GetSystemFacts();
        if (facts.empty())
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                L"No system facts received yet.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            const int columnWidth = (width - 12) / 2;
            size_t index = 0u;
            for (const auto& entry : facts)
            {
                if (index >= MAX_SYSTEM_FACTS)
                {
                    const size_t remaining = facts.size() - MAX_SYSTEM_FACTS;
                    const std::wstring more =
                        L"+ " + std::to_wstring(remaining) + L" more facts";
                    const int row = static_cast<int>(MAX_SYSTEM_FACTS / 2u);
                    DrawCell(
                        dc,
                        x + 6,
                        y + (row * ROW_HEIGHT),
                        width - 12,
                        ROW_HEIGHT,
                        more,
                        COLOR_MUTED);
                    break;
                }

                const int column = static_cast<int>(index % 2u);
                const int row = static_cast<int>(index / 2u);
                const std::wstring text =
                    ToWide(entry.first) + L": " + ToWide(entry.second);
                DrawCell(
                    dc,
                    x + 6 + (column * columnWidth),
                    y + (row * ROW_HEIGHT),
                    columnWidth - 8,
                    ROW_HEIGHT,
                    text,
                    COLOR_TEXT);
                ++index;
            }

            const size_t shown =
                (index < MAX_SYSTEM_FACTS) ? index : MAX_SYSTEM_FACTS;
            const size_t rows = (facts.size() > MAX_SYSTEM_FACTS)
                ? ((MAX_SYSTEM_FACTS / 2u) + 1u)
                : ((shown + 1u) / 2u);
            y += static_cast<int>(rows) * ROW_HEIGHT;
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawTasks(
        HDC dc,
        int x,
        int& y,
        int width) const
    {
        y = DrawSectionHeader(dc, x, y, width, L"Tasks");
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));

        const int colTask = x + 6;
        const int colPriority = colTask + 54;
        const int colCore = colPriority + 40;
        const int colStack = colCore + 40;
        const int colFree = colStack + 76;
        const int colUsed = colFree + 76;
        const int colTime = colUsed + 60;
        const int timeWidth = ((x + width - 6) > colTime)
            ? ((x + width - 6) - colTime)
            : 40;

        DrawCell(dc, colTask, y, 54, ROW_HEIGHT, L"Task", COLOR_MUTED);
        DrawCell(dc, colPriority, y, 40, ROW_HEIGHT, L"Prio", COLOR_MUTED);
        DrawCell(dc, colCore, y, 40, ROW_HEIGHT, L"Core", COLOR_MUTED);
        DrawCell(dc, colStack, y, 76, ROW_HEIGHT, L"Stack B", COLOR_MUTED);
        DrawCell(dc, colFree, y, 76, ROW_HEIGHT, L"Free B", COLOR_MUTED);
        DrawCell(dc, colUsed, y, 60, ROW_HEIGHT, L"Used", COLOR_MUTED);
        DrawCell(dc, colTime, y, timeWidth, ROW_HEIGHT, L"Last", COLOR_MUTED);
        y += ROW_HEIGHT;

        const auto& tasks = _model.GetTasks();
        if (tasks.empty())
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                L"No task data yet.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            for (const auto& entry : tasks)
            {
                const TaskState& task = entry.second;
                const std::wstring priority = task.hasPriority
                    ? std::to_wstring(task.priority)
                    : L"--";
                const std::wstring core = task.hasCore
                    ? std::to_wstring(task.core)
                    : L"--";
                const std::wstring stackTotal = task.hasStackTotal
                    ? std::to_wstring(task.stackTotal)
                    : L"--";
                const std::wstring freeBytes = task.hasStack
                    ? std::to_wstring(task.stackFreeBytes)
                    : L"--";
                const std::wstring used = FormatPercent(task.stackUsagePercent);
                const std::wstring time = task.hasStack
                    ? FormatTimeMs(task.stackTimeMs)
                    : L"--";

                COLORREF usedColor = COLOR_TEXT;
                if (task.stackUsagePercent.has_value())
                {
                    if (*task.stackUsagePercent >=
                        _model.GetThresholds().stackErrorPercent)
                    {
                        usedColor = COLOR_ERROR;
                    }
                    else if (*task.stackUsagePercent >=
                        _model.GetThresholds().stackWarningPercent)
                    {
                        usedColor = COLOR_WARNING;
                    }
                }

                DrawCell(
                    dc,
                    colTask,
                    y,
                    54,
                    ROW_HEIGHT,
                    ToWide(entry.first),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colPriority,
                    y,
                    40,
                    ROW_HEIGHT,
                    priority,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colCore,
                    y,
                    40,
                    ROW_HEIGHT,
                    core,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colStack,
                    y,
                    76,
                    ROW_HEIGHT,
                    stackTotal,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colFree,
                    y,
                    76,
                    ROW_HEIGHT,
                    freeBytes,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colUsed,
                    y,
                    60,
                    ROW_HEIGHT,
                    used,
                    usedColor);
                DrawCell(
                    dc,
                    colTime,
                    y,
                    timeWidth,
                    ROW_HEIGHT,
                    time,
                    COLOR_TEXT);
                y += ROW_HEIGHT;
            }
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawQueues(
        HDC dc,
        int x,
        int& y,
        int width) const
    {
        y = DrawSectionHeader(dc, x, y, width, L"Queues");
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));

        const int colQueue = x + 6;
        const int colTask = colQueue + 58;
        const int colFilled = colTask + 52;
        const int colCapacity = colFilled + 56;
        const int colFill = colCapacity + 52;
        const int colDropped = colFill + 60;
        const int colTime = colDropped + 62;
        const int timeWidth = ((x + width - 6) > colTime)
            ? ((x + width - 6) - colTime)
            : 40;

        DrawCell(dc, colQueue, y, 58, ROW_HEIGHT, L"Queue", COLOR_MUTED);
        DrawCell(dc, colTask, y, 52, ROW_HEIGHT, L"Task", COLOR_MUTED);
        DrawCell(dc, colFilled, y, 56, ROW_HEIGHT, L"Filled", COLOR_MUTED);
        DrawCell(dc, colCapacity, y, 52, ROW_HEIGHT, L"Cap", COLOR_MUTED);
        DrawCell(dc, colFill, y, 60, ROW_HEIGHT, L"Fill", COLOR_MUTED);
        DrawCell(dc, colDropped, y, 62, ROW_HEIGHT, L"Drops", COLOR_MUTED);
        DrawCell(dc, colTime, y, timeWidth, ROW_HEIGHT, L"Time", COLOR_MUTED);
        y += ROW_HEIGHT;

        const auto& queues = _model.GetQueues();
        if (queues.empty())
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                L"No queue data yet.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            for (const auto& entry : queues)
            {
                const QueueState& queue = entry.second;
                const std::wstring filled = queue.hasSample
                    ? std::to_wstring(queue.filled)
                    : L"--";
                const std::wstring capacity = (queue.capacity > 0u)
                    ? std::to_wstring(queue.capacity)
                    : L"--";
                const std::wstring fill = (queue.hasSample &&
                    (queue.capacity > 0u))
                    ? FormatPercent(queue.fillPercent)
                    : L"--";
                const std::wstring dropped = queue.hasSample
                    ? std::to_wstring(queue.dropped)
                    : L"--";
                const std::wstring time = queue.hasSample
                    ? FormatTimeMs(queue.timeMs)
                    : L"--";

                COLORREF fillColor = COLOR_TEXT;
                if (queue.hasSample)
                {
                    const bool full = (queue.capacity > 0u) &&
                        (queue.filled >= queue.capacity);
                    if (full || (queue.dropped > 0u) ||
                        (queue.fillPercent >=
                            _model.GetThresholds().queueErrorPercent))
                    {
                        fillColor = COLOR_ERROR;
                    }
                    else if (queue.fillPercent >=
                        _model.GetThresholds().queueWarningPercent)
                    {
                        fillColor = COLOR_WARNING;
                    }
                }

                DrawCell(
                    dc,
                    colQueue,
                    y,
                    58,
                    ROW_HEIGHT,
                    ToWide(entry.first),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colTask,
                    y,
                    52,
                    ROW_HEIGHT,
                    ToWide(queue.context),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colFilled,
                    y,
                    56,
                    ROW_HEIGHT,
                    filled,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colCapacity,
                    y,
                    52,
                    ROW_HEIGHT,
                    capacity,
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colFill,
                    y,
                    60,
                    ROW_HEIGHT,
                    fill,
                    fillColor);
                DrawCell(
                    dc,
                    colDropped,
                    y,
                    62,
                    ROW_HEIGHT,
                    dropped,
                    (queue.dropped > 0u) ? COLOR_ERROR : COLOR_TEXT);
                DrawCell(
                    dc,
                    colTime,
                    y,
                    timeWidth,
                    ROW_HEIGHT,
                    time,
                    COLOR_TEXT);
                y += ROW_HEIGHT;
            }
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawMemory(
        HDC dc,
        int x,
        int& y,
        int width) const
    {
        y = DrawSectionHeader(dc, x, y, width, L"Memory");
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));
        const MemoryState& memory = _model.GetMemory();
        if (!memory.hasSample)
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                L"No memory data yet.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            const std::wstring line1 =
                L"Free: " + std::to_wstring(memory.heapFree) +
                L" B   Min free: " + std::to_wstring(memory.heapMinFree) +
                L" B   Largest: " +
                std::to_wstring(memory.largestFreeBlock) + L" B";
            std::wstring line2;
            if (memory.hasHeapTotal)
            {
                line2 = L"Total: " + std::to_wstring(memory.heapTotal) +
                    L" B   Used: " + FormatPercent(memory.heapUsagePercent);
            }
            else
            {
                line2 = L"Total: n/a   Used: n/a (no heapTotal fact)";
            }
            line2 += L"   Time: " + FormatTimeMs(memory.timeMs);

            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                line1,
                COLOR_TEXT);
            y += ROW_HEIGHT;
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                line2,
                COLOR_TEXT);
            y += ROW_HEIGHT;
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawApplication(
        HDC dc,
        int x,
        int& y,
        int width) const
    {
        y = DrawSectionHeader(dc, x, y, width, L"Application");
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));
        const auto& application = _model.GetApplication();
        if (!application.has_value())
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                L"No application status yet.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            const std::wstring appName = application->appName.empty()
                ? std::wstring(L"(none)")
                : ToWide(application->appName);
            const std::wstring line = appName +
                L"   State: " +
                ApplicationStateText(application->state) +
                L"   Time in state: " +
                std::to_wstring(application->timeInStateMs) +
                L" ms   Time: " +
                FormatTimeMs(application->timeMs);
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                line,
                COLOR_TEXT);
            y += ROW_HEIGHT;
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawAlerts(
        HDC dc,
        int x,
        int& y,
        int width,
        int maxRows) const
    {
        const auto& alerts = _model.GetAlerts();
        const DiagnosticsFilter filter = GetFilter();
        const bool filterActive = filter.IsActive();
        size_t matchingAlerts = 0u;
        for (const Alert& alert : alerts)
        {
            if (filter.MatchesAlert(alert))
            {
                ++matchingAlerts;
            }
        }
        const std::wstring title = filterActive
            ? (L"Alerts (" + std::to_wstring(matchingAlerts) + L" of " +
                std::to_wstring(alerts.size()) + L")")
            : (L"Alerts (" + std::to_wstring(alerts.size()) + L")");
        y = DrawSectionHeader(dc, x, y, width, title);
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));

        const int colTime = x + 6;
        const int colSeverity = colTime + 100;
        const int colMetric = colSeverity + 64;
        const int colTask = colMetric + 64;
        const int colMessage = colTask + 48;
        const int messageWidth = ((x + width - 6) > colMessage)
            ? ((x + width - 6) - colMessage)
            : 40;

        DrawCell(dc, colTime, y, 100, ROW_HEIGHT, L"Time", COLOR_MUTED);
        DrawCell(
            dc,
            colSeverity,
            y,
            64,
            ROW_HEIGHT,
            L"Severity",
            COLOR_MUTED);
        DrawCell(dc, colMetric, y, 64, ROW_HEIGHT, L"Metric", COLOR_MUTED);
        DrawCell(dc, colTask, y, 48, ROW_HEIGHT, L"Task", COLOR_MUTED);
        DrawCell(
            dc,
            colMessage,
            y,
            messageWidth,
            ROW_HEIGHT,
            L"Message",
            COLOR_MUTED);
        y += ROW_HEIGHT;

        if (maxRows <= 0)
        {
            return;
        }
        if (matchingAlerts == 0u)
        {
            DrawCell(
                dc,
                x + 6,
                y,
                width - 12,
                ROW_HEIGHT,
                filterActive ? L"No matching alerts." : L"No alerts.",
                COLOR_MUTED);
            y += ROW_HEIGHT;
        }
        else
        {
            int shown = 0;
            for (auto it = alerts.rbegin();
                (it != alerts.rend()) && (shown < maxRows);
                ++it)
            {
                const Alert& alert = *it;
                if (!filter.MatchesAlert(alert))
                {
                    continue;
                }
                ++shown;
                const bool isError =
                    alert.severity == EAlertSeverity::Error;
                const COLORREF color = isError ? COLOR_ERROR : COLOR_WARNING;
                DrawCell(
                    dc,
                    colTime,
                    y,
                    100,
                    ROW_HEIGHT,
                    FormatTimeMs(alert.timeMs),
                    COLOR_MUTED);
                DrawCell(
                    dc,
                    colSeverity,
                    y,
                    64,
                    ROW_HEIGHT,
                    isError ? L"Error" : L"Warning",
                    color);
                DrawCell(
                    dc,
                    colMetric,
                    y,
                    64,
                    ROW_HEIGHT,
                    ToWide(alert.metric),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colTask,
                    y,
                    48,
                    ROW_HEIGHT,
                    ToWide(alert.name),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colMessage,
                    y,
                    messageWidth,
                    ROW_HEIGHT,
                    ToWide(alert.message),
                    COLOR_TEXT);
                y += ROW_HEIGHT;
            }
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawLogs(
        HDC dc,
        int x,
        int& y,
        int width,
        int bottom) const
    {
        const auto& logs = _model.GetLogs();
        const DiagnosticsFilter filter = GetFilter();
        const bool filterActive = filter.IsActive();
        size_t matchingLogs = 0u;
        for (const LogEntry& log : logs)
        {
            if (filter.MatchesLog(log))
            {
                ++matchingLogs;
            }
        }
        const std::wstring title = filterActive
            ? (L"Log (" + std::to_wstring(matchingLogs) + L" of " +
                std::to_wstring(logs.size()) + L")")
            : (L"Log (" + std::to_wstring(logs.size()) + L")");
        y = DrawSectionHeader(dc, x, y, width, title);
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));

        const int colTime = x + 6;
        const int colLevel = colTime + 100;
        const int colTask = colLevel + 56;
        const int colText = colTask + 46;
        const int textWidth = ((x + width - 6) > colText)
            ? ((x + width - 6) - colText)
            : 40;

        DrawCell(dc, colTime, y, 100, ROW_HEIGHT, L"Time", COLOR_MUTED);
        DrawCell(dc, colLevel, y, 56, ROW_HEIGHT, L"Level", COLOR_MUTED);
        DrawCell(dc, colTask, y, 46, ROW_HEIGHT, L"Task", COLOR_MUTED);
        DrawCell(dc, colText, y, textWidth, ROW_HEIGHT, L"Text", COLOR_MUTED);
        y += ROW_HEIGHT;

        const int availableHeight = bottom - y;
        const int maxRows = (availableHeight > 0)
            ? (availableHeight / ROW_HEIGHT)
            : 0;
        if (matchingLogs == 0u)
        {
            if (maxRows > 0)
            {
                DrawCell(
                    dc,
                    x + 6,
                    y,
                    width - 12,
                    ROW_HEIGHT,
                    filterActive ? L"No matching log entries."
                        : L"No log entries yet.",
                    COLOR_MUTED);
                y += ROW_HEIGHT;
            }
        }
        else
        {
            int shown = 0;
            for (auto it = logs.rbegin();
                (it != logs.rend()) && (shown < maxRows);
                ++it)
            {
                const LogEntry& log = *it;
                if (!filter.MatchesLog(log))
                {
                    continue;
                }
                ++shown;
                DrawCell(
                    dc,
                    colTime,
                    y,
                    100,
                    ROW_HEIGHT,
                    FormatTimeMs(log.timeMs),
                    COLOR_MUTED);
                DrawCell(
                    dc,
                    colLevel,
                    y,
                    56,
                    ROW_HEIGHT,
                    LogLevelText(log.level),
                    LogLevelColor(log.level));
                DrawCell(
                    dc,
                    colTask,
                    y,
                    46,
                    ROW_HEIGHT,
                    ToWide(log.context),
                    COLOR_TEXT);
                DrawCell(
                    dc,
                    colText,
                    y,
                    textWidth,
                    ROW_HEIGHT,
                    ToWide(log.text),
                    COLOR_TEXT);
                y += ROW_HEIGHT;
            }
        }
        SelectObject(dc, previousFont);
    }

    void MonitorWindow::DrawGraphs(
        HDC dc,
        int x,
        int y,
        int width,
        int graphHeight) const
    {
        const Thresholds& thresholds = _model.GetThresholds();

        const auto& tasks = _model.GetTasks();
        std::vector<GraphSeries> stackSeries;
        for (const auto& entry : tasks)
        {
            if (!entry.second.stackUsagePercentHistory.Empty())
            {
                stackSeries.push_back(GraphSeries{
                    ToWide(entry.first),
                    &entry.second.stackUsagePercentHistory });
            }
        }
        std::wstring stackTitle = L"Stack usage (%)   warn " +
            FormatPercent(thresholds.stackWarningPercent) + L"   error " +
            FormatPercent(thresholds.stackErrorPercent);
        const std::optional<double> stackLatest =
            LatestMaxValue(stackSeries);
        stackTitle += stackLatest.has_value()
            ? (L"   latest max " + FormatPercent(stackLatest))
            : std::wstring(L"   no data yet");
        DrawGraph(
            dc,
            x,
            y,
            width,
            graphHeight,
            stackTitle,
            stackSeries,
            true,
            100.0,
            thresholds.stackWarningPercent,
            thresholds.stackErrorPercent);
        int currentY = y + graphHeight + GRAPH_GAP;

        const auto& queues = _model.GetQueues();
        std::vector<GraphSeries> queueSeries;
        for (const auto& entry : queues)
        {
            if (!entry.second.fillPercentHistory.Empty())
            {
                queueSeries.push_back(GraphSeries{
                    ToWide(entry.first),
                    &entry.second.fillPercentHistory });
            }
        }
        std::wstring queueTitle = L"Queue fill (%)   warn " +
            FormatPercent(thresholds.queueWarningPercent) + L"   error " +
            FormatPercent(thresholds.queueErrorPercent);
        const std::optional<double> queueLatest =
            LatestMaxValue(queueSeries);
        queueTitle += queueLatest.has_value()
            ? (L"   latest max " + FormatPercent(queueLatest))
            : std::wstring(L"   no data yet");
        DrawGraph(
            dc,
            x,
            currentY,
            width,
            graphHeight,
            queueTitle,
            queueSeries,
            true,
            100.0,
            thresholds.queueWarningPercent,
            thresholds.queueErrorPercent);
        currentY += graphHeight + GRAPH_GAP;

        const MemoryState& memory = _model.GetMemory();
        if (memory.hasHeapTotal &&
            !memory.heapUsagePercentHistory.Empty())
        {
            const std::vector<GraphSeries> heapSeries{
                GraphSeries{ L"", &memory.heapUsagePercentHistory } };
            const double heapWarningPercent =
                100.0 - thresholds.heapWarningFreePercent;
            const double heapErrorPercent =
                100.0 - thresholds.heapErrorFreePercent;
            std::wstring heapTitle = L"Heap usage (%)   warn " +
                FormatPercent(heapWarningPercent) + L"   error " +
                FormatPercent(heapErrorPercent);
            heapTitle += L"   latest " +
                FormatPercent(LatestMaxValue(heapSeries));
            DrawGraph(
                dc,
                x,
                currentY,
                width,
                graphHeight,
                heapTitle,
                heapSeries,
                true,
                100.0,
                heapWarningPercent,
                heapErrorPercent);
        }
        else
        {
            std::vector<GraphSeries> heapSeries;
            if (!memory.heapFreeHistory.Empty())
            {
                heapSeries.push_back(GraphSeries{
                    L"", &memory.heapFreeHistory });
            }
            std::wstring heapTitle = L"Heap free (bytes)";
            const std::optional<double> heapLatest =
                LatestMaxValue(heapSeries);
            heapTitle += heapLatest.has_value()
                ? (L"   latest " + FormatBytesCompact(*heapLatest))
                : std::wstring(L"   no data yet");
            DrawGraph(
                dc,
                x,
                currentY,
                width,
                graphHeight,
                heapTitle,
                heapSeries,
                false,
                0.0,
                0.0,
                0.0);
        }
    }

    void MonitorWindow::DrawGraph(
        HDC dc,
        int x,
        int y,
        int width,
        int graphHeight,
        const std::wstring& title,
        const std::vector<GraphSeries>& series,
        bool percent,
        double scaleMax,
        double warningValue,
        double errorValue) const
    {
        const HFONT previousTitleFont =
            static_cast<HFONT>(SelectObject(dc, _bodyFont));
        DrawCell(
            dc,
            x + 6,
            y,
            width - 12 - GRAPH_LABEL_WIDTH,
            GRAPH_TITLE_HEIGHT,
            title,
            COLOR_TEXT);
        SelectObject(dc, previousTitleFont);

        bool hasSamples = false;
        uint64_t minTime = 0u;
        uint64_t maxTime = 0u;
        double highest = 0.0;
        for (const GraphSeries& entry : series)
        {
            const History* history = entry.history;
            if ((history == nullptr) || history->Empty())
            {
                continue;
            }
            const uint64_t firstTime = history->At(0u).timeMs;
            const uint64_t lastTime = history->At(history->Size() - 1u).timeMs;
            if (!hasSamples)
            {
                minTime = firstTime;
                maxTime = lastTime;
            }
            else
            {
                if (firstTime < minTime)
                {
                    minTime = firstTime;
                }
                if (lastTime > maxTime)
                {
                    maxTime = lastTime;
                }
            }
            hasSamples = true;
            for (size_t index = 0u; index < history->Size(); ++index)
            {
                const double value = history->At(index).value;
                if (value > highest)
                {
                    highest = value;
                }
            }
        }

        int plotWidth = width - 12 - GRAPH_LABEL_WIDTH;
        if (plotWidth < 40)
        {
            plotWidth = 40;
        }
        const int plotHeight = (graphHeight - GRAPH_TITLE_HEIGHT -
            GRAPH_LEGEND_HEIGHT) - GRAPH_BOTTOM_PAD;
        const int plotX = x + 6;
        const int plotY = y + GRAPH_TITLE_HEIGHT;

        RECT plotRect{ plotX, plotY, plotX + plotWidth, plotY + plotHeight };
        FillRect(dc, &plotRect, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
        if (_separatorPen != nullptr)
        {
            const HPEN previousPen =
                static_cast<HPEN>(SelectObject(dc, _separatorPen));
            MoveToEx(dc, plotX, plotY, nullptr);
            LineTo(dc, plotX + plotWidth, plotY);
            LineTo(dc, plotX + plotWidth, plotY + plotHeight);
            LineTo(dc, plotX, plotY + plotHeight);
            LineTo(dc, plotX, plotY);
            if (percent)
            {
                const int middleY = plotY + (plotHeight / 2);
                MoveToEx(dc, plotX, middleY, nullptr);
                LineTo(dc, plotX + plotWidth, middleY);
            }
            SelectObject(dc, previousPen);
        }

        if (!hasSamples)
        {
            return;
        }

        double effectiveMax = scaleMax;
        if (effectiveMax <= 0.0)
        {
            effectiveMax = highest;
        }
        if (effectiveMax <= 0.0)
        {
            effectiveMax = 1.0;
        }
        const double safeMax = effectiveMax;

        const auto valueToY = [&](double value) -> int
        {
            double clamped = value;
            if (clamped < 0.0)
            {
                clamped = 0.0;
            }
            if (clamped > safeMax)
            {
                clamped = safeMax;
            }
            return plotY + plotHeight -
                static_cast<int>((clamped / safeMax) *
                    static_cast<double>(plotHeight) + 0.5);
        };

        const bool hasTimeRange = (maxTime > minTime);
        const auto timeToX = [&](uint64_t time) -> int
        {
            if (!hasTimeRange)
            {
                return plotX + (plotWidth / 2);
            }
            const double ratio = static_cast<double>(time - minTime) /
                static_cast<double>(maxTime - minTime);
            return plotX +
                static_cast<int>(ratio * static_cast<double>(plotWidth) + 0.5);
        };

        const auto drawThreshold = [&](double value, HPEN pen)
        {
            if ((pen == nullptr) || (value <= 0.0) || (value >= safeMax))
            {
                return;
            }
            const int lineY = valueToY(value);
            if (lineY <= plotY)
            {
                return;
            }
            const HPEN previousPen =
                static_cast<HPEN>(SelectObject(dc, pen));
            MoveToEx(dc, plotX, lineY, nullptr);
            LineTo(dc, plotX + plotWidth, lineY);
            SelectObject(dc, previousPen);
        };
        drawThreshold(warningValue, _graphWarningLinePen);
        drawThreshold(errorValue, _graphErrorLinePen);

        const auto valueColor = [&](double value) -> COLORREF
        {
            if ((errorValue > 0.0) && (value >= errorValue))
            {
                return COLOR_ERROR;
            }
            if ((warningValue > 0.0) && (value >= warningValue))
            {
                return COLOR_WARNING;
            }
            return COLOR_GRAPH_NORMAL;
        };

        HPEN selectedPen = nullptr;
        const auto selectGraphPen = [&](double value)
        {
            HPEN wanted = _graphNormalPen;
            const COLORREF color = valueColor(value);
            if ((color == COLOR_ERROR) && (_graphErrorPen != nullptr))
            {
                wanted = _graphErrorPen;
            }
            else if ((color == COLOR_WARNING) &&
                (_graphWarningPen != nullptr))
            {
                wanted = _graphWarningPen;
            }
            if (wanted != selectedPen)
            {
                SelectObject(dc, wanted);
                selectedPen = wanted;
            }
        };

        for (const GraphSeries& entry : series)
        {
            const History* history = entry.history;
            if ((history == nullptr) || history->Empty())
            {
                continue;
            }
            if (history->Size() == 1u)
            {
                const HistorySample& sample = history->At(0u);
                selectGraphPen(sample.value);
                const int pointX = timeToX(sample.timeMs);
                const int pointY = valueToY(sample.value);
                MoveToEx(dc, pointX - 2, pointY, nullptr);
                LineTo(dc, pointX + 3, pointY);
                continue;
            }
            for (size_t index = 1u; index < history->Size(); ++index)
            {
                const HistorySample& previous = history->At(index - 1u);
                const HistorySample& current = history->At(index);
                const double value = (previous.value > current.value)
                    ? previous.value
                    : current.value;
                selectGraphPen(value);
                MoveToEx(dc, timeToX(previous.timeMs),
                    valueToY(previous.value), nullptr);
                LineTo(dc, timeToX(current.timeMs), valueToY(current.value));
            }
        }

        const HFONT previousLabelFont =
            static_cast<HFONT>(SelectObject(dc, _monoFont));
        const int labelX = plotX + plotWidth + 4;
        const int labelWidth = width - (labelX - x) - 6;
        const std::wstring topLabel = percent
            ? FormatPercent(safeMax)
            : FormatBytesCompact(safeMax);
        const std::wstring bottomLabel = percent
            ? std::wstring(L"0.0%")
            : std::wstring(L"0 B");
        DrawCell(dc, labelX, plotY - 8, labelWidth, 16, topLabel, COLOR_MUTED);
        DrawCell(dc, labelX, plotY + plotHeight - 8, labelWidth, 16,
            bottomLabel, COLOR_MUTED);

        const int legendY = plotY + plotHeight + 2;
        const int legendRight = x + width - 6;
        const int legendMidY = legendY + (GRAPH_LEGEND_HEIGHT / 2) - 2;
        int legendX = plotX;
        for (const GraphSeries& entry : series)
        {
            if (entry.name.empty() || (entry.history == nullptr) ||
                entry.history->Empty())
            {
                continue;
            }
            const double latestValue = entry.history->Latest().value;
            const std::wstring text = entry.name + L" " +
                (percent ? FormatPercent(latestValue)
                    : FormatBytesCompact(latestValue));
            SIZE extent{};
            if (!GetTextExtentPoint32W(
                dc,
                text.c_str(),
                static_cast<int>(text.size()),
                &extent))
            {
                extent.cx = static_cast<LONG>(text.size()) * 9;
            }
            if ((legendX + 14 + extent.cx) > legendRight)
            {
                break;
            }
            selectGraphPen(latestValue);
            MoveToEx(dc, legendX, legendMidY, nullptr);
            LineTo(dc, legendX + 10, legendMidY);
            DrawCell(
                dc,
                legendX + 14,
                legendY,
                static_cast<int>(extent.cx) + 4,
                GRAPH_LEGEND_HEIGHT - 2,
                text,
                valueColor(latestValue));
            legendX += 14 + static_cast<int>(extent.cx) + 14;
        }
        SelectObject(dc, previousLabelFont);
    }

    int MonitorWindow::DrawSectionHeader(
        HDC dc,
        int x,
        int y,
        int width,
        const std::wstring& title) const
    {
        const HFONT previousFont =
            static_cast<HFONT>(SelectObject(dc, _headingFont));
        DrawCell(dc, x, y, width, HEADER_HEIGHT, title, COLOR_TEXT);
        SelectObject(dc, previousFont);

        if (_separatorPen != nullptr)
        {
            const HPEN previousPen =
                static_cast<HPEN>(SelectObject(dc, _separatorPen));
            MoveToEx(dc, x, y + HEADER_HEIGHT - 3, nullptr);
            LineTo(dc, x + width, y + HEADER_HEIGHT - 3);
            SelectObject(dc, previousPen);
        }
        return y + HEADER_HEIGHT;
    }

    void MonitorWindow::DrawCell(
        HDC dc,
        int x,
        int y,
        int width,
        int height,
        const std::wstring& text,
        COLORREF color) const
    {
        if (width <= 0)
        {
            return;
        }

        SetTextColor(dc, color);
        RECT rect{ x, y, x + width, y + height };
        DrawTextW(
            dc,
            text.c_str(),
            static_cast<int>(text.size()),
            &rect,
            DT_LEFT | DT_SINGLELINE | DT_VCENTER | DT_END_ELLIPSIS |
                DT_NOPREFIX);
    }
}
