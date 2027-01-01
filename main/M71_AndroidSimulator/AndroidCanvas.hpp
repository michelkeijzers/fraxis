// @file AndroidCanvas.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M72_SharedSimulator/ISimulatorCanvas.hpp"
#include <jni.h>

namespace M70
{
    /// @brief Implements ISimulatorCanvas by calling drawing methods on a Java object.
    /// @details The renderer object must implement these methods (Kotlin types):
    ///   drawFillRect(left, top, right, bottom, color)
    ///   drawRect(left, top, right, bottom, fillColor, borderThickness, borderColor)
    ///   drawFillEllipse(left, top, right, bottom, color)
    ///   drawEllipse(left, top, right, bottom, fillColor, borderThickness, borderColor)
    ///   drawFillPolygon(points: IntArray, color)
    ///   drawLine(x1, y1, x2, y2, thickness, color)
    ///   drawText(x, y, text: String, font, color)
    ///   drawCenteredText(left, top, right, bottom, text: String, font, color)
    ///   measureTextWidth(text: String, font): Int
    /// Colors are packed as 0xAARRGGBB. Coordinates use simulator coordinates.
    class AndroidCanvas final : public ISimulatorCanvas
    {
    public:
        AndroidCanvas(
            JavaVM* javaVm,
            jobject renderer);

        AndroidCanvas(
            const AndroidCanvas&) = delete;

        AndroidCanvas& operator=(
            const AndroidCanvas&) = delete;

        AndroidCanvas(
            AndroidCanvas&&) = delete;

        AndroidCanvas& operator=(
            AndroidCanvas&&) = delete;

        ~AndroidCanvas() override;

        void FillRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) override;

        void DrawRect(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) override;

        void FillEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor color) override;

        void DrawEllipse(
            int left,
            int top,
            int right,
            int bottom,
            SimulatorColor fillColor,
            int borderThickness,
            SimulatorColor borderColor) override;

        void FillPolygon(
            const SimulatorPoint* points,
            size_t pointCount,
            SimulatorColor color) override;

        void DrawLine(
            int x1,
            int y1,
            int x2,
            int y2,
            int thickness,
            SimulatorColor color) override;

        void DrawText(
            int x,
            int y,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) override;

        void DrawCenteredText(
            int left,
            int top,
            int right,
            int bottom,
            std::string_view text,
            ESimulatorFont font,
            SimulatorColor color) override;

        int MeasureTextWidth(
            std::string_view text,
            ESimulatorFont font) override;

    private:
        JNIEnv* GetEnvironment() const;

        bool ResolveMethods(
            JNIEnv* environment);

        JavaVM* _javaVm;

        jobject _renderer;

        jclass _rendererClass;

        jmethodID _fillRectMethod;

        jmethodID _drawRectMethod;

        jmethodID _fillEllipseMethod;

        jmethodID _drawEllipseMethod;

        jmethodID _fillPolygonMethod;

        jmethodID _drawLineMethod;

        jmethodID _drawTextMethod;

        jmethodID _drawCenteredTextMethod;

        jmethodID _measureTextWidthMethod;

        bool _ready;
    };
}
