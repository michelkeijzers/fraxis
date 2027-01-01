// @file SimulatorTouchRouter.cpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#include "SimulatorTouchRouter.hpp"

namespace M70
{
    void SimulatorTouchRouter::Add(
        ISimulatorMouseInput& input)
    {
        _inputs.emplace_back(&input);
    }

    void SimulatorTouchRouter::OnMouseDown(
        int x,
        int y,
        ISimulatorCanvas& canvas)
    {
        for (auto* input : _inputs)
        {
            input->OnMouseDown(x, y);
            input->Update(canvas);
        }
    }

    void SimulatorTouchRouter::OnMouseMove(
        int x,
        int y,
        ISimulatorCanvas& canvas)
    {
        for (auto* input : _inputs)
        {
            input->OnMouseMove(x, y);
            input->Update(canvas);
        }
    }

    void SimulatorTouchRouter::OnMouseUp(
        int x,
        int y,
        ISimulatorCanvas& canvas)
    {
        for (auto* input : _inputs)
        {
            input->OnMouseUp(x, y);
            input->Update(canvas);
        }
    }

    void SimulatorTouchRouter::Update(
        ISimulatorCanvas& canvas)
    {
        for (auto* input : _inputs)
        {
            input->Update(canvas);
        }
    }
}
