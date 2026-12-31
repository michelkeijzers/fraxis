// @file HighscoreTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../../../main/M20_Applications/Games/Highscore.hpp"
#include "../../../../main/M20_Applications/Games/Highscores.hpp"
#include "../../../../main/M20_Applications/Games/HighscoresFormat.hpp"
#include "../../../../main/M20_Applications/Games/HighscoresRepository.hpp"
#include "../../../../main/M20_Applications/Games/HighscoresSerializer.hpp"
#include "../TestSupport.hpp"
#include <array>
#include <string>
#include <vector>

namespace M20::GamesTests
{
    namespace
    {
        using M20::Applications::EApplicationId;
        using M20::UnitTests::SendFixture;

        class TestGame final : public M20::Games::Game
        {
        public:
            using M20::Games::Game::Game;

            void Tick() override { ++tickCalls; }

            void OnJoystickDirectionChanged(
                M30::Types::EJoystickId /*joystickId*/,
                M30::Types::EJoystickDirection /*direction*/) override
            {
                ++directionCalls;
            }

            void OnJoystickButtonChanged(
                M30::Types::EJoystickId /*joystickId*/,
                bool /*state*/) override
            {
                ++buttonCalls;
            }

            void OnSystemButtonChanged(bool /*state*/) override
            {
                ++systemButtonCalls;
            }

            int tickCalls = 0;
            int directionCalls = 0;
            int buttonCalls = 0;
            int systemButtonCalls = 0;
        };

        M30::Spi::SpiInputQueue::Message MakeChunk(
            uint8_t requestId,
            const uint8_t* data,
            uint16_t length,
            bool lastChunk)
        {
            M30::Spi::SpiInputQueue::Message message{};
            message.type = M30::Spi::SpiInputQueue::Message::EType::FileDataChunk;
            message.requestId = requestId;
            message.status = M30::Spi::EFileStatus::Ok;
            message.lastChunk = lastChunk;
            message.bytesUsed = length;
            for (uint16_t index = 0; index < length; index++)
            {
                message.data[index] = data[index];
            }
            return message;
        }
    }

    TEST(HighscoreTest, DefaultsToEmptyNameAndZeroScore)
    {
        M20::Games::Highscore highscore;

        EXPECT_EQ(M20::Games::Highscore::MAX_NAME_LENGTH, 8);
        EXPECT_TRUE(highscore.GetName().empty());
        EXPECT_EQ(highscore.GetScore(), 0U);
    }

    TEST(HighscoreTest, TruncatesLongNameToEightCharacters)
    {
        M20::Games::Highscore highscore("ABCDEFGHIJ", 42);

        EXPECT_EQ(highscore.GetName(), "ABCDEFGH");
        EXPECT_EQ(highscore.GetScore(), 42U);
    }

    TEST(HighscoresTest, DefaultsToMaximumEmptyEntries)
    {
        M20::Games::Highscores highscores;

        EXPECT_EQ(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES, 10);
        const auto& entries = highscores.GetEntries();
        EXPECT_EQ(entries.size(),
            static_cast<size_t>(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES));
        EXPECT_EQ(highscores.GetCount(), 0U);
        for (const auto& entry : entries)
        {
            EXPECT_TRUE(entry.GetName().empty());
            EXPECT_EQ(entry.GetScore(), 0U);
        }
    }

    TEST(HighscoresTest, InsertKeepsDescendingOrderAndDropsLowest)
    {
        M20::Games::Highscores highscores;

        EXPECT_TRUE(highscores.Insert("A", 100));
        EXPECT_TRUE(highscores.Insert("B", 300));
        EXPECT_TRUE(highscores.Insert("C", 200));
        EXPECT_EQ(highscores.GetCount(), 3U);
        EXPECT_EQ(highscores.GetEntries()[0].GetName(), "B");
        EXPECT_EQ(highscores.GetEntries()[1].GetName(), "C");
        EXPECT_EQ(highscores.GetEntries()[2].GetName(), "A");

        for (uint8_t index = 0;
             index < M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES;
             index++)
        {
            EXPECT_TRUE(highscores.Insert("X", 1000U + index));
        }
        EXPECT_EQ(highscores.GetCount(),
            M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES);
        EXPECT_EQ(highscores.GetEntries()[0].GetScore(), 1009U);
        EXPECT_FALSE(highscores.Insert("LOW", 1));
        EXPECT_EQ(highscores.GetCount(),
            M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES);
    }

    TEST(GameTest, IsAnApplicationWithEmptyHighscores)
    {
        SendFixture fixture;
        TestGame game{
            EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository };

        EXPECT_EQ(game.GetHighscores().GetEntries().size(),
            static_cast<size_t>(M20::Games::Highscores::MAX_NUMBER_OF_ENTRIES));
        EXPECT_EQ(game.GetHighscores().GetCount(), 0U);
        EXPECT_TRUE(game.GetState() ==
            M20::Applications::IApplication::EState::Idle);

        M20::Applications::IApplication& application = game;
        application.Tick();
        EXPECT_EQ(game.tickCalls, 1);

        M20::IEventListener& listener = game;
        listener.OnJoystickDirectionChanged(
            M30::Types::EJoystickId::Player1,
            M30::Types::EJoystickDirection::Up);
        listener.OnJoystickButtonChanged(
            M30::Types::EJoystickId::Player1, true);
        listener.OnSystemButtonChanged(true);
        EXPECT_EQ(game.directionCalls, 1);
        EXPECT_EQ(game.buttonCalls, 1);
        EXPECT_EQ(game.systemButtonCalls, 1);
    }

    TEST(GameTest, SubmitHighscoreStoresEntryAndSendsWrite)
    {
        SendFixture fixture;
        TestGame game{
            EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository };

        game.SubmitHighscore("ABC", 77);

        EXPECT_EQ(game.GetHighscores().GetCount(), 1U);
        EXPECT_EQ(game.GetHighscores().GetEntries()[0].GetName(), "ABC");
        EXPECT_EQ(game.GetHighscores().GetEntries()[0].GetScore(), 77U);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const auto& message = fixture.spiOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Write);
        EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
        EXPECT_EQ(message.dataLength,
            M20::Games::HighscoresFormat::FILE_SIZE);
        EXPECT_TRUE(message.lastChunk);
    }

    TEST(GameTest, ReportHighscoreStoresPendingScore)
    {
        SendFixture fixture;
        TestGame game{
            EApplicationId::Pong,
            fixture.send,
            fixture.randomService,
            fixture.strings,
            fixture.highscoresRepository };

        EXPECT_FALSE(game.GetPendingHighscore().has_value());

        game.ReportHighscore(12345);
        ASSERT_TRUE(game.GetPendingHighscore().has_value());
        EXPECT_EQ(*game.GetPendingHighscore(), 12345U);
    }

    TEST(HighscoresFormatTest, FilePathUsesTwoDigitApplicationId)
    {
        EXPECT_EQ(
            M20::Games::HighscoresFormat::GetFilePath(EApplicationId::Pong),
            "/apps/app_01.bin");
        EXPECT_EQ(
            M20::Games::HighscoresFormat::GetFilePath(
                static_cast<EApplicationId>(12)),
            "/apps/app_12.bin");
        EXPECT_EQ(M20::Games::HighscoresFormat::FILE_SIZE, 398U);
        EXPECT_EQ(M20::Games::HighscoresFormat::HIGHSCORES_OFFSET, 0x116U);
    }

    TEST(HighscoresSerializerTest, EncodeAndDecodeRoundTrip)
    {
        M20::Games::Highscores source;
        source.Insert("ALICE", 500);
        source.Insert("BOB", 1500);

        std::array<uint8_t, M20::Games::HighscoresFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length = M20::Games::HighscoresSerializer::Encode(
            source, EApplicationId::Pong, buffer.data(), buffer.size());

        EXPECT_EQ(length, M20::Games::HighscoresFormat::FILE_SIZE);
        EXPECT_EQ(buffer[M20::Games::HighscoresFormat::FORMAT_VERSION_OFFSET],
            M20::Games::HighscoresFormat::FORMAT_VERSION);
        EXPECT_EQ(buffer[M20::Games::HighscoresFormat::NUMBER_OF_HIGHSCORES_OFFSET],
            2);

        M20::Games::Highscores decoded;
        EXPECT_TRUE(M20::Games::HighscoresSerializer::Decode(
            buffer.data(), length, EApplicationId::Pong, decoded));
        EXPECT_EQ(decoded.GetCount(), 2U);
        EXPECT_EQ(decoded.GetEntries()[0].GetName(), "BOB");
        EXPECT_EQ(decoded.GetEntries()[0].GetScore(), 1500U);
        EXPECT_EQ(decoded.GetEntries()[1].GetName(), "ALICE");
        EXPECT_EQ(decoded.GetEntries()[1].GetScore(), 500U);
    }

    TEST(HighscoresSerializerTest, DecodeRejectsCorruptedData)
    {
        M20::Games::Highscores source;
        source.Insert("ALICE", 500);
        std::array<uint8_t, M20::Games::HighscoresFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length = M20::Games::HighscoresSerializer::Encode(
            source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        buffer[length - 1U] ^= 0xFFU;

        M20::Games::Highscores decoded;
        EXPECT_FALSE(M20::Games::HighscoresSerializer::Decode(
            buffer.data(), length, EApplicationId::Pong, decoded));
    }

    TEST(HighscoresSerializerTest, DecodeRejectsWrongApplicationAndLength)
    {
        M20::Games::Highscores source;
        source.Insert("ALICE", 500);
        std::array<uint8_t, M20::Games::HighscoresFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length = M20::Games::HighscoresSerializer::Encode(
            source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        M20::Games::Highscores decoded;
        EXPECT_FALSE(M20::Games::HighscoresSerializer::Decode(
            buffer.data(), length, EApplicationId::Menu, decoded));
        EXPECT_FALSE(M20::Games::HighscoresSerializer::Decode(
            buffer.data(), length - 1U, EApplicationId::Pong, decoded));
    }

    TEST(HighscoresRepositoryTest, RequestLoadSendsReadCommand)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::NotLoaded);
        repository.RequestLoad(EApplicationId::Pong);

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const auto& message = fixture.spiOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Read);
        EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
        EXPECT_EQ(message.offset, 0U);
        EXPECT_EQ(message.length, 512U);
    }

    TEST(HighscoresRepositoryTest, LoadedChunkPopulatesHighscores)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        M20::Games::Highscores source;
        source.Insert("ALICE", 500);
        std::array<uint8_t, M20::Games::HighscoresFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length = M20::Games::HighscoresSerializer::Encode(
            source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        repository.RequestLoad(EApplicationId::Pong);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const uint8_t requestId =
            fixture.spiOutputMessages.sent[0].requestId;

        M30::Spi::SpiInputQueue::Message status{};
        status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        status.requestId = requestId;
        status.status = M30::Spi::EFileStatus::Ok;
        repository.OnFileStatus(status);
        repository.OnFileDataChunk(
            MakeChunk(requestId, buffer.data(), length, true));

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);
        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 1U);
        EXPECT_EQ(
            repository.Get(EApplicationId::Pong).GetEntries()[0].GetName(),
            "ALICE");
        EXPECT_EQ(
            repository.Get(EApplicationId::Pong).GetEntries()[0].GetScore(),
            500U);
    }

    TEST(HighscoresRepositoryTest, MissingFileIsLoadedAsEmpty)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.RequestLoad(EApplicationId::Pong);
        const uint8_t requestId =
            fixture.spiOutputMessages.sent[0].requestId;
        M30::Spi::SpiInputQueue::Message status{};
        status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        status.requestId = requestId;
        status.status = M30::Spi::EFileStatus::FileNotFound;
        repository.OnFileStatus(status);

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);
        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 0U);
    }

    TEST(HighscoresRepositoryTest, NoCardResponseSetsNoCardStatus)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.RequestLoad(EApplicationId::Pong);
        const uint8_t requestId =
            fixture.spiOutputMessages.sent[0].requestId;
        M30::Spi::SpiInputQueue::Message status{};
        status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
        status.requestId = requestId;
        status.status = M30::Spi::EFileStatus::NoCard;
        repository.OnFileStatus(status);

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::NoCard);
    }

    TEST(HighscoresRepositoryTest, InvalidChunkSetsErrorStatus)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.RequestLoad(EApplicationId::Pong);
        const uint8_t requestId =
            fixture.spiOutputMessages.sent[0].requestId;
        const std::array<uint8_t, 4> garbage{ 1, 2, 3, 4 };
        repository.OnFileDataChunk(
            MakeChunk(requestId, garbage.data(), 4, true));

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Error);
    }

    TEST(HighscoresRepositoryTest, ResetClearsHighscoresAndSendsDelete)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.Submit(EApplicationId::Pong, "ALICE", 100);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        repository.Reset(EApplicationId::Pong);

        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 0U);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::NotLoaded);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 2U);
        const auto& message = fixture.spiOutputMessages.sent[1];
        EXPECT_TRUE(message.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Delete);
        EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
    }
}
