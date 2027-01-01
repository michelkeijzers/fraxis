// @file AndroidCanvas.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "AndroidCanvas.hpp"
#include <string>
#include <vector>

namespace
{
    jint ToAndroidColor(
        M70::SimulatorColor color)
    {
        const uint32_t packed = 0xFF000000u |
            (static_cast<uint32_t>(color.red) << 16) |
            (static_cast<uint32_t>(color.green) << 8) |
            static_cast<uint32_t>(color.blue);
        return static_cast<jint>(packed);
    }

    jmethodID FindMethod(
        JNIEnv* environment,
        jclass javaClass,
        const char* name,
        const char* signature)
    {
        const jmethodID methodId =
            environment->GetMethodID(javaClass, name, signature);
        if (environment->ExceptionCheck())
        {
            environment->ExceptionClear();
            return nullptr;
        }
        return methodId;
    }

    void ClearException(
        JNIEnv* environment)
    {
        if (environment->ExceptionCheck())
        {
            environment->ExceptionClear();
        }
    }

    jstring CreateJavaString(
        JNIEnv* environment,
        std::string_view text)
    {
        const std::string copy(text);
        const jstring javaString =
            environment->NewStringUTF(copy.c_str());
        if (environment->ExceptionCheck())
        {
            environment->ExceptionClear();
            return nullptr;
        }
        return javaString;
    }
}

namespace M70
{
    AndroidCanvas::AndroidCanvas(
        JavaVM* javaVm,
        jobject renderer)
    :
        _javaVm(javaVm),
        _renderer(nullptr),
        _rendererClass(nullptr),
        _fillRectMethod(nullptr),
        _drawRectMethod(nullptr),
        _fillEllipseMethod(nullptr),
        _drawEllipseMethod(nullptr),
        _fillPolygonMethod(nullptr),
        _drawLineMethod(nullptr),
        _drawTextMethod(nullptr),
        _drawCenteredTextMethod(nullptr),
        _measureTextWidthMethod(nullptr),
        _ready(false)
    {
        if ((_javaVm == nullptr) || (renderer == nullptr))
        {
            return;
        }

        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        _renderer = environment->NewGlobalRef(renderer);
        if (_renderer == nullptr)
        {
            ClearException(environment);
            return;
        }

        const jclass localClass = environment->GetObjectClass(_renderer);
        if (localClass == nullptr)
        {
            ClearException(environment);
            return;
        }
        _rendererClass = static_cast<jclass>(
            environment->NewGlobalRef(localClass));
        environment->DeleteLocalRef(localClass);
        if (_rendererClass == nullptr)
        {
            ClearException(environment);
            return;
        }

        _ready = ResolveMethods(environment);
    }

    AndroidCanvas::~AndroidCanvas()
    {
        if (_javaVm == nullptr)
        {
            return;
        }

        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        if (_renderer != nullptr)
        {
            environment->DeleteGlobalRef(_renderer);
            _renderer = nullptr;
        }
        if (_rendererClass != nullptr)
        {
            environment->DeleteGlobalRef(_rendererClass);
            _rendererClass = nullptr;
        }
    }

    JNIEnv* AndroidCanvas::GetEnvironment() const
    {
        if (_javaVm == nullptr)
        {
            return nullptr;
        }

        JNIEnv* environment = nullptr;
        if (_javaVm->GetEnv(
            reinterpret_cast<void**>(&environment),
            JNI_VERSION_1_6) != JNI_OK)
        {
            if (_javaVm->AttachCurrentThread(
                &environment, nullptr) != JNI_OK)
            {
                return nullptr;
            }
        }
        return environment;
    }

    bool AndroidCanvas::ResolveMethods(
        JNIEnv* environment)
    {
        _fillRectMethod = FindMethod(
            environment, _rendererClass, "drawFillRect", "(IIIII)V");
        _drawRectMethod = FindMethod(
            environment, _rendererClass, "drawRect", "(IIIIIII)V");
        _fillEllipseMethod = FindMethod(
            environment, _rendererClass, "drawFillEllipse", "(IIIII)V");
        _drawEllipseMethod = FindMethod(
            environment, _rendererClass, "drawEllipse", "(IIIIIII)V");
        _fillPolygonMethod = FindMethod(
            environment, _rendererClass, "drawFillPolygon", "([II)V");
        _drawLineMethod = FindMethod(
            environment, _rendererClass, "drawLine", "(IIIIII)V");
        _drawTextMethod = FindMethod(
            environment, _rendererClass, "drawText",
            "(IILjava/lang/String;II)V");
        _drawCenteredTextMethod = FindMethod(
            environment, _rendererClass, "drawCenteredText",
            "(IIIILjava/lang/String;II)V");
        _measureTextWidthMethod = FindMethod(
            environment, _rendererClass, "measureTextWidth",
            "(Ljava/lang/String;I)I");

        return (_fillRectMethod != nullptr) &&
            (_drawRectMethod != nullptr) &&
            (_fillEllipseMethod != nullptr) &&
            (_drawEllipseMethod != nullptr) &&
            (_fillPolygonMethod != nullptr) &&
            (_drawLineMethod != nullptr) &&
            (_drawTextMethod != nullptr) &&
            (_drawCenteredTextMethod != nullptr) &&
            (_measureTextWidthMethod != nullptr);
    }

    void AndroidCanvas::FillRect(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor color)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        environment->CallVoidMethod(
            _renderer,
            _fillRectMethod,
            static_cast<jint>(left),
            static_cast<jint>(top),
            static_cast<jint>(right),
            static_cast<jint>(bottom),
            ToAndroidColor(color));
        ClearException(environment);
    }

    void AndroidCanvas::DrawRect(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor fillColor,
        int borderThickness,
        SimulatorColor borderColor)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        environment->CallVoidMethod(
            _renderer,
            _drawRectMethod,
            static_cast<jint>(left),
            static_cast<jint>(top),
            static_cast<jint>(right),
            static_cast<jint>(bottom),
            ToAndroidColor(fillColor),
            static_cast<jint>(borderThickness),
            ToAndroidColor(borderColor));
        ClearException(environment);
    }

    void AndroidCanvas::FillEllipse(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor color)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        environment->CallVoidMethod(
            _renderer,
            _fillEllipseMethod,
            static_cast<jint>(left),
            static_cast<jint>(top),
            static_cast<jint>(right),
            static_cast<jint>(bottom),
            ToAndroidColor(color));
        ClearException(environment);
    }

    void AndroidCanvas::DrawEllipse(
        int left,
        int top,
        int right,
        int bottom,
        SimulatorColor fillColor,
        int borderThickness,
        SimulatorColor borderColor)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        environment->CallVoidMethod(
            _renderer,
            _drawEllipseMethod,
            static_cast<jint>(left),
            static_cast<jint>(top),
            static_cast<jint>(right),
            static_cast<jint>(bottom),
            ToAndroidColor(fillColor),
            static_cast<jint>(borderThickness),
            ToAndroidColor(borderColor));
        ClearException(environment);
    }

    void AndroidCanvas::FillPolygon(
        const SimulatorPoint* points,
        size_t pointCount,
        SimulatorColor color)
    {
        if (!_ready || (points == nullptr) || (pointCount < 3))
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        std::vector<jint> coordinates;
        coordinates.reserve(pointCount * 2);
        for (size_t index = 0; index < pointCount; ++index)
        {
            coordinates.push_back(static_cast<jint>(points[index].x));
            coordinates.push_back(static_cast<jint>(points[index].y));
        }

        const jintArray javaPoints = environment->NewIntArray(
            static_cast<jsize>(coordinates.size()));
        if (javaPoints == nullptr)
        {
            ClearException(environment);
            return;
        }
        environment->SetIntArrayRegion(
            javaPoints,
            0,
            static_cast<jsize>(coordinates.size()),
            coordinates.data());
        environment->CallVoidMethod(
            _renderer,
            _fillPolygonMethod,
            javaPoints,
            ToAndroidColor(color));
        ClearException(environment);
        environment->DeleteLocalRef(javaPoints);
    }

    void AndroidCanvas::DrawLine(
        int x1,
        int y1,
        int x2,
        int y2,
        int thickness,
        SimulatorColor color)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        environment->CallVoidMethod(
            _renderer,
            _drawLineMethod,
            static_cast<jint>(x1),
            static_cast<jint>(y1),
            static_cast<jint>(x2),
            static_cast<jint>(y2),
            static_cast<jint>(thickness),
            ToAndroidColor(color));
        ClearException(environment);
    }

    void AndroidCanvas::DrawText(
        int x,
        int y,
        std::string_view text,
        ESimulatorFont font,
        SimulatorColor color)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        const jstring javaText = CreateJavaString(environment, text);
        if (javaText == nullptr)
        {
            return;
        }
        environment->CallVoidMethod(
            _renderer,
            _drawTextMethod,
            static_cast<jint>(x),
            static_cast<jint>(y),
            javaText,
            static_cast<jint>(font),
            ToAndroidColor(color));
        ClearException(environment);
        environment->DeleteLocalRef(javaText);
    }

    void AndroidCanvas::DrawCenteredText(
        int left,
        int top,
        int right,
        int bottom,
        std::string_view text,
        ESimulatorFont font,
        SimulatorColor color)
    {
        if (!_ready)
        {
            return;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return;
        }

        const jstring javaText = CreateJavaString(environment, text);
        if (javaText == nullptr)
        {
            return;
        }
        environment->CallVoidMethod(
            _renderer,
            _drawCenteredTextMethod,
            static_cast<jint>(left),
            static_cast<jint>(top),
            static_cast<jint>(right),
            static_cast<jint>(bottom),
            javaText,
            static_cast<jint>(font),
            ToAndroidColor(color));
        ClearException(environment);
        environment->DeleteLocalRef(javaText);
    }

    int AndroidCanvas::MeasureTextWidth(
        std::string_view text,
        ESimulatorFont font)
    {
        if (!_ready)
        {
            return 0;
        }
        JNIEnv* environment = GetEnvironment();
        if (environment == nullptr)
        {
            return 0;
        }

        const jstring javaText = CreateJavaString(environment, text);
        if (javaText == nullptr)
        {
            return 0;
        }
        const jint width = environment->CallIntMethod(
            _renderer,
            _measureTextWidthMethod,
            javaText,
            static_cast<jint>(font));
        const bool failed = environment->ExceptionCheck() != 0;
        if (failed)
        {
            environment->ExceptionClear();
        }
        environment->DeleteLocalRef(javaText);
        if (failed || (width < 0))
        {
            return 0;
        }
        return static_cast<int>(width);
    }
}
