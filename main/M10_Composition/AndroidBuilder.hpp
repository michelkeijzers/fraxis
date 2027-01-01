// @file AndroidBuilder.hpp
// @author Michel Keijzers
// @copyright 2026
// SPDX-License-Identifier: GPL-3.0-only

#pragma once

#include "Builder.hpp"
#include <filesystem>

namespace M10
{
    /// @brief Composition root for the Android simulator.
    class AndroidBuilder : public Builder
    {
    public:
        /// @brief Creates the builder with the directory for NVS storage.
        explicit AndroidBuilder(
            std::filesystem::path storagePath = "Storage");

        ~AndroidBuilder() = default;

      protected:
        void BuildServicesContext() override;

      private:
        std::filesystem::path _storagePath;
    };
} // namespace M10
