// @file QueueMessageTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "M30_Messages/I2c/I2cInputQueue.hpp"
#include "M30_Messages/I2c/I2cOutputQueue.hpp"
#include "M30_Messages/I2s/I2sInputQueue.hpp"
#include "M30_Messages/I2s/I2sOutputQueue.hpp"
#include "M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "M30_Messages/Spi/SpiInputQueue.hpp"
#include "M30_Messages/Spi/SpiOutputQueue.hpp"

#include <array>
#include <string_view>
#include <vector>

namespace
{
    // Several Message types cannot be default constructed: their unions
    // contain members with default initializers, which deletes the default
    // constructor (host GCC; this mirrors how the firmware treats these
    // messages as plain buffers). For those types zeroed storage is used.
    template <typename Message>
    Message& MakeMessage(std::vector<uint8_t>& storage)
    {
        storage.assign(sizeof(Message), 0);
        return *reinterpret_cast<Message*>(storage.data());
    }

    TEST(M30QueueMessages, LedStripsQueuePixelMessageRoundTrip)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        Message message;
        message.type = Message::EType::Pixel;
        message.pixel.xPosition = 12;
        message.pixel.yPosition = 34;
        message.pixel.red = 10;
        message.pixel.green = 20;
        message.pixel.blue = 30;

        CHECK_EQ(message.pixel.xPosition, 12);
        CHECK_EQ(message.pixel.yPosition, 34);
        CHECK_EQ(message.pixel.red, 10);
        CHECK_EQ(message.pixel.green, 20);
        CHECK_EQ(message.pixel.blue, 30);
    }

    TEST(M30QueueMessages, LedStripsQueueBrightnessMessageRoundTrip)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        Message message;
        message.type = Message::EType::Brightness;
        message.brightness.percentage = 80;
        CHECK_EQ(message.brightness.percentage, 80);
    }

    TEST(M30QueueMessages, PassiveBuzzerQueueSetFrequencyMessageRoundTrip)
    {
        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        Message message;
        message.type = Message::EType::SetFrequency;
        message.setFrequency.passiveBuzzerId = M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        message.setFrequency.frequency = 440;

        CHECK(message.setFrequency.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        CHECK_EQ(message.setFrequency.frequency, 440);
    }

    TEST(M30QueueMessages, PassiveBuzzerQueueSetDutyCycleMessageRoundTrip)
    {
        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;
        Message message;
        message.type = Message::EType::SetDutyCycle;
        message.setDutyCycle.passiveBuzzerId =
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        message.setDutyCycle.dutyCyclePercentage = 25;

        CHECK(message.type == Message::EType::SetDutyCycle);
        CHECK(message.setDutyCycle.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        CHECK_EQ(message.setDutyCycle.dutyCyclePercentage, 25);
    }

    TEST(M30QueueMessages, SevenSegmentsDisplaysQueueTm1637ValueMessageRoundTrip)
    {
        using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Tm1637Value;
        message.tm1637Value.id = M30::Types::ETm1637Id::Player2;
        message.tm1637Value.value = 123456;

        CHECK(message.tm1637Value.id == M30::Types::ETm1637Id::Player2);
        CHECK_EQ(message.tm1637Value.value, 123456u);
    }

    TEST(M30QueueMessages, SevenSegmentsDisplaysQueueTm1637TimeMessageRoundTrip)
    {
        using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Tm1637Time;
        message.tm1637Time.id = M30::Types::ETm1637Id::CentralPanel;
        message.tm1637Time.first = 12;
        message.tm1637Time.second = 34;

        CHECK(message.tm1637Time.id == M30::Types::ETm1637Id::CentralPanel);
        CHECK_EQ(message.tm1637Time.first, 12);
        CHECK_EQ(message.tm1637Time.second, 34);
    }

    TEST(M30QueueMessages, I2cInputQueuePhysicalInputMessageRoundTrip)
    {
        using Message = M30::I2c::I2cInputQueue::Message;
        Message message;
        message.type = Message::EType::PhysicalInput;
        message.physicalInput.id = M30::Types::EInputId::Player2JoystickButton;
        message.physicalInput.pressed = true;

        CHECK(message.type == Message::EType::PhysicalInput);
        CHECK(message.physicalInput.id ==
            M30::Types::EInputId::Player2JoystickButton);
        CHECK(message.physicalInput.pressed);
    }

    TEST(M30QueueMessages, I2cOutputQueueLedMessageRoundTrip)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Led;
        message.led.id = M30::Types::ELedId::PlayPause;
        message.led.state = true;

        CHECK(message.led.id == M30::Types::ELedId::PlayPause);
        CHECK(message.led.state);
    }

    TEST(M30QueueMessages, I2cOutputQueueLcd2004LineMessageRoundTrip)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Lcd2004Line;
        message.lcd2004Line.number = 1;
        message.lcd2004Line.content[0] = 'H';
        message.lcd2004Line.content[1] = 'i';

        CHECK_EQ(message.lcd2004Line.number, 1);
        CHECK(message.lcd2004Line.content[0] == 'H');
        CHECK(message.lcd2004Line.content[1] == 'i');
    }

    TEST(M30QueueMessages, SpiInputQueueFileDataChunkMessageRoundTrip)
    {
        using Message = M30::Spi::SpiInputQueue::Message;
        CHECK_EQ(M30::Spi::SpiInputQueue::SPI_BUFFER_SIZE, 512);

        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::FileDataChunk;
        message.requestId = 7;
        message.status = M30::Spi::EFileStatus::Ok;
        message.lastChunk = true;
        message.bytesUsed = 398;
        message.data[0] = 0xAB;
        message.data[511] = 0xCD;

        CHECK(message.type == Message::EType::FileDataChunk);
        CHECK_EQ(message.requestId, 7);
        CHECK(message.status == M30::Spi::EFileStatus::Ok);
        CHECK_EQ(message.bytesUsed, 398);
        CHECK_EQ(message.data[0], 0xAB);
        CHECK_EQ(message.data[511], 0xCD);
    }

    TEST(M30QueueMessages, SpiOutputQueueWriteMessageRoundTrip)
    {
        using Message = M30::Spi::SpiOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Write;
        message.requestId = 3;
        message.length = 10;
        message.dataLength = 10;
        message.lastChunk = true;
        message.fileName[0] = 'a';
        message.data[9] = 0x42;

        CHECK(message.type == Message::EType::Write);
        CHECK_EQ(message.requestId, 3);
        CHECK_EQ(message.length, 10);
        CHECK_EQ(message.fileName[0], 'a');
        CHECK_EQ(message.data[9], 0x42);
    }

    TEST(M30QueueMessages, DiagnosticsQueueStackDataMessageRoundTrip)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::StackData;
        message.stackData.header.taskId = M30::Types::ETaskId::LedStripsTask;
        message.stackData.freeBytes = 4096;

        CHECK(message.stackData.header.taskId == M30::Types::ETaskId::LedStripsTask);
        CHECK_EQ(message.stackData.freeBytes, 4096u);
    }

    TEST(M30QueueMessages, DiagnosticsQueueMonitorMessageLayouts)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        CHECK_EQ(sizeof(Message), 280u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::HeartBeat), 0u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::StackData), 1u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::LogEntry), 2u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::MemoryData), 3u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::QueueData), 4u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::ApplicationData), 5u);
        CHECK_EQ(static_cast<uint8_t>(Message::EType::Info), 6u);

        std::vector<uint8_t> storage;

        Message& memory = MakeMessage<Message>(storage);
        memory.type = Message::EType::MemoryData;
        memory.memoryData.heapFree = 100;
        memory.memoryData.heapMinFree = 90;
        memory.memoryData.largestFreeBlock = 50;
        CHECK_EQ(memory.memoryData.heapFree, 100u);
        CHECK_EQ(memory.memoryData.heapMinFree, 90u);
        CHECK_EQ(memory.memoryData.largestFreeBlock, 50u);

        Message& queue = MakeMessage<Message>(storage);
        queue.type = Message::EType::QueueData;
        queue.queueData.filled = 3;
        queue.queueData.capacity = 64;
        queue.queueData.dropped = 2;
        queue.queueData.queueName[0] = 'D';
        queue.queueData.queueName[1] = '\0';
        CHECK_EQ(static_cast<int>(queue.queueData.filled), 3);
        CHECK_EQ(static_cast<int>(queue.queueData.capacity), 64);
        CHECK_EQ(queue.queueData.dropped, 2u);
        CHECK(std::string_view(queue.queueData.queueName.data()) == "D");

        Message& application = MakeMessage<Message>(storage);
        application.type = Message::EType::ApplicationData;
        application.applicationData.appName[0] = 'P';
        application.applicationData.appName[1] = '\0';
        application.applicationData.timeInStateMs = 5600;
        application.applicationData.state = M30::Types::EApplicationState::Running;
        CHECK(std::string_view(application.applicationData.appName.data()) == "P");
        CHECK_EQ(application.applicationData.timeInStateMs, 5600u);
        CHECK(application.applicationData.state == M30::Types::EApplicationState::Running);

        Message& info = MakeMessage<Message>(storage);
        info.type = Message::EType::Info;
        info.info.key[0] = 'c';
        info.info.key[1] = '\0';
        info.info.value[0] = 'x';
        info.info.value[1] = '\0';
        CHECK(std::string_view(info.info.key.data()) == "c");
        CHECK(std::string_view(info.info.value.data()) == "x");
    }

    TEST(M30QueueMessages, DiagnosticsQueueLogEntryConstants)
    {
        using DiagnosticsQueue = M30::Diagnostics::DiagnosticsQueue;
        CHECK_EQ(DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH, 255);
    }

    TEST(M30QueueMessages, I2sInputQueueSamplesRecordedMessageRoundTrip)
    {
        using Message = I2sInputQueue::Message;
        std::array<int16_t, 4> samples = { 1, -2, 3, -4 };
        Message message;
        message.type = Message::EType::SamplesRecorded;
        message.samplesRecorded.buffer = samples.data();
        message.samplesRecorded.length = samples.size();
        message.samplesRecorded.deviceId = M30::Types::EI2sDeviceId::Microphone;

        CHECK(message.type == Message::EType::SamplesRecorded);
        CHECK(message.samplesRecorded.buffer == samples.data());
        CHECK_EQ(message.samplesRecorded.length, samples.size());
        CHECK(message.samplesRecorded.deviceId == M30::Types::EI2sDeviceId::Microphone);
    }

    TEST(M30QueueMessages, I2sOutputQueuePlaySamplesAndPlayWavFileMessages)
    {
        using Message = I2sOutputQueue::Message;
        const std::array<int16_t, 2> samples = { 10, -10 };

        Message playSamplesMessage;
        playSamplesMessage.type = Message::EType::PlaySamples;
        playSamplesMessage.playSamples.buffer = samples.data();
        playSamplesMessage.playSamples.length = samples.size();
        playSamplesMessage.playSamples.deviceId = M30::Types::EI2sDeviceId::Dac;
        CHECK(playSamplesMessage.type == Message::EType::PlaySamples);
        CHECK(playSamplesMessage.playSamples.buffer == samples.data());
        CHECK_EQ(playSamplesMessage.playSamples.length, samples.size());
        CHECK(playSamplesMessage.playSamples.deviceId == M30::Types::EI2sDeviceId::Dac);

        const char fileName[] = "test.wav";
        Message playWavFileMessage;
        playWavFileMessage.type = Message::EType::PlayWavFile;
        playWavFileMessage.playWavFile.filename = fileName;
        playWavFileMessage.playWavFile.stream = true;
        CHECK(playWavFileMessage.type == Message::EType::PlayWavFile);
        CHECK(playWavFileMessage.playWavFile.filename == fileName);
        CHECK(playWavFileMessage.playWavFile.stream);
    }

    TEST(M30QueueMessages, AllQueueMessageItemSizesMatchMessageTypes)
    {
        CHECK_EQ(M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Diagnostics::DiagnosticsQueue::Message)));
        CHECK_EQ(M30::I2c::I2cInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::I2c::I2cInputQueue::Message)));
        CHECK_EQ(M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::I2c::I2cOutputQueue::Message)));
        CHECK_EQ(I2sInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(I2sInputQueue::Message)));
        CHECK_EQ(I2sOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(I2sOutputQueue::Message)));
        CHECK_EQ(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::LedStrips::LedStripsQueue::Message)));
        CHECK_EQ(M30::PassiveBuzzer::PassiveBuzzerQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::PassiveBuzzer::PassiveBuzzerQueue::Message)));
        CHECK_EQ(M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(
                M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message)));
        CHECK_EQ(M30::Spi::SpiInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Spi::SpiInputQueue::Message)));
        CHECK_EQ(M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Spi::SpiOutputQueue::Message)));
    }

    TEST(M30QueueMessages, AllQueueLengthsArePositive)
    {
        CHECK(M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::I2c::I2cInputQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(I2sInputQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(I2sOutputQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::PassiveBuzzer::PassiveBuzzerQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::Spi::SpiInputQueue::MESSAGE_QUEUE_LENGTH > 0);
        CHECK(M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_LENGTH > 0);
    }
}
