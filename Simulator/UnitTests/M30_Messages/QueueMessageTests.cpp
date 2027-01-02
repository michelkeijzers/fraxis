// @file QueueMessageTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M30_Messages/Diagnostics/DiagnosticsQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cInputQueue.hpp"
#include "../../../main/M30_Messages/I2c/I2cOutputQueue.hpp"
#include "../../../main/M30_Messages/I2s/I2sInputQueue.hpp"
#include "../../../main/M30_Messages/I2s/I2sOutputQueue.hpp"
#include "../../../main/M30_Messages/LedStrips/LedStripsQueue.hpp"
#include "../../../main/M30_Messages/PassiveBuzzer/PassiveBuzzerQueue.hpp"
#include "../../../main/M30_Messages/SevenSegmentsDisplays/SevenSegmentsDisplaysQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiInputQueue.hpp"
#include "../../../main/M30_Messages/Spi/SpiOutputQueue.hpp"
#include <array>
#include <cstdint>
#include <string_view>
#include <vector>

namespace M30::QueueMessageTests
{
    // Several Message types cannot be default constructed on the host compiler:
    // their unions contain members with default initializers, which deletes the
    // default constructor. Zeroed storage mirrors how the firmware treats these
    // messages as plain buffers.
    template <typename Message>
    Message& MakeMessage(std::vector<uint8_t>& storage)
    {
        storage.assign(sizeof(Message), 0);
        return *reinterpret_cast<Message*>(storage.data());
    }

    TEST(QueueMessageTest, LedStripsQueueBrightnessMessageRoundTrip)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        Message message;
        message.type = Message::EType::Brightness;
        message.brightness.percentage = 80;
        EXPECT_TRUE(message.type == Message::EType::Brightness);
        EXPECT_EQ(message.brightness.percentage, 80);
    }

    TEST(QueueMessageTest, LedStripsQueuePixelMessageRoundTrip)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        Message message;
        message.type = Message::EType::Pixel;
        message.pixel.panelId = M30::Types::ELedPanelId::MatrixPlayer2;
        message.pixel.xPosition = 12;
        message.pixel.yPosition = 34;
        message.pixel.red = 10;
        message.pixel.green = 20;
        message.pixel.blue = 30;

        EXPECT_TRUE(message.type == Message::EType::Pixel);
        EXPECT_TRUE(message.pixel.panelId == M30::Types::ELedPanelId::MatrixPlayer2);
        EXPECT_EQ(message.pixel.xPosition, 12);
        EXPECT_EQ(message.pixel.yPosition, 34);
        EXPECT_EQ(message.pixel.red, 10);
        EXPECT_EQ(message.pixel.green, 20);
        EXPECT_EQ(message.pixel.blue, 30);
    }

    TEST(QueueMessageTest, LedStripsQueueFrameReadyMessageRoundTrip)
    {
        using Message = M30::LedStrips::LedStripsQueue::Message;
        Message message;
        message.type = Message::EType::FrameReady;
        message.frameReady.panelId = M30::Types::ELedPanelId::MatrixPlayer1;
        EXPECT_TRUE(message.type == Message::EType::FrameReady);
        EXPECT_TRUE(message.frameReady.panelId == M30::Types::ELedPanelId::MatrixPlayer1);
    }

    TEST(QueueMessageTest, PassiveBuzzerQueuePlayStopAndSetFrequencyMessages)
    {
        using Message = M30::PassiveBuzzer::PassiveBuzzerQueue::Message;

        Message playMessage;
        playMessage.type = Message::EType::Play;
        playMessage.play.passiveBuzzerId =
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        EXPECT_TRUE(playMessage.type == Message::EType::Play);
        EXPECT_TRUE(playMessage.play.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);

        Message stopMessage;
        stopMessage.type = Message::EType::Stop;
        stopMessage.stop.passiveBuzzerId =
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        EXPECT_TRUE(stopMessage.type == Message::EType::Stop);
        EXPECT_TRUE(stopMessage.stop.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);

        Message frequencyMessage;
        frequencyMessage.type = Message::EType::SetFrequency;
        frequencyMessage.setFrequency.passiveBuzzerId =
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        frequencyMessage.setFrequency.frequency = 440;
        EXPECT_TRUE(frequencyMessage.type == Message::EType::SetFrequency);
        EXPECT_TRUE(frequencyMessage.setFrequency.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        EXPECT_EQ(frequencyMessage.setFrequency.frequency, 440u);

        Message dutyCycleMessage;
        dutyCycleMessage.type = Message::EType::SetDutyCycle;
        dutyCycleMessage.setDutyCycle.passiveBuzzerId =
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer;
        dutyCycleMessage.setDutyCycle.dutyCyclePercentage = 25;
        EXPECT_TRUE(dutyCycleMessage.type == Message::EType::SetDutyCycle);
        EXPECT_TRUE(dutyCycleMessage.setDutyCycle.passiveBuzzerId ==
            M30::Types::EPassiveBuzzerId::SystemPassiveBuzzer);
        EXPECT_EQ(dutyCycleMessage.setDutyCycle.dutyCyclePercentage, 25);
    }

    TEST(QueueMessageTest, SevenSegmentsDisplaysQueueTm1637ValueMessageRoundTrip)
    {
        using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Tm1637Value;
        message.tm1637Value.id = M30::Types::ETm1637Id::Player2;
        message.tm1637Value.value = 123456;

        EXPECT_TRUE(message.type == Message::EType::Tm1637Value);
        EXPECT_TRUE(message.tm1637Value.id == M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(message.tm1637Value.value, 123456u);
    }

    TEST(QueueMessageTest, SevenSegmentsDisplaysQueueTm1637TimeMessageRoundTrip)
    {
        using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Tm1637Time;
        message.tm1637Time.id = M30::Types::ETm1637Id::CentralPanel;
        message.tm1637Time.first = 12;
        message.tm1637Time.second = 34;

        EXPECT_TRUE(message.type == Message::EType::Tm1637Time);
        EXPECT_TRUE(message.tm1637Time.id == M30::Types::ETm1637Id::CentralPanel);
        EXPECT_EQ(message.tm1637Time.first, 12);
        EXPECT_EQ(message.tm1637Time.second, 34);
    }

    TEST(QueueMessageTest, SevenSegmentsDisplaysQueueEnableAndBrightnessMessages)
    {
        using Message = M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message;
        std::vector<uint8_t> storage;
        Message& enableMessage = MakeMessage<Message>(storage);
        enableMessage.type = Message::EType::Tm1637Enable;
        enableMessage.tm1637Enable.id = M30::Types::ETm1637Id::Player1;
        enableMessage.tm1637Enable.on = true;
        EXPECT_TRUE(enableMessage.tm1637Enable.id == M30::Types::ETm1637Id::Player1);
        EXPECT_TRUE(enableMessage.tm1637Enable.on);

        Message& brightnessMessage = MakeMessage<Message>(storage);
        brightnessMessage.type = Message::EType::Tm1637Brightness;
        brightnessMessage.tm1637Brightness.id = M30::Types::ETm1637Id::Player2;
        brightnessMessage.tm1637Brightness.brightness = 7;
        EXPECT_TRUE(brightnessMessage.tm1637Brightness.id == M30::Types::ETm1637Id::Player2);
        EXPECT_EQ(brightnessMessage.tm1637Brightness.brightness, 7);
    }

    TEST(QueueMessageTest, I2cInputQueuePhysicalInputMessageRoundTrip)
    {
        using Message = M30::I2c::I2cInputQueue::Message;
        Message message;
        message.type = Message::EType::PhysicalInput;
        message.physicalInput.id = M30::Types::EInputId::Player2JoystickButton;
        message.physicalInput.pressed = true;

        EXPECT_TRUE(message.type == Message::EType::PhysicalInput);
        EXPECT_TRUE(message.physicalInput.id ==
            M30::Types::EInputId::Player2JoystickButton);
        EXPECT_TRUE(message.physicalInput.pressed);
    }

    TEST(QueueMessageTest, I2cOutputQueueLedMessageRoundTrip)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Led;
        message.led.id = M30::Types::ELedId::PlayPause;
        message.led.state = true;

        EXPECT_TRUE(message.type == Message::EType::Led);
        EXPECT_TRUE(message.led.id == M30::Types::ELedId::PlayPause);
        EXPECT_TRUE(message.led.state);
    }

    TEST(QueueMessageTest, I2cOutputQueueLcd2004LineMessageRoundTrip)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Lcd2004Line;
        message.lcd2004Line.number = 1;
        message.lcd2004Line.content[0] = 'H';
        message.lcd2004Line.content[1] = 'i';

        EXPECT_TRUE(message.type == Message::EType::Lcd2004Line);
        EXPECT_EQ(message.lcd2004Line.number, 1);
        EXPECT_TRUE(message.lcd2004Line.content[0] == 'H');
        EXPECT_TRUE(message.lcd2004Line.content[1] == 'i');
    }

    TEST(QueueMessageTest, I2cOutputQueueLcd2004CharacterMessages)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;

        Message& predefinedMessage = MakeMessage<Message>(storage);
        predefinedMessage.type = Message::EType::Lcd2004PredefinedCharacter;
        predefinedMessage.lcd2004PredefinedCharacter.slotIndex = 2;
        predefinedMessage.lcd2004PredefinedCharacter.predefinedCharacterIndex = 5;
        EXPECT_TRUE(predefinedMessage.type == Message::EType::Lcd2004PredefinedCharacter);
        EXPECT_EQ(predefinedMessage.lcd2004PredefinedCharacter.slotIndex, 2);
        EXPECT_EQ(predefinedMessage.lcd2004PredefinedCharacter.predefinedCharacterIndex, 5);

        Message& customMessage = MakeMessage<Message>(storage);
        customMessage.type = Message::EType::Lcd2004CustomCharacter;
        customMessage.lcd2004CustomCharacter.slotIndex = 3;
        customMessage.lcd2004CustomCharacter.data[0] = 0x1F;
        customMessage.lcd2004CustomCharacter.data[7] = 0x11;
        EXPECT_TRUE(customMessage.type == Message::EType::Lcd2004CustomCharacter);
        EXPECT_EQ(customMessage.lcd2004CustomCharacter.slotIndex, 3);
        EXPECT_EQ(customMessage.lcd2004CustomCharacter.data[0], 0x1F);
        EXPECT_EQ(customMessage.lcd2004CustomCharacter.data[7], 0x11);
    }

    TEST(QueueMessageTest, I2cOutputQueueLcd2004ControlMessages)
    {
        using Message = M30::I2c::I2cOutputQueue::Message;
        std::vector<uint8_t> storage;

        Message& clearScreen = MakeMessage<Message>(storage);
        clearScreen.type = Message::EType::Lcd2004ClearScreen;
        EXPECT_TRUE(clearScreen.type == Message::EType::Lcd2004ClearScreen);

        Message& returnHome = MakeMessage<Message>(storage);
        returnHome.type = Message::EType::Lcd2004ReturnHome;
        EXPECT_TRUE(returnHome.type == Message::EType::Lcd2004ReturnHome);

        Message& displayEnabled = MakeMessage<Message>(storage);
        displayEnabled.type = Message::EType::Lcd2004DisplayEnabled;
        displayEnabled.lcd2004DisplayEnabled.enabled = false;
        EXPECT_TRUE(displayEnabled.type == Message::EType::Lcd2004DisplayEnabled);
        EXPECT_FALSE(displayEnabled.lcd2004DisplayEnabled.enabled);

        Message& backlightEnabled = MakeMessage<Message>(storage);
        backlightEnabled.type = Message::EType::Lcd2004BacklightEnabled;
        backlightEnabled.lcd2004BacklightEnabled.enabled = false;
        EXPECT_TRUE(backlightEnabled.type ==
            Message::EType::Lcd2004BacklightEnabled);
        EXPECT_FALSE(backlightEnabled.lcd2004BacklightEnabled.enabled);

        Message& cursorPosition = MakeMessage<Message>(storage);
        cursorPosition.type = Message::EType::Lcd2004CursorPosition;
        cursorPosition.lcd2004CursorPosition.row = 2;
        cursorPosition.lcd2004CursorPosition.column = 7;
        EXPECT_TRUE(cursorPosition.type == Message::EType::Lcd2004CursorPosition);
        EXPECT_EQ(cursorPosition.lcd2004CursorPosition.row, 2);
        EXPECT_EQ(cursorPosition.lcd2004CursorPosition.column, 7);

        Message& cursorEnabled = MakeMessage<Message>(storage);
        cursorEnabled.type = Message::EType::Lcd2004CursorEnabled;
        cursorEnabled.lcd2004CursorEnabled.enabled = true;
        EXPECT_TRUE(cursorEnabled.type == Message::EType::Lcd2004CursorEnabled);
        EXPECT_TRUE(cursorEnabled.lcd2004CursorEnabled.enabled);
    }

    TEST(QueueMessageTest, SpiInputQueueFileDataChunkMessageRoundTrip)
    {
        using Message = M30::Spi::SpiInputQueue::Message;
        EXPECT_EQ(M30::Spi::SpiInputQueue::SPI_BUFFER_SIZE, 512);

        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::FileDataChunk;
        message.requestId = 7;
        message.status = M30::Spi::EFileStatus::Ok;
        message.lastChunk = true;
        message.bytesUsed = 398;
        message.data[0] = 0xAB;
        message.data[511] = 0xCD;

        EXPECT_TRUE(message.type == Message::EType::FileDataChunk);
        EXPECT_EQ(message.requestId, 7);
        EXPECT_TRUE(message.status == M30::Spi::EFileStatus::Ok);
        EXPECT_TRUE(message.lastChunk);
        EXPECT_EQ(message.bytesUsed, 398);
        EXPECT_EQ(message.data[0], 0xAB);
        EXPECT_EQ(message.data[511], 0xCD);
    }

    TEST(QueueMessageTest, SpiOutputQueueWriteMessageRoundTrip)
    {
        using Message = M30::Spi::SpiOutputQueue::Message;
        EXPECT_EQ(M30::Spi::SpiOutputQueue::SPI_BUFFER_SIZE, 512);

        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::Write;
        message.requestId = 3;
        message.offset = 0;
        message.length = 10;
        message.dataLength = 10;
        message.lastChunk = true;
        message.fileName[0] = 'a';
        message.data[9] = 0x42;

        EXPECT_TRUE(message.type == Message::EType::Write);
        EXPECT_EQ(message.requestId, 3);
        EXPECT_EQ(message.length, 10);
        EXPECT_EQ(message.fileName[0], 'a');
        EXPECT_EQ(message.data[9], 0x42);
    }

    TEST(QueueMessageTest, DiagnosticsQueueStackDataMessageRoundTrip)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::StackData;
        message.stackData.header.taskId = M30::Types::ETaskId::LedStripsTask;
        message.stackData.freeBytes = 4096;

        EXPECT_TRUE(message.type == Message::EType::StackData);
        EXPECT_TRUE(message.stackData.header.taskId == M30::Types::ETaskId::LedStripsTask);
        EXPECT_EQ(message.stackData.freeBytes, 4096u);
    }

    TEST(QueueMessageTest, DiagnosticsQueueMonitorMessageLayouts)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;

        EXPECT_EQ(sizeof(Message), 280u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::HeartBeat), 0u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::StackData), 1u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::LogEntry), 2u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::MemoryData), 3u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::QueueData), 4u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::ApplicationData), 5u);
        EXPECT_EQ(static_cast<uint8_t>(Message::EType::Info), 6u);

        std::vector<uint8_t> storage;

        Message& memory = MakeMessage<Message>(storage);
        memory.type = Message::EType::MemoryData;
        memory.memoryData.heapFree = 100;
        memory.memoryData.heapMinFree = 90;
        memory.memoryData.largestFreeBlock = 50;
        EXPECT_EQ(memory.memoryData.heapFree, 100u);
        EXPECT_EQ(memory.memoryData.heapMinFree, 90u);
        EXPECT_EQ(memory.memoryData.largestFreeBlock, 50u);

        Message& queue = MakeMessage<Message>(storage);
        queue.type = Message::EType::QueueData;
        queue.queueData.filled = 3;
        queue.queueData.capacity = 64;
        queue.queueData.dropped = 2;
        queue.queueData.queueName[0] = 'D';
        queue.queueData.queueName[1] = '\0';
        EXPECT_EQ(static_cast<int>(queue.queueData.filled), 3);
        EXPECT_EQ(static_cast<int>(queue.queueData.capacity), 64);
        EXPECT_EQ(queue.queueData.dropped, 2u);
        EXPECT_EQ(std::string_view(queue.queueData.queueName.data()), "D");

        Message& application = MakeMessage<Message>(storage);
        application.type = Message::EType::ApplicationData;
        application.applicationData.appName[0] = 'P';
        application.applicationData.appName[1] = '\0';
        application.applicationData.timeInStateMs = 5600;
        application.applicationData.state = M30::Types::EApplicationState::Running;
        EXPECT_EQ(std::string_view(application.applicationData.appName.data()), "P");
        EXPECT_EQ(application.applicationData.timeInStateMs, 5600u);
        EXPECT_EQ(application.applicationData.state, M30::Types::EApplicationState::Running);

        Message& info = MakeMessage<Message>(storage);
        info.type = Message::EType::Info;
        info.info.key[0] = 'c';
        info.info.key[1] = '\0';
        info.info.value[0] = 'x';
        info.info.value[1] = '\0';
        EXPECT_EQ(std::string_view(info.info.key.data()), "c");
        EXPECT_EQ(std::string_view(info.info.value.data()), "x");
    }

    TEST(QueueMessageTest, DiagnosticsQueueLogEntryAndHeartBeatMessages)
    {
        using Message = M30::Diagnostics::DiagnosticsQueue::Message;
        std::vector<uint8_t> storage;
        Message& message = MakeMessage<Message>(storage);

        message.type = Message::EType::LogEntry;
        message.logEntry.header.taskId = M30::Types::ETaskId::DiagnosticsTask;
        message.logEntry.logLevel = M30::Types::ELogLevel::Warning;
        message.logEntry.text[0] = 'L';
        message.logEntry.text[1] = 'o';
        message.logEntry.text[2] = 'g';
        EXPECT_TRUE(message.logEntry.header.taskId == M30::Types::ETaskId::DiagnosticsTask);
        EXPECT_TRUE(message.logEntry.logLevel == M30::Types::ELogLevel::Warning);
        EXPECT_TRUE(message.logEntry.text[0] == 'L');
        EXPECT_TRUE(message.logEntry.text[2] == 'g');

        Message& heartBeatMessage = MakeMessage<Message>(storage);
        heartBeatMessage.type = Message::EType::HeartBeat;
        heartBeatMessage.heartBeat.header.taskId = M30::Types::ETaskId::System;
        EXPECT_TRUE(heartBeatMessage.type == Message::EType::HeartBeat);
        EXPECT_TRUE(heartBeatMessage.heartBeat.header.taskId == M30::Types::ETaskId::System);
    }

    TEST(QueueMessageTest, DiagnosticsQueueLogEntryConstants)
    {
        using DiagnosticsQueue = M30::Diagnostics::DiagnosticsQueue;
        EXPECT_EQ(static_cast<int>(DiagnosticsQueue::MAX_LOG_ENTRY_TEXT_LENGTH), 255);
    }

    TEST(QueueMessageTest, I2sInputQueueSamplesRecordedMessageRoundTrip)
    {
        using Message = I2sInputQueue::Message;
        std::array<int16_t, 4> samples = { 1, -2, 3, -4 };

        Message message;
        message.type = Message::EType::SamplesRecorded;
        message.samplesRecorded.buffer = samples.data();
        message.samplesRecorded.length = samples.size();
        message.samplesRecorded.deviceId = M30::Types::EI2sDeviceId::Microphone;

        EXPECT_TRUE(message.type == Message::EType::SamplesRecorded);
        EXPECT_EQ(message.samplesRecorded.buffer, samples.data());
        EXPECT_EQ(message.samplesRecorded.length, samples.size());
        EXPECT_TRUE(message.samplesRecorded.deviceId == M30::Types::EI2sDeviceId::Microphone);
    }

    TEST(QueueMessageTest, I2sOutputQueuePlaySamplesAndPlayWavFileMessages)
    {
        using Message = I2sOutputQueue::Message;
        const std::array<int16_t, 2> samples = { 10, -10 };

        Message playSamplesMessage;
        playSamplesMessage.type = Message::EType::PlaySamples;
        playSamplesMessage.playSamples.buffer = samples.data();
        playSamplesMessage.playSamples.length = samples.size();
        playSamplesMessage.playSamples.deviceId = M30::Types::EI2sDeviceId::Dac;
        EXPECT_TRUE(playSamplesMessage.type == Message::EType::PlaySamples);
        EXPECT_EQ(playSamplesMessage.playSamples.buffer, samples.data());
        EXPECT_EQ(playSamplesMessage.playSamples.length, samples.size());
        EXPECT_TRUE(playSamplesMessage.playSamples.deviceId == M30::Types::EI2sDeviceId::Dac);

        const char fileName[] = "test.wav";
        Message playWavFileMessage;
        playWavFileMessage.type = Message::EType::PlayWavFile;
        playWavFileMessage.playWavFile.filename = fileName;
        playWavFileMessage.playWavFile.stream = true;
        EXPECT_TRUE(playWavFileMessage.type == Message::EType::PlayWavFile);
        EXPECT_EQ(playWavFileMessage.playWavFile.filename, fileName);
        EXPECT_TRUE(playWavFileMessage.playWavFile.stream);
    }

    TEST(QueueMessageTest, AllQueueMessageItemSizesMatchMessageTypes)
    {
        EXPECT_EQ(M30::Diagnostics::DiagnosticsQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Diagnostics::DiagnosticsQueue::Message)));
        EXPECT_EQ(M30::I2c::I2cInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::I2c::I2cInputQueue::Message)));
        EXPECT_EQ(M30::I2c::I2cOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::I2c::I2cOutputQueue::Message)));
        EXPECT_EQ(I2sInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(I2sInputQueue::Message)));
        EXPECT_EQ(I2sOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(I2sOutputQueue::Message)));
        EXPECT_EQ(M30::LedStrips::LedStripsQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::LedStrips::LedStripsQueue::Message)));
        EXPECT_EQ(M30::PassiveBuzzer::PassiveBuzzerQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::PassiveBuzzer::PassiveBuzzerQueue::Message)));
        EXPECT_EQ(M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(
                M30::SevenSegmentsDisplays::SevenSegmentsDisplaysQueue::Message)));
        EXPECT_EQ(M30::Spi::SpiInputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Spi::SpiInputQueue::Message)));
        EXPECT_EQ(M30::Spi::SpiOutputQueue::MESSAGE_QUEUE_ITEM_SIZE,
            static_cast<uint32_t>(sizeof(M30::Spi::SpiOutputQueue::Message)));
    }
}
