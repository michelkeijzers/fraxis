// @file SimulatorTouchRouter.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "ISimulatorCanvas.hpp"
#include "ISimulatorMouseInput.hpp"
#include <vector>

namespace M70
{
    /// @brief Routes pointer events to the interactive simulator components.
    class SimulatorTouchRouter
    {
    public:
        void Add(
            ISimulatorMouseInput& input);

        void OnMouseDown(
            int x,
            int y,
            ISimulatorCanvas& canvas);

        void OnMouseMove(
            int x,
            int y,
            ISimulatorCanvas& canvas);

        void OnMouseUp(
            int x,
            int y,
            ISimulatorCanvas& canvas);

        void Update(
            ISimulatorCanvas& canvas);

    private:
        std::vector<ISimulatorMouseInput*> _inputs;
    };
}
