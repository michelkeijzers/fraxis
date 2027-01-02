// @file AndroidSimulator.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "AndroidInputMapper.hpp"
#include <jni.h>
#include <filesystem>
#include <memory>

namespace M00
{
    class Orchestrator;
}

namespace M10
{
    class AndroidBuilder;
}

namespace M70
{
    class AndroidAudioOutput;
    class AndroidCanvas;
    class SimulatorScreen;
}

namespace M70
{
    /// @brief Owns the Android simulator view, audio and input handling.
    /// @details The JNI entry points in JniBridge.cpp call this class. The
    /// Kotlin side must call Render from its frame callback (for example
    /// Choreographer) and pass the view size with SetViewport.
    class AndroidSimulator
    {
    public:
        AndroidSimulator();

        AndroidSimulator(
            const AndroidSimulator&) = delete;

        AndroidSimulator& operator=(
            const AndroidSimulator&) = delete;

        AndroidSimulator(
            AndroidSimulator&&) = delete;

        AndroidSimulator& operator=(
            AndroidSimulator&&) = delete;

        ~AndroidSimulator();

        /// @brief Prepares the simulator and attaches the Java renderer.
        /// @details The first call builds the engine. Later calls after
        /// Shutdown reuse the engine and attach a new renderer.
        bool Initialize(
            JavaVM* javaVm,
            jobject renderer,
            const std::filesystem::path& storagePath);

        /// @brief Starts the emulated machine tasks. Safe to call more than once.
        void Start();

        /// @brief Detaches the renderer, screen and audio. The engine tasks
        /// keep running so a recreated activity can attach again.
        void Shutdown();

        void Render();

        void SetViewport(
            int width,
            int height);

        void OnTouchDown(
            int viewX,
            int viewY);

        void OnTouchMove(
            int viewX,
            int viewY);

        void OnTouchUp(
            int viewX,
            int viewY);

        void OnKeyDown(
            int androidKeyCode);

        void OnKeyUp(
            int androidKeyCode);

    private:
        enum class ETouchAction
        {
            Down,
            Move,
            Up
        };

        void EnsureEngine(
            const std::filesystem::path& storagePath);

        void HandleTouch(
            ETouchAction action,
            int viewX,
            int viewY);

        /// @brief Engine objects live for the whole app process because the
        /// emulated tasks run until the process ends. They are not deleted.
        M10::AndroidBuilder* _builder;

        M00::Orchestrator* _orchestrator;

        std::unique_ptr<AndroidAudioOutput> _audioOutput;

        std::unique_ptr<AndroidCanvas> _canvas;

        std::unique_ptr<SimulatorScreen> _screen;

        AndroidInputMapper _inputMapper;

        bool _tasksStarted;
    };
}
