// @file SimulatorNative.kt
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

package com.fraxis.simulator

/// @brief JNI entry points for the native simulator library.
/// @details The function names and signatures match JniBridge.cpp.
object SimulatorNative
{
    init
    {
        System.loadLibrary("fraxis_simulator")
    }

    @JvmStatic
    external fun nativeInitialize(
        renderer: Any,
        storagePath: String): Boolean

    @JvmStatic
    external fun nativeStart()

    @JvmStatic
    external fun nativeShutdown()

    @JvmStatic
    external fun nativeRender()

    @JvmStatic
    external fun nativeSetViewport(
        width: Int,
        height: Int)

    @JvmStatic
    external fun nativeTouchDown(
        x: Int,
        y: Int)

    @JvmStatic
    external fun nativeTouchMove(
        x: Int,
        y: Int)

    @JvmStatic
    external fun nativeTouchUp(
        x: Int,
        y: Int)

    @JvmStatic
    external fun nativeKeyDown(keyCode: Int)

    @JvmStatic
    external fun nativeKeyUp(keyCode: Int)
}
