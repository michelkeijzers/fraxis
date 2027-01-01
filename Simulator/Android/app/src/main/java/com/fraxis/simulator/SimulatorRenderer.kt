// @file SimulatorRenderer.kt
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

package com.fraxis.simulator

import android.content.res.AssetManager
import android.graphics.Canvas
import android.graphics.Color
import android.graphics.Paint
import android.graphics.Path
import android.graphics.RectF
import android.graphics.Typeface
import kotlin.math.ceil
import kotlin.math.max
import kotlin.math.min

/// @brief Draws the simulator on an Android Canvas.
/// @details AndroidCanvas calls these methods through JNI during nativeRender().
/// Calls must happen on the UI thread between beginFrame() and endFrame().
class SimulatorRenderer(assets: AssetManager)
{
    companion object
    {
        const val SIMULATOR_WIDTH = 1150
        const val SIMULATOR_HEIGHT = 700
    }

    private data class FontSpec(
        val typeface: Typeface,
        val textSize: Float,
        val textScaleX: Float = 1.0f)

    private val monospaceBold = Typeface.create(Typeface.MONOSPACE, Typeface.BOLD)

    private val fonts = arrayOf(
        FontSpec(Typeface.create(Typeface.SANS_SERIF, Typeface.NORMAL), 12.0f),
        FontSpec(monospaceBold, 20.0f),
        FontSpec(monospaceBold, 14.0f),
        FontSpec(
            loadFont(
                assets,
                "fonts/DSEG7Classic-Regular.ttf",
                Typeface.create(Typeface.MONOSPACE, Typeface.NORMAL)),
            24.0f,
            0.68f),
        FontSpec(
            loadFont(
                assets,
                "fonts/DSEG7Classic-Bold.ttf",
                monospaceBold),
            28.0f,
            0.74f)
    )

    private val fillPaint = Paint().apply {
        style = Paint.Style.FILL
    }

    private val strokePaint = Paint().apply {
        style = Paint.Style.STROKE
        strokeCap = Paint.Cap.BUTT
    }

    private val textPaint = Paint(Paint.ANTI_ALIAS_FLAG).apply {
        style = Paint.Style.FILL
        textAlign = Paint.Align.LEFT
    }

    private val path = Path()

    private val rect = RectF()

    private var canvas: Canvas? = null

    /// @brief Locks the drawing target for one frame and applies the fit-to-view transform.
    fun beginFrame(canvas: Canvas)
    {
        this.canvas = canvas
        val viewWidth = canvas.width.toFloat()
        val viewHeight = canvas.height.toFloat()
        val scale = min(
            viewWidth / SIMULATOR_WIDTH.toFloat(),
            viewHeight / SIMULATOR_HEIGHT.toFloat())
        val offsetX = (viewWidth - (SIMULATOR_WIDTH * scale)) / 2.0f
        val offsetY = (viewHeight - (SIMULATOR_HEIGHT * scale)) / 2.0f

        canvas.drawColor(Color.BLACK)
        canvas.save()
        canvas.translate(offsetX, offsetY)
        canvas.scale(scale, scale)
    }

    /// @brief Ends the frame transform. Call unlockCanvasAndPost() after this.
    fun endFrame()
    {
        canvas?.restore()
        canvas = null
    }

    fun drawFillRect(
        left: Int,
        top: Int,
        right: Int,
        bottom: Int,
        color: Int)
    {
        val target = canvas ?: return
        fillPaint.color = color
        target.drawRect(
            left.toFloat(),
            top.toFloat(),
            right.toFloat(),
            bottom.toFloat(),
            fillPaint)
    }

    fun drawRect(
        left: Int,
        top: Int,
        right: Int,
        bottom: Int,
        fillColor: Int,
        borderThickness: Int,
        borderColor: Int)
    {
        val target = canvas ?: return
        fillPaint.color = fillColor
        target.drawRect(
            left.toFloat(),
            top.toFloat(),
            right.toFloat(),
            bottom.toFloat(),
            fillPaint)

        val thickness = max(borderThickness, 1)
        val inset = thickness / 2.0f
        if ((right - left > thickness) && (bottom - top > thickness))
        {
            strokePaint.color = borderColor
            strokePaint.strokeWidth = thickness.toFloat()
            target.drawRect(
                left + inset,
                top + inset,
                right - inset,
                bottom - inset,
                strokePaint)
        }
    }

    fun drawFillEllipse(
        left: Int,
        top: Int,
        right: Int,
        bottom: Int,
        color: Int)
    {
        val target = canvas ?: return
        fillPaint.color = color
        rect.set(
            left.toFloat(),
            top.toFloat(),
            right.toFloat(),
            bottom.toFloat())
        target.drawOval(rect, fillPaint)
    }

    fun drawEllipse(
        left: Int,
        top: Int,
        right: Int,
        bottom: Int,
        fillColor: Int,
        borderThickness: Int,
        borderColor: Int)
    {
        val target = canvas ?: return
        fillPaint.color = fillColor
        rect.set(
            left.toFloat(),
            top.toFloat(),
            right.toFloat(),
            bottom.toFloat())
        target.drawOval(rect, fillPaint)

        val thickness = max(borderThickness, 1)
        val inset = thickness / 2.0f
        if ((right - left > thickness) && (bottom - top > thickness))
        {
            strokePaint.color = borderColor
            strokePaint.strokeWidth = thickness.toFloat()
            rect.set(
                left + inset,
                top + inset,
                right - inset,
                bottom - inset)
            target.drawOval(rect, strokePaint)
        }
    }

    fun drawFillPolygon(
        points: IntArray,
        color: Int)
    {
        if (points.size < 6)
        {
            return
        }
        val target = canvas ?: return

        path.reset()
        path.moveTo(points[0].toFloat(), points[1].toFloat())
        var index = 2
        while (index + 1 < points.size)
        {
            path.lineTo(
                points[index].toFloat(),
                points[index + 1].toFloat())
            index += 2
        }
        path.close()
        fillPaint.color = color
        target.drawPath(path, fillPaint)
    }

    fun drawLine(
        x1: Int,
        y1: Int,
        x2: Int,
        y2: Int,
        thickness: Int,
        color: Int)
    {
        val target = canvas ?: return
        strokePaint.color = color
        strokePaint.strokeWidth = max(thickness, 1).toFloat()
        target.drawLine(
            x1.toFloat(),
            y1.toFloat(),
            x2.toFloat(),
            y2.toFloat(),
            strokePaint)
    }

    fun drawText(
        x: Int,
        y: Int,
        text: String,
        font: Int,
        color: Int)
    {
        val target = canvas ?: return
        if (text.isEmpty())
        {
            return
        }
        configureTextPaint(font, color)
        textPaint.textAlign = Paint.Align.LEFT
        target.drawText(
            text,
            x.toFloat(),
            y - textPaint.ascent(),
            textPaint)
    }

    fun drawCenteredText(
        left: Int,
        top: Int,
        right: Int,
        bottom: Int,
        text: String,
        font: Int,
        color: Int)
    {
        val target = canvas ?: return
        if (text.isEmpty())
        {
            return
        }
        configureTextPaint(font, color)
        textPaint.textAlign = Paint.Align.CENTER
        val centerX = (left + right) / 2.0f
        val centerY = (top + bottom) / 2.0f
        val baseline =
            centerY - (textPaint.ascent() + textPaint.descent()) / 2.0f
        target.drawText(text, centerX, baseline, textPaint)
        textPaint.textAlign = Paint.Align.LEFT
    }

    fun measureTextWidth(
        text: String,
        font: Int): Int
    {
        if (text.isEmpty())
        {
            return 0
        }
        configureTextPaint(font, Color.BLACK)
        textPaint.textAlign = Paint.Align.LEFT
        return ceil(textPaint.measureText(text)).toInt()
    }

    private fun configureTextPaint(
        font: Int,
        color: Int)
    {
        val fontIndex = if (font in fonts.indices) font else 0
        val spec = fonts[fontIndex]
        textPaint.typeface = spec.typeface
        textPaint.textSize = spec.textSize
        textPaint.textScaleX = spec.textScaleX
        textPaint.color = color
    }

    private fun loadFont(
        assets: AssetManager,
        assetPath: String,
        fallback: Typeface): Typeface
    {
        return try
        {
            Typeface.createFromAsset(assets, assetPath)
        }
        catch (exception: RuntimeException)
        {
            fallback
        }
    }
}
