//#include "TasksBuilder.hpp"
//#include "../Context/Context.hpp"
//#include "../Context/ServicesContext.hpp"
//#include "../../M00_System/Tasks/I2cTask.hpp"
//#include "../../M00_System/Tasks/SpiTask.hpp"
//#include "../../M00_System/Queues/DiagnosticsQueueWriter.hpp"
//#include "../../M81_RtosServices/Rtos/Rtos.hpp"
//
//#include <memory>
//
//TasksBuilder::TasksBuilder(
//    Context& context)
//: 
//    _context(context) 
//{
//    // No actions required.
//}
//
//void TasksBuilder::BuildTasksContext(
//    M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
//    M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
//    M90::Assert::IAssert& assert,
//    M90::Log::ILog& log)
//{
//    auto i2cTask = CreateI2cTask(
//        i2cOutputQueueReader,
//        i2cTaskDeviceDriversDelegate,
//        assert,
//        log);
//
//    _context.GetTasks().Set(
//        std::move(i2cTask));
//}
//
//std::unique_ptr<I2cTask> TasksBuilder::CreateI2cTask(
//    M40::I2c::I2cOutputQueueReader& i2cOutputQueueReader,
//    M60::I2c::I2cTaskDeviceDriversDelegate& i2cTaskDeviceDriversDelegate,
//    M90::Assert::IAssert& assert,
//    M90::Log::ILog& log)
//{
//    constexpr const char* TASK_NAME = "I2C Task";
//    constexpr uint16_t TASK_STACK_SIZE = 4096;
//    constexpr uint8_t TASK_PRIORITY = 3;
//    constexpr uint8_t TASK_CORE = 1;
//      
//    auto i2cTask = std::make_unique<I2cTask>(
//        i2cOutputQueueReader,
//        i2cTaskDeviceDriversDelegate,
//        assert,
//        log);
//
//    auto& i2cTaskRef = *i2cTask;
//
//    ServicesContext& servicesContext = _context.GetServices();
//    M81::RtosTask::IRtosTask* i2cRtosTask = servicesContext.GetRtos().CreateTask(
//        I2cTask::TaskEntry,
//        TASK_NAME,
//        TASK_STACK_SIZE,
//        TASK_PRIORITY,
//        TASK_CORE,
//        i2cTask.get());
//    i2cTaskRef.SetRtosTask(*i2cRtosTask);
//
//    return i2cTask;
//}
