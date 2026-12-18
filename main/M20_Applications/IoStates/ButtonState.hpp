#pragma once

namespace M20::IoStates
{
    class ButtonState
    {
      public:
        ButtonState();

        [[nodiscard]] bool GetState() const;
        void SetState(bool state);

      private:
        bool _state;
    };
} // namespace M20::IoStates
