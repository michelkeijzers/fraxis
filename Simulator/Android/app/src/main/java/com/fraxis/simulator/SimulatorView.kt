// @file SimulatorView.kt
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

package com.fraxis.simulator

import android.content.Context
import android.graphics.Canvas
import android.view.Choreographer
import android.view.MotionEvent
import android.view.SurfaceHolder
import android.view.SurfaceView

/// @brief SurfaceView that draws the simulator each frame and sends touch input.
class SimulatorView(
    context: Context) : SurfaceView(context), SurfaceHolder.Callback
{
    val renderer = SimulatorRenderer(context.assets)

    private val choreographer = Choreographer.getInstance()

    private var frameScheduled = false

    private var surfaceReady = false

    private val frameCallback = object : Choreographer.FrameCallback
    {
        override fun doFrame(frameTimeNanos: Long)
        {
            frameScheduled = false
            if (!surfaceReady)
            {
                return
            }
            if (!holder.surface.isValid)
            {
                scheduleFrame()
                return
            }

            var canvas: Canvas? = null
            try
            {
                canvas = holder.lockCanvas()
                if (canvas != null)
                {
                    renderer.beginFrame(canvas)
                    try
                    {
                        SimulatorNative.nativeRender()
                    }
                    finally
                    {
                        renderer.endFrame()
                    }
                }
            }
            catch (exception: IllegalStateException)
            {
                // The surface was destroyed while drawing.
            }
            catch (exception: IllegalArgumentException)
            {
                // The surface is not ready for drawing.
            }
            finally
            {
                if (canvas != null)
                {
                    try
                    {
                        holder.unlockCanvasAndPost(canvas)
                    }
                    catch (exception: IllegalStateException)
                    {
                        // The surface was already destroyed.
                    }
                }
            }
            scheduleFrame()
        }
    }

    init
    {
        holder.addCallback(this)
        keepScreenOn = true
    }

    override fun surfaceCreated(holder: SurfaceHolder)
    {
        surfaceReady = true
        scheduleFrame()
    }

    override fun surfaceChanged(
        holder: SurfaceHolder,
        format: Int,
        width: Int,
        height: Int)
    {
        SimulatorNative.nativeSetViewport(width, height)
        surfaceReady = true
        scheduleFrame()
    }

    override fun surfaceDestroyed(holder: SurfaceHolder)
    {
        surfaceReady = false
        frameScheduled = false
        choreographer.removeFrameCallback(frameCallback)
    }

    override fun onTouchEvent(event: MotionEvent): Boolean
    {
        val x = event.x.toInt()
        val y = event.y.toInt()
        when (event.actionMasked)
        {
            MotionEvent.ACTION_DOWN ->
            {
                SimulatorNative.nativeTouchDown(x, y)
                return true
            }

            MotionEvent.ACTION_MOVE ->
                SimulatorNative.nativeTouchMove(x, y)

            MotionEvent.ACTION_UP ->
                SimulatorNative.nativeTouchUp(x, y)

            MotionEvent.ACTION_CANCEL ->
                SimulatorNative.nativeTouchUp(x, y)
        }
        return true
    }

    private fun scheduleFrame()
    {
        if (!frameScheduled && surfaceReady)
        {
            frameScheduled = true
            choreographer.postFrameCallback(frameCallback)
        }
    }
}
