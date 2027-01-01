// @file SimulatorActivity.kt
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

package com.fraxis.simulator

import android.app.Activity
import android.os.Bundle
import android.view.KeyEvent

/// @brief Main activity for the Android simulator.
class SimulatorActivity : Activity()
{
    private lateinit var simulatorView: SimulatorView

    override fun onCreate(savedInstanceState: Bundle?)
    {
        super.onCreate(savedInstanceState)

        simulatorView = SimulatorView(this)
        setContentView(simulatorView)

        val storagePath = filesDir.absolutePath
        if (!SimulatorNative.nativeInitialize(
                simulatorView.renderer,
                storagePath))
        {
            finish()
            return
        }
        SimulatorNative.nativeStart()
    }

    override fun onDestroy()
    {
        SimulatorNative.nativeShutdown()
        super.onDestroy()
    }

    override fun dispatchKeyEvent(event: KeyEvent): Boolean
    {
        if ((event.keyCode == KeyEvent.KEYCODE_VOLUME_UP) ||
            (event.keyCode == KeyEvent.KEYCODE_VOLUME_DOWN) ||
            (event.keyCode == KeyEvent.KEYCODE_VOLUME_MUTE))
        {
            return super.dispatchKeyEvent(event)
        }

        when (event.action)
        {
            KeyEvent.ACTION_DOWN ->
            {
                if (event.repeatCount == 0)
                {
                    SimulatorNative.nativeKeyDown(event.keyCode)
                }
                return true
            }

            KeyEvent.ACTION_UP ->
            {
                SimulatorNative.nativeKeyUp(event.keyCode)
                return true
            }
        }
        return super.dispatchKeyEvent(event)
    }
}
