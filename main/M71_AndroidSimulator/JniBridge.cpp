// @file JniBridge.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

/// @brief JNI entry points for the Android simulator.
/// @details These functions match the Kotlin object
/// com.fraxis.simulator.SimulatorNative with these external functions:
///   nativeInitialize(renderer: Any, storagePath: String): Boolean
///   nativeStart()
///   nativeShutdown()
///   nativeRender()
///   nativeSetViewport(width: Int, height: Int)
///   nativeTouchDown(x: Int, y: Int)
///   nativeTouchMove(x: Int, y: Int)
///   nativeTouchUp(x: Int, y: Int)
///   nativeKeyDown(keyCode: Int)
///   nativeKeyUp(keyCode: Int)

#include "AndroidSimulator.hpp"
#include <jni.h>
#include <string>

namespace
{
    // The simulator engine runs background tasks until the app process ends.
    // Keep one instance so a recreated activity attaches to the same engine.
    M70::AndroidSimulator gSimulator;
}

extern "C"
{
    JNIEXPORT jboolean JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeInitialize(
        JNIEnv* environment,
        jclass, // NOSONAR: JNI signature
        jobject renderer,
        jstring storagePath)
    {
        if ((environment == nullptr) || (renderer == nullptr))
        {
            return JNI_FALSE;
        }

        JavaVM* javaVm = nullptr;
        if ((environment->GetJavaVM(&javaVm) != JNI_OK) ||
            (javaVm == nullptr))
        {
            return JNI_FALSE;
        }

        std::string path = "Storage";
        if (storagePath != nullptr)
        {
            const char* utf = environment->GetStringUTFChars(
                storagePath, nullptr);
            if (utf != nullptr)
            {
                path = utf;
                environment->ReleaseStringUTFChars(storagePath, utf);
            }
            else if (environment->ExceptionCheck())
            {
                environment->ExceptionClear();
                return JNI_FALSE;
            }
        }

        const bool result = gSimulator.Initialize(
            javaVm,
            renderer,
            path);
        return result ? JNI_TRUE : JNI_FALSE;
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeStart(
        JNIEnv*, // NOSONAR: JNI signature
        jclass) // NOSONAR: JNI signature
    {
        gSimulator.Start();
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeShutdown(
        JNIEnv*, // NOSONAR: JNI signature
        jclass) // NOSONAR: JNI signature
    {
        gSimulator.Shutdown();
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeRender(
        JNIEnv*, // NOSONAR: JNI signature
        jclass) // NOSONAR: JNI signature
    {
        gSimulator.Render();
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeSetViewport(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint width,
        jint height)
    {
        gSimulator.SetViewport(width, height);
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeTouchDown(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint x,
        jint y)
    {
        gSimulator.OnTouchDown(x, y);
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeTouchMove(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint x,
        jint y)
    {
        gSimulator.OnTouchMove(x, y);
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeTouchUp(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint x,
        jint y)
    {
        gSimulator.OnTouchUp(x, y);
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeKeyDown(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint keyCode)
    {
        gSimulator.OnKeyDown(keyCode);
    }

    JNIEXPORT void JNICALL
    Java_com_fraxis_simulator_SimulatorNative_nativeKeyUp(
        JNIEnv*, // NOSONAR: JNI signature
        jclass, // NOSONAR: JNI signature
        jint keyCode)
    {
        gSimulator.OnKeyUp(keyCode);
    }
}
