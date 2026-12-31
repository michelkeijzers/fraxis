// @file MonitorWindow.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "SerialPort.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsFilter.hpp"
#include "M78_DiagnosticsMonitor/DiagnosticsModel.hpp"

#include <Windows.h>

#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace M78
{
    /// @brief One line in a graph, with the name shown in the legend.
    /// @details An empty name hides the entry from the legend.
    struct GraphSeries
    {
        std::wstring name;
        const History* history = nullptr;
    };

    /// @brief First GDI window of the PC diagnostics monitor.
    /// @details Shows the connection controls and the latest received values.
    /// A timer reads bytes from SerialPort, feeds DiagnosticsModel and
    /// repaints the window from a memory bitmap.
    class MonitorWindow
    {
    public:
        explicit MonitorWindow(HINSTANCE instance);
        ~MonitorWindow();

        MonitorWindow(const MonitorWindow&) = delete;
        MonitorWindow& operator=(const MonitorWindow&) = delete;
        MonitorWindow(MonitorWindow&&) = delete;
        MonitorWindow& operator=(MonitorWindow&&) = delete;

        /// @brief Registers the window class, creates the window and shows it.
        bool Create(int showCommand);

        HWND GetHwnd() const;

        /// @brief Starts writing received bytes to a stream file.
        /// @param path File to create or overwrite.
        /// @param error Error text in English when the file cannot be opened.
        /// @return True when recording started.
        bool StartRecording(const std::wstring& path, std::wstring& error);

        /// @brief Stops recording and closes the stream file.
        void StopRecording();

        /// @return True while received bytes are written to a file.
        bool IsRecording() const;

        /// @brief Writes the current session as CSV text.
        /// @param path File to create or overwrite.
        /// @param error Error text in English when the file cannot be written.
        /// @return True when the file was written.
        bool ExportCsv(const std::wstring& path, std::wstring& error);

    private:
        static LRESULT CALLBACK WindowProc(
            HWND hWnd,
            UINT message,
            WPARAM wParam,
            LPARAM lParam);

        LRESULT HandleMessage(
            HWND hWnd,
            UINT message,
            WPARAM wParam,
            LPARAM lParam);
        bool OnCreate();
        void OnDestroy();
        void OnPaint();
        void OnTimer();
        void OnCommand(WPARAM wParam);

        void ToggleConnection();
        void SendBootFactsRequest();
        void ToggleRecording();
        void ExportCsvWithDialog();
        void ResetFilters();
        DiagnosticsFilter GetFilter() const;
        void CloseConnection();
        void UpdateConnectionUi();
        void CloseRecording();
        void AppendRecording(const std::string& bytes);
        void EnsureBackBuffer(int width, int height);
        void ReleaseBackBuffer();
        void ReleaseDrawingObjects();

        void Draw(HDC dc, int width, int height) const;
        void DrawToolbar(HDC dc, int width) const;
        void DrawLeftColumn(HDC dc, int x, int y, int width) const;
        void DrawRightColumn(
            HDC dc,
            int x,
            int y,
            int width,
            int bottom) const;
        void DrawSystem(HDC dc, int x, int& y, int width) const;
        void DrawTasks(HDC dc, int x, int& y, int width) const;
        void DrawQueues(HDC dc, int x, int& y, int width) const;
        void DrawMemory(HDC dc, int x, int& y, int width) const;
        void DrawApplication(HDC dc, int x, int& y, int width) const;
        void DrawAlerts(
            HDC dc,
            int x,
            int& y,
            int width,
            int maxRows) const;
        void DrawLogs(
            HDC dc,
            int x,
            int& y,
            int width,
            int bottom) const;
        void DrawGraphs(
            HDC dc,
            int x,
            int y,
            int width,
            int graphHeight) const;
        void DrawGraph(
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
            double errorValue) const;
        int DrawSectionHeader(
            HDC dc,
            int x,
            int y,
            int width,
            const std::wstring& title) const;
        void DrawCell(
            HDC dc,
            int x,
            int y,
            int width,
            int height,
            const std::wstring& text,
            COLORREF color) const;

        HINSTANCE _instance;
        HWND _hwnd = nullptr;
        HWND _portEdit = nullptr;
        HWND _connectButton = nullptr;
        HWND _requestButton = nullptr;
        HWND _recordButton = nullptr;
        HWND _exportButton = nullptr;
        HWND _levelCombo = nullptr;
        HWND _sourceEdit = nullptr;
        HWND _searchEdit = nullptr;
        HWND _clearFilterButton = nullptr;

        HFONT _headingFont = nullptr;
        HFONT _bodyFont = nullptr;
        HFONT _monoFont = nullptr;
        HPEN _separatorPen = nullptr;
        HPEN _graphNormalPen = nullptr;
        HPEN _graphWarningPen = nullptr;
        HPEN _graphErrorPen = nullptr;
        HPEN _graphWarningLinePen = nullptr;
        HPEN _graphErrorLinePen = nullptr;

        HDC _memDc = nullptr;
        HBITMAP _memBitmap = nullptr;
        int _bufferWidth = 0;
        int _bufferHeight = 0;

        DiagnosticsModel _model;
        uint64_t _handledResetCount = 0u;
        SerialPort _serialPort;
        bool _connected = false;
        bool _statusIsError = false;
        std::wstring _statusMessage;
        FILE* _recordingFile = nullptr;
        std::wstring _recordingPath;
    };
}
