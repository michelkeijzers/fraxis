// @file SimulatorActivity.kt
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

package com.fraxis.simulator

import android.app.Activity
import android.os.Build
import android.os.Bundle
import android.view.KeyEvent
import android.view.View
import android.view.WindowInsets
import android.view.WindowInsetsController

/// @brief Main activity for the Android simulator.
class SimulatorActivity : Activity()
{
    private lateinit var simulatorView: SimulatorView

    override fun onCreate(savedInstanceState: Bundle?)
    {
        super.onCreate(savedInstanceState)

        simulatorView = SimulatorView(this)
        setContentView(simulatorView)
        hideSystemBars()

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

    override fun onWindowFocusChanged(hasFocus: Boolean)
    {
        super.onWindowFocusChanged(hasFocus)
        if (hasFocus)
        {
            hideSystemBars()
        }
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

    private fun hideSystemBars()
    {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R)
        {
            window.setDecorFitsSystemWindows(false)
            val controller = window.insetsController ?: return
            controller.hide(WindowInsets.Type.systemBars())
            controller.systemBarsBehavior =
                WindowInsetsController.BEHAVIOR_SHOW_TRANSIENT_BARS_BY_SWIPE
        }
        else
        {
            @Suppress("DEPRECATION")
            window.decorView.systemUiVisibility = (
                View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY or
                View.SYSTEM_UI_FLAG_FULLSCREEN or
                View.SYSTEM_UI_FLAG_HIDE_NAVIGATION or
                View.SYSTEM_UI_FLAG_LAYOUT_STABLE or
                View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN or
                View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION)
        }
    }
}
