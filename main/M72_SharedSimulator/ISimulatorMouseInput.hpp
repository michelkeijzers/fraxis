// @file ISimulatorMouseInput.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../M90_Utilities/Dirty/Dirty.hpp"
#include "ISimulatorCanvas.hpp"

namespace M70
{
    class ISimulatorMouseInput : public M90::Dirty::Dirty
    {
    public:
        ~ISimulatorMouseInput() = default;

        virtual bool HitTest(
            int x,
            int y) = 0;

        virtual void OnMouseDown(
            int x,
            int y) = 0;

        virtual void OnMouseMove(
            int x,
            int y) = 0;

        virtual void OnMouseUp(
            int x,
            int y) = 0;

        virtual void Update(
            ISimulatorCanvas& canvas) = 0;
    };
}
