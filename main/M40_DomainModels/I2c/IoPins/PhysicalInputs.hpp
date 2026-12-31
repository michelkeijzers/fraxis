// @file PhysicalInputs.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "../../../M30_Messages/Types.hpp"
#include "../../../M90_Utilities/Dirty/Dirty.hpp"
#include <array>
#include <cstddef>
#include <cstdint>

namespace M50::I2c
{
    class IMcp23017DeviceModel;
}

namespace M40::I2c
{
    /// @brief Raw, active-high states of the physical MCP23017 button inputs.
    class PhysicalInputs
    {
    public:
        static constexpr std::size_t NUMBER_OF_INPUTS =
            static_cast<std::size_t>(M30::Types::EInputId::Last);

        PhysicalInputs() = default;

        PhysicalInputs(const PhysicalInputs&) = delete;
        PhysicalInputs& operator=(const PhysicalInputs&) = delete;
        PhysicalInputs(PhysicalInputs&&) = delete;
        PhysicalInputs& operator=(PhysicalInputs&&) = delete;

        ~PhysicalInputs() = default;

        void UpdateInputs(M50::I2c::IMcp23017DeviceModel& mcp23017DeviceModel);

        [[nodiscard]] bool GetState(M30::Types::EInputId id) const;

        [[nodiscard]] M90::Dirty::Dirty& GetStateDirty(
            M30::Types::EInputId id);

    private:
        std::array<bool, NUMBER_OF_INPUTS> _states{};
        std::array<M90::Dirty::Dirty, NUMBER_OF_INPUTS> _dirty{};
    };
}
