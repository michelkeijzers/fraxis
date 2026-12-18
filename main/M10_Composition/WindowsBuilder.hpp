#pragma once

#include "Builder.hpp"

namespace M10
{
    class WindowsBuilder : public Builder
    {
      public:
        explicit WindowsBuilder() = default;

        ~WindowsBuilder() = default;

      protected:
        void BuildServicesContext() override;
    };
} // namespace M10
