#pragma once

#include <memory>

namespace M20
{
    class ApplicationsTask;
}

namespace M10::Applications
{
    class ApplicationsContext
    {
      public:
        ApplicationsContext();

        ~ApplicationsContext();

        void Initialize();

        M20::ApplicationsTask &GetTask();

        void SetTask(std::unique_ptr<M20::ApplicationsTask> task);

      private:
        std::unique_ptr<M20::ApplicationsTask> _task;
    };
} // namespace M10::Applications
