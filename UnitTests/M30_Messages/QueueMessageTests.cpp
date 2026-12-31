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

    TEST(M30QueueMessages, I2cInputQueueJoystickDirectionMessageRoundTrip)
    {
        using Message = M30::I2c::I2cInputQueue::Message;
        Message message;
        message.type = Message::EType::JoystickDirection;
        message.joystickDirection.id = M30::Types::EJoystickId::Player1;
        message.joystickDirection.direction = M30::Types::EJoystickDirection::UpLeft;

        CHECK(message.joystickDirection.id == M30::Types::EJoystickId::Player1);
        CHECK(message.joystickDirection.direction ==
            M30::Types::EJoystickDirection::UpLeft);
    }

    TEST(M30QueueMessages, I2cInputQueueSystemButtonMessageRoundTrip)
    {
        using Message = M30::I2c::I2cInputQueue::Message;
        Message message;
        message.type = Message::EType::SystemButton;
        message.systemButton.pressed = true;
        CHECK(message.systemButton.pressed);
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

    TEST(M30QueueMessages, SpiInputQueueMicroSdCardReadMessageRoundTrip)
    {
        using Message = M30::Spi::SpiInputQueue::Message;
        CHECK_EQ(M30::Spi::SpiInputQueue::SPI_BUFFER_SIZE, 512);

        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::MicroSdCardRead;
        message.microSdCardRead.length = 512;
        message.microSdCardRead.data[0] = 0xAB;
        message.microSdCardRead.data[511] = 0xCD;

        CHECK_EQ(message.microSdCardRead.length, 512);
        CHECK_EQ(message.microSdCardRead.data[0], 0xAB);
        CHECK_EQ(message.microSdCardRead.data[511], 0xCD);
    }

    TEST(M30QueueMessages, SpiOutputQueueMicroSdCardWriteMessageRoundTrip)
    {
        using Message = M30::Spi::SpiOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::MicroSdCardWrite;
        message.microSdCardWrite.length = 10;
        message.microSdCardWrite.data[9] = 0x42;

        CHECK_EQ(message.microSdCardWrite.length, 10);
        CHECK_EQ(message.microSdCardWrite.data[9], 0x42);
    }

    TEST(M30QueueMessages, DiagnosticsQueueTaskDataMessageRoundTrip)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::TaskData;
        message.taskData.header.taskId = M30::Types::ETaskId::LedStripsTask;
        message.taskData.stackSize = 4096;

        CHECK(message.taskData.header.taskId == M30::Types::ETaskId::LedStripsTask);
        CHECK_EQ(message.taskData.stackSize, 4096u);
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
