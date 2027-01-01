// @file HighscoreTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../../main/M20_Applications/Games/Game.hpp"
#include "../../../../main/M20_Applications/Games/Highscore.hpp"
#include "../../../../main/M20_Applications/Games/Highscores.hpp"
#include "../../../../main/M20_Applications/Games/HighscoresRepository.hpp"
#include "../../../../main/M20_Applications/Settings/ApplicationFileFormat.hpp"
#include "../../../../main/M20_Applications/Settings/ApplicationFileSerializer.hpp"
#include "../../../../main/M20_Applications/Settings/Presets.hpp"
#include "../../../../main/M20_Applications/Settings/SettingsSchemas.hpp"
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

        const std::array<M20::Settings::EnumOption, 3> TEST_MODE_OPTIONS{{
            { "Slow", 0 }, { "Normal", 1 }, { "Fast", 2 } }};

        const std::array<M20::Settings::SettingDefinition, 5>
            FIXED_TEST_DEFINITIONS{{
                M20::Settings::MakeIntSetting("Level", 5, 1, 10),
                M20::Settings::MakeFloatSetting("Rate", 1.0F, 0.5F, 5.0F, 0.5F),
                M20::Settings::MakeStringSetting("Label", "BASE", 8),
                M20::Settings::MakeBoolSetting("Sound", true),
                M20::Settings::MakeEnumSetting(
                    "Mode", 0, TEST_MODE_OPTIONS) }};

        const std::array<M20::Settings::FixedSettingValue, 5>
            FAST_FIXED_VALUES{{
                M20::Settings::MakeFixedIntValue("Level", 9),
                M20::Settings::MakeFixedFloatValue("Rate", 2.5F),
                M20::Settings::MakeFixedStringValue("Label", "TURBO"),
                M20::Settings::MakeFixedBoolValue("Sound", false),
                M20::Settings::MakeFixedEnumValue("Mode", 1) }};

        const std::array<M20::Settings::FixedSettingValue, 1>
            SAFE_FIXED_VALUES{{
                M20::Settings::MakeFixedIntValue("Level", 2) }};

        const std::array<M20::Settings::FixedPresetDefinition, 2>
            FIXED_TEST_PRESETS{{
                { "Fast", FAST_FIXED_VALUES },
                { "Safe", SAFE_FIXED_VALUES } }};

        const M20::Settings::SettingsSchema FIXED_TEST_SCHEMA{
            FIXED_TEST_DEFINITIONS, FIXED_TEST_PRESETS };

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

        M30::Spi::SpiInputQueue::Message MakeFileStatus(
            uint8_t requestId,
            M30::Spi::EFileStatus status)
        {
            M30::Spi::SpiInputQueue::Message message{};
            message.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
            message.requestId = requestId;
            message.status = status;
            return message;
        }

        /// @brief Loads an application file from stored bytes via a new
        /// repository and returns its presets.
        M20::Settings::Presets LoadPresetsFromFile(
            SendFixture& fixture,
            EApplicationId applicationId,
            const uint8_t* data,
            size_t length)
        {
            M20::Games::HighscoresRepository reloaded{
                fixture.spiOutputWriter };
            reloaded.RequestLoad(applicationId);
            size_t readOffset = 0;
            while (reloaded.GetStatus(applicationId) ==
                M20::Games::EHighscoresStatus::Loading)
            {
                EXPECT_FALSE(fixture.spiOutputMessages.sent.empty());
                const auto request = fixture.spiOutputMessages.sent.front();
                fixture.spiOutputMessages.Clear();
                EXPECT_TRUE(request.type ==
                    M30::Spi::SpiOutputQueue::Message::EType::Read);
                EXPECT_EQ(request.offset, readOffset);
                reloaded.OnFileStatus(
                    MakeFileStatus(request.requestId, M30::Spi::EFileStatus::Ok));
                const size_t remaining = length - readOffset;
                const size_t chunkLength = std::min<size_t>(remaining,
                    M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
                const bool lastChunk =
                    (readOffset + chunkLength) >= length;
                reloaded.OnFileDataChunk(MakeChunk(request.requestId,
                    data + readOffset,
                    static_cast<uint16_t>(chunkLength),
                    lastChunk));
                readOffset += chunkLength;
            }
            EXPECT_EQ(reloaded.GetStatus(applicationId),
                M20::Games::EHighscoresStatus::Loaded);
            return reloaded.EditPresets(applicationId);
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
            M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
        EXPECT_FALSE(message.lastChunk);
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

    TEST(ApplicationFileFormatTest, FilePathAndSizesMatchVersion3)
    {
        using namespace M20::Settings::ApplicationFileFormat;

        EXPECT_EQ(GetFilePath(EApplicationId::Pong), "/apps/app_01.bin");
        EXPECT_EQ(GetFilePath(static_cast<EApplicationId>(12)),
            "/apps/app_12.bin");
        EXPECT_EQ(FORMAT_VERSION, 3U);
        EXPECT_EQ(LEGACY_FORMAT_VERSION_2, 2U);
        EXPECT_EQ(HEADER_SIZE, 12U);
        EXPECT_EQ(PRESET_RECORD_SIZE, 388U);
        EXPECT_EQ(SINGLE_PRESET_FILE_SIZE, 400U);
        EXPECT_EQ(MAX_FILE_SIZE, 3116U);
    }

    TEST(ApplicationFileSerializerTest, EncodeAndDecodeRoundTrip)
    {
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        ASSERT_TRUE(source.SetLastSelectedIndex(2));
        source.GetSelectedPreset().GetHighscores().Insert("ALICE", 500);
        source.GetSelectedPreset().GetHighscores().Insert("BOB", 1500);
        ASSERT_TRUE(source.Add());
        ASSERT_TRUE(source.Rename(3, "PRESET 1"));
        source.GetPreset(3).GetHighscores().Insert("EVE", 900);
        ASSERT_TRUE(source.SetLastSelectedIndex(3));

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, buffer.data(), buffer.size());

        EXPECT_EQ(length, 12U + (4U * 388U));
        EXPECT_EQ(buffer[M20::Settings::ApplicationFileFormat::FORMAT_VERSION_OFFSET],
            M20::Settings::ApplicationFileFormat::FORMAT_VERSION);
        EXPECT_EQ(buffer[M20::Settings::ApplicationFileFormat::NUMBER_OF_PRESETS_OFFSET],
            4U);

        M20::Settings::Presets decoded{ schema };
        EXPECT_TRUE(M20::Settings::ApplicationFileSerializer::Decode(
            buffer.data(), length, EApplicationId::Pong, schema, decoded));
        EXPECT_EQ(decoded.GetCount(), 4U);
        EXPECT_EQ(decoded.GetLastSelectedIndex(), 3U);
        EXPECT_EQ(decoded.GetPreset(0).GetName(), "Classic");
        EXPECT_EQ(decoded.GetPreset(1).GetName(), "Turbo");
        EXPECT_EQ(decoded.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(decoded.GetPreset(3).GetName(), "PRESET 1");
        EXPECT_EQ(decoded.GetPreset(2).GetHighscores().GetCount(), 2U);
        EXPECT_EQ(decoded.GetPreset(2).GetHighscores().GetEntries()[0].GetName(),
            "BOB");
        EXPECT_EQ(decoded.GetPreset(2).GetHighscores().GetEntries()[0].GetScore(),
            1500U);
        EXPECT_EQ(decoded.GetPreset(3).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(decoded.GetPreset(3).GetHighscores().GetEntries()[0].GetName(),
            "EVE");
    }

    TEST(ApplicationFileSerializerTest, DecodeRejectsCorruptedData)
    {
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        source.GetSelectedPreset().GetHighscores().Insert("ALICE", 500);
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        buffer[length - 1U] ^= 0xFFU;

        M20::Settings::Presets decoded{ schema };
        EXPECT_FALSE(M20::Settings::ApplicationFileSerializer::Decode(
            buffer.data(), length, EApplicationId::Pong, schema, decoded));
    }

    TEST(ApplicationFileSerializerTest, DecodeRejectsWrongApplicationAndLength)
    {
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        source.GetSelectedPreset().GetHighscores().Insert("ALICE", 500);
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        M20::Settings::Presets decoded{ schema };
        EXPECT_FALSE(M20::Settings::ApplicationFileSerializer::Decode(
            buffer.data(), length, EApplicationId::Menu, schema, decoded));
        EXPECT_FALSE(M20::Settings::ApplicationFileSerializer::Decode(
            buffer.data(), length - 1U, EApplicationId::Pong, schema, decoded));
    }

    TEST(FixedPresetsTest, ResetCreatesFixedPresetsBeforeDefault)
    {
        M20::Settings::Presets presets{ FIXED_TEST_SCHEMA };

        ASSERT_EQ(presets.GetCount(), 3U);
        EXPECT_EQ(presets.GetFixedCount(), 2U);
        EXPECT_TRUE(presets.IsFixedIndex(0));
        EXPECT_TRUE(presets.IsFixedIndex(1));
        EXPECT_FALSE(presets.IsFixedIndex(2));
        EXPECT_EQ(presets.GetPreset(0).GetName(), "Fast");
        EXPECT_EQ(presets.GetPreset(1).GetName(), "Safe");
        EXPECT_EQ(presets.GetPreset(2).GetName(), "Default");

        const auto& fast = presets.GetPreset(0).GetSettings();
        EXPECT_EQ(fast.GetValue("Level")->GetInt(), 9);
        EXPECT_EQ(fast.GetValue("Rate")->GetFloat(), 2.5F);
        EXPECT_EQ(fast.GetValue("Label")->GetString(), "TURBO");
        EXPECT_FALSE(fast.GetValue("Sound")->GetBool());
        EXPECT_EQ(fast.GetValue("Mode")->GetEnumIndex(), 1U);

        const auto& safe = presets.GetPreset(1).GetSettings();
        EXPECT_EQ(safe.GetValue("Level")->GetInt(), 2);
        EXPECT_EQ(safe.GetValue("Rate")->GetFloat(), 1.0F);
        EXPECT_EQ(safe.GetValue("Label")->GetString(), "BASE");

        const auto& fallback = presets.GetPreset(2).GetSettings();
        EXPECT_EQ(fallback.GetValue("Level")->GetInt(), 5);
        EXPECT_EQ(fallback.GetValue("Mode")->GetEnumIndex(), 0U);
    }

    TEST(FixedPresetsTest, FixedPresetCannotBeRenamedOrDeleted)
    {
        M20::Settings::Presets presets{ FIXED_TEST_SCHEMA };

        EXPECT_FALSE(presets.Rename(0, "OTHER"));
        EXPECT_EQ(presets.GetPreset(0).GetName(), "Fast");
        EXPECT_FALSE(presets.Delete(0));
        EXPECT_FALSE(presets.Delete(1));
        EXPECT_EQ(presets.GetCount(), 3U);

        EXPECT_TRUE(presets.Delete(2));
        EXPECT_EQ(presets.GetCount(), 2U);
        EXPECT_EQ(presets.GetFixedCount(), 2U);
        EXPECT_FALSE(presets.Delete(2));
    }

    TEST(FixedPresetsTest, AddCopiesFixedPresetToUserPreset)
    {
        M20::Settings::Presets presets{ FIXED_TEST_SCHEMA };
        presets.GetPreset(0).GetHighscores().Insert("OLD", 500);
        ASSERT_TRUE(presets.SetLastSelectedIndex(0));

        ASSERT_TRUE(presets.Add());

        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetFixedCount(), 2U);
        EXPECT_FALSE(presets.IsFixedIndex(3));
        EXPECT_EQ(presets.GetPreset(3).GetName(), "Preset 1");
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Level")->GetInt(), 9);
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Label")->GetString(), "TURBO");
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 0U);
        EXPECT_TRUE(presets.Rename(3, "MINE"));
        EXPECT_TRUE(presets.Delete(3));
        EXPECT_EQ(presets.GetCount(), 3U);
    }

    TEST(FixedPresetsTest, EncodeDecodeKeepsFixedValuesAndUserPresets)
    {
        M20::Settings::Presets source{ FIXED_TEST_SCHEMA };
        source.GetPreset(0).GetHighscores().Insert("FIXED", 100);
        source.GetPreset(0).GetSettings().GetValue("Level")->SetInt(1);
        ASSERT_TRUE(source.SetLastSelectedIndex(0));
        ASSERT_TRUE(source.Add());
        ASSERT_TRUE(source.Rename(3, "MINE"));
        source.GetPreset(3).GetSettings().GetValue("Level")->SetInt(7);
        ASSERT_TRUE(source.SetLastSelectedIndex(3));

        std::array<uint8_t,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE> buffer{};
        const uint16_t length =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, buffer.data(), buffer.size());
        ASSERT_GT(length, 0U);

        M20::Settings::Presets decoded{ FIXED_TEST_SCHEMA };
        ASSERT_TRUE(M20::Settings::ApplicationFileSerializer::Decode(
            buffer.data(), length, EApplicationId::Pong,
            FIXED_TEST_SCHEMA, decoded));

        ASSERT_EQ(decoded.GetCount(), 4U);
        EXPECT_EQ(decoded.GetFixedCount(), 2U);
        EXPECT_EQ(decoded.GetPreset(0).GetName(), "Fast");
        EXPECT_EQ(decoded.GetPreset(0).GetSettings()
            .GetValue("Level")->GetInt(), 9);
        EXPECT_EQ(decoded.GetPreset(0).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(decoded.GetPreset(0).GetHighscores()
            .GetEntries()[0].GetScore(), 100U);
        EXPECT_EQ(decoded.GetPreset(1).GetName(), "Safe");
        EXPECT_EQ(decoded.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(decoded.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(decoded.GetPreset(3).GetSettings()
            .GetValue("Level")->GetInt(), 7);
        EXPECT_EQ(decoded.GetLastSelectedIndex(), 3U);
    }

    TEST(HighscoresRepositoryTest, ChangedSettingIsWrittenInChunksAndKeptAfterReload)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        auto& presets = repository.EditPresets(EApplicationId::Pong);
        presets.SetLastSelectedIndex(0);
        while (presets.Add())
        {
        }
        ASSERT_EQ(presets.GetCount(), 8U);
        auto* maxScore =
            presets.GetPreset(2).GetSettings().GetValue("Target Score");
        ASSERT_NE(maxScore, nullptr);
        maxScore->SetInt(17);

        // Store sends one chunk at a time. Each chunk needs a status response.
        fixture.spiOutputMessages.Clear();
        repository.Store(EApplicationId::Pong);
        ASSERT_TRUE(repository.IsWriteActive());

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            file{};
        size_t written = 0;
        size_t chunkCount = 0;
        bool lastChunkSeen = false;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
            EXPECT_EQ(message.offset, written);
            ASSERT_GT(message.dataLength, 0U);
            ASSERT_LE(message.dataLength,
                M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
            ASSERT_LE(message.offset + message.dataLength, file.size());
            for (uint16_t index = 0; index < message.dataLength; index++)
            {
                file[message.offset + index] = message.data[index];
            }
            written += message.dataLength;
            lastChunkSeen = message.lastChunk;
            ++chunkCount;

            M30::Spi::SpiInputQueue::Message status{};
            status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
            status.requestId = message.requestId;
            status.status = M30::Spi::EFileStatus::Ok;
            repository.OnFileStatus(status);
        }
        EXPECT_TRUE(lastChunkSeen);
        EXPECT_GT(chunkCount, 4U);
        EXPECT_EQ(written,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE);

        // Reopen with a new repository and load the stored bytes from the file.
        SendFixture loadFixture;
        M20::Games::HighscoresRepository reloaded{
            loadFixture.spiOutputWriter };
        reloaded.RequestLoad(EApplicationId::Pong);
        size_t readOffset = 0;
        while (reloaded.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading)
        {
            ASSERT_FALSE(loadFixture.spiOutputMessages.sent.empty());
            const auto request = loadFixture.spiOutputMessages.sent.front();
            loadFixture.spiOutputMessages.Clear();
            ASSERT_TRUE(request.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Read);
            EXPECT_EQ(request.offset, readOffset);

            M30::Spi::SpiInputQueue::Message status{};
            status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
            status.requestId = request.requestId;
            status.status = M30::Spi::EFileStatus::Ok;
            reloaded.OnFileStatus(status);

            const size_t remaining = written - readOffset;
            const size_t chunkLength = std::min<size_t>(remaining,
                M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
            const bool lastChunk = (readOffset + chunkLength) >= written;
            reloaded.OnFileDataChunk(MakeChunk(request.requestId,
                file.data() + readOffset,
                static_cast<uint16_t>(chunkLength),
                lastChunk));
            readOffset += chunkLength;
        }

        EXPECT_EQ(reloaded.GetStatus(EApplicationId::Pong),
            M20::Games::EHighscoresStatus::Loaded);
        const auto& loaded = reloaded.EditPresets(EApplicationId::Pong);
        EXPECT_EQ(loaded.GetCount(), 8U);
        const auto* loadedMax =
            loaded.GetPreset(2).GetSettings().GetValue("Target Score");
        ASSERT_NE(loadedMax, nullptr);
        EXPECT_EQ(loadedMax->GetInt(), 17);
    }

    TEST(HighscoresRepositoryTest, BackToBackStoresWriteBothApplications)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        auto& pong = repository.EditPresets(EApplicationId::Pong);
        pong.SetLastSelectedIndex(0);
        while (pong.Add())
        {
        }
        pong.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        auto& autoRun = repository.EditPresets(EApplicationId::AutoRun);
        autoRun.GetPreset(2).GetSettings().GetValue("Brightness")->SetInt(75);

        // Store two applications right after each other. Pong writes 7 chunks,
        // so the AutoRun store arrives while Pong is still writing.
        fixture.spiOutputMessages.Clear();
        repository.Store(EApplicationId::Pong);
        repository.Store(EApplicationId::AutoRun);
        ASSERT_TRUE(repository.IsWriteActive());

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            pongFile{};
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            autoRunFile{};
        size_t pongWritten = 0;
        size_t autoRunWritten = 0;
        size_t pongChunks = 0;
        size_t autoRunChunks = 0;
        bool sawAutoRun = false;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            const std::string path(message.fileName.data());
            if (path == "/apps/app_01.bin")
            {
                EXPECT_FALSE(sawAutoRun);
                ASSERT_LE(static_cast<size_t>(message.offset) +
                    message.dataLength, pongFile.size());
                for (uint16_t index = 0; index < message.dataLength; index++)
                {
                    pongFile[message.offset + index] = message.data[index];
                }
                pongWritten += message.dataLength;
                ++pongChunks;
            }
            else if (path == "/apps/app_02.bin")
            {
                sawAutoRun = true;
                ASSERT_LE(static_cast<size_t>(message.offset) +
                    message.dataLength, autoRunFile.size());
                for (uint16_t index = 0; index < message.dataLength; index++)
                {
                    autoRunFile[message.offset + index] = message.data[index];
                }
                autoRunWritten += message.dataLength;
                ++autoRunChunks;
            }
            else
            {
                FAIL() << "Unexpected path " << path;
            }

            M30::Spi::SpiInputQueue::Message status{};
            status.type = M30::Spi::SpiInputQueue::Message::EType::FileStatus;
            status.requestId = message.requestId;
            status.status = M30::Spi::EFileStatus::Ok;
            repository.OnFileStatus(status);
        }

        EXPECT_TRUE(sawAutoRun);
        EXPECT_GT(pongChunks, 4U);
        EXPECT_EQ(pongWritten,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE);
        EXPECT_EQ(autoRunChunks, 3U);
        EXPECT_EQ(autoRunWritten, 12U + (3U * 388U));

        auto reload = [](SendFixture& loadFixture,
                          EApplicationId applicationId,
                          const uint8_t* data,
                          size_t length)
        {
            M20::Games::HighscoresRepository reloaded{
                loadFixture.spiOutputWriter };
            reloaded.RequestLoad(applicationId);
            size_t readOffset = 0;
            while (reloaded.GetStatus(applicationId) ==
                M20::Games::EHighscoresStatus::Loading)
            {
                EXPECT_FALSE(loadFixture.spiOutputMessages.sent.empty());
                const auto request =
                    loadFixture.spiOutputMessages.sent.front();
                loadFixture.spiOutputMessages.Clear();
                EXPECT_TRUE(request.type ==
                    M30::Spi::SpiOutputQueue::Message::EType::Read);
                M30::Spi::SpiInputQueue::Message status{};
                status.type =
                    M30::Spi::SpiInputQueue::Message::EType::FileStatus;
                status.requestId = request.requestId;
                status.status = M30::Spi::EFileStatus::Ok;
                reloaded.OnFileStatus(status);
                const size_t remaining = length - readOffset;
                const size_t chunkLength = std::min<size_t>(remaining,
                    M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
                const bool lastChunk =
                    (readOffset + chunkLength) >= length;
                reloaded.OnFileDataChunk(MakeChunk(request.requestId,
                    data + readOffset,
                    static_cast<uint16_t>(chunkLength),
                    lastChunk));
                readOffset += chunkLength;
            }
            EXPECT_EQ(reloaded.GetStatus(applicationId),
                M20::Games::EHighscoresStatus::Loaded);
            return reloaded.EditPresets(applicationId);
        };

        SendFixture pongLoadFixture;
        const auto loadedPong = reload(pongLoadFixture, EApplicationId::Pong,
            pongFile.data(), pongWritten);
        ASSERT_EQ(loadedPong.GetCount(), 8U);
        ASSERT_NE(loadedPong.GetPreset(0).GetSettings().GetValue("Target Score"),
            nullptr);
        EXPECT_EQ(
            loadedPong.GetPreset(2).GetSettings().GetValue("Target Score")->GetInt(),
            17);

        SendFixture autoRunLoadFixture;
        const auto loadedAutoRun = reload(autoRunLoadFixture,
            EApplicationId::AutoRun, autoRunFile.data(), autoRunWritten);
        ASSERT_EQ(loadedAutoRun.GetCount(), 3U);
        ASSERT_NE(loadedAutoRun.GetPreset(2).GetSettings().GetValue("Brightness"),
            nullptr);
        EXPECT_EQ(loadedAutoRun.GetPreset(2).GetSettings()
            .GetValue("Brightness")->GetInt(), 75);
    }

    TEST(HighscoresRepositoryTest, WriteErrorRetriesAndThenWritesWholeFile)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        auto& presets = repository.EditPresets(EApplicationId::Pong);
        presets.SetLastSelectedIndex(0);
        while (presets.Add())
        {
        }
        presets.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);

        fixture.spiOutputMessages.Clear();
        repository.Store(EApplicationId::Pong);
        ASSERT_TRUE(repository.IsWriteActive());

        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            file{};
        size_t written = 0;
        size_t chunks = 0;
        int errors = 0;
        int statusOk = 0;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
            ++chunks;

            // Fail the first two attempts of chunk 0. Each retry starts again
            // at offset 0.
            if (errors < 2)
            {
                EXPECT_EQ(message.offset, 0U);
                ++errors;
                repository.OnFileStatus(MakeFileStatus(
                    message.requestId, M30::Spi::EFileStatus::WriteError));
                EXPECT_TRUE(repository.IsWriteActive());
                continue;
            }

            EXPECT_EQ(message.offset, written);
            for (uint16_t index = 0; index < message.dataLength; index++)
            {
                file[message.offset + index] = message.data[index];
            }
            written += message.dataLength;
            ++statusOk;
            repository.OnFileStatus(MakeFileStatus(
                message.requestId, M30::Spi::EFileStatus::Ok));
        }

        EXPECT_EQ(errors, 2);
        EXPECT_EQ(chunks, 9U);
        EXPECT_EQ(statusOk, 7);
        EXPECT_EQ(written,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE);

        SendFixture loadFixture;
        const auto loaded = LoadPresetsFromFile(loadFixture,
            EApplicationId::Pong, file.data(), written);
        ASSERT_EQ(loaded.GetCount(), 8U);
        ASSERT_NE(loaded.GetPreset(2).GetSettings().GetValue("Target Score"),
            nullptr);
        EXPECT_EQ(
            loaded.GetPreset(2).GetSettings().GetValue("Target Score")->GetInt(),
            17);
    }

    TEST(HighscoresRepositoryTest, PendingApplicationWritesAfterWriteError)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        auto& pong = repository.EditPresets(EApplicationId::Pong);
        pong.SetLastSelectedIndex(0);
        while (pong.Add())
        {
        }
        pong.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        repository.EditPresets(EApplicationId::AutoRun)
            .GetPreset(2).GetSettings().GetValue("Brightness")->SetInt(75);

        fixture.spiOutputMessages.Clear();
        repository.Store(EApplicationId::Pong);
        repository.Store(EApplicationId::AutoRun);

        // Fail Pong three times: the first attempt and two retries.
        for (int attempt = 0; attempt < 3; attempt++)
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
            EXPECT_EQ(message.offset, 0U);
            repository.OnFileStatus(MakeFileStatus(
                message.requestId, M30::Spi::EFileStatus::WriteError));
        }

        // After the last error, the pending AutoRun write starts.
        ASSERT_TRUE(repository.IsWriteActive());
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            autoRunFile{};
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            pongFile{};
        size_t autoRunWritten = 0;
        size_t pongWritten = 0;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            const std::string path(message.fileName.data());
            if (path == "/apps/app_02.bin")
            {
                for (uint16_t index = 0; index < message.dataLength; index++)
                {
                    autoRunFile[message.offset + index] = message.data[index];
                }
                autoRunWritten += message.dataLength;
            }
            else
            {
                ASSERT_EQ(path, "/apps/app_01.bin");
                EXPECT_EQ(message.offset, pongWritten);
                for (uint16_t index = 0; index < message.dataLength; index++)
                {
                    pongFile[message.offset + index] = message.data[index];
                }
                pongWritten += message.dataLength;
            }
            repository.OnFileStatus(MakeFileStatus(
                message.requestId, M30::Spi::EFileStatus::Ok));
        }
        EXPECT_EQ(autoRunWritten, 12U + (3U * 388U));
        EXPECT_EQ(pongWritten,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE);

        SendFixture autoRunLoadFixture;
        const auto loadedAutoRun = LoadPresetsFromFile(autoRunLoadFixture,
            EApplicationId::AutoRun, autoRunFile.data(), autoRunWritten);
        ASSERT_EQ(loadedAutoRun.GetCount(), 3U);
        ASSERT_NE(loadedAutoRun.GetPreset(2).GetSettings()
            .GetValue("Brightness"), nullptr);
        EXPECT_EQ(loadedAutoRun.GetPreset(2).GetSettings()
            .GetValue("Brightness")->GetInt(), 75);

        SendFixture pongLoadFixture;
        const auto loadedPong = LoadPresetsFromFile(pongLoadFixture,
            EApplicationId::Pong, pongFile.data(), pongWritten);
        ASSERT_EQ(loadedPong.GetCount(), 8U);
        ASSERT_NE(loadedPong.GetPreset(2).GetSettings().GetValue("Target Score"),
            nullptr);
        EXPECT_EQ(
            loadedPong.GetPreset(2).GetSettings().GetValue("Target Score")->GetInt(),
            17);
    }

    TEST(HighscoresRepositoryTest, ResetStopsActiveWriteAndStartsPendingWrite)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        auto& pong = repository.EditPresets(EApplicationId::Pong);
        pong.SetLastSelectedIndex(0);
        while (pong.Add())
        {
        }
        pong.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        repository.EditPresets(EApplicationId::AutoRun)
            .GetPreset(2).GetSettings().GetValue("Brightness")->SetInt(75);

        fixture.spiOutputMessages.Clear();
        repository.Store(EApplicationId::Pong);
        repository.Store(EApplicationId::AutoRun);
        ASSERT_TRUE(repository.IsWriteActive());
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const auto pongChunk = fixture.spiOutputMessages.sent.front();
        ASSERT_TRUE(pongChunk.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Write);
        EXPECT_EQ(std::string(pongChunk.fileName.data()), "/apps/app_01.bin");
        fixture.spiOutputMessages.Clear();

        // The file is not loaded yet. Reset stops the Pong write, starts the
        // pending AutoRun write and reads the Pong file first. Pong is not
        // deleted and its presets and settings stay in memory.
        repository.Reset(EApplicationId::Pong);
        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 0U);
        EXPECT_EQ(repository.EditPresets(EApplicationId::Pong).GetCount(), 8U);
        EXPECT_EQ(repository.EditPresets(EApplicationId::Pong)
            .GetPreset(2).GetSettings().GetValue("Target Score")->GetInt(), 17);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading);
        ASSERT_TRUE(repository.IsWriteActive());
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 2U);

        bool sawAutoRunWrite = false;
        bool sawPongRead = false;
        bool sawDelete = false;
        for (const auto& message : fixture.spiOutputMessages.sent)
        {
            const std::string path(message.fileName.data());
            if ((message.type ==
                    M30::Spi::SpiOutputQueue::Message::EType::Write) &&
                (path == "/apps/app_02.bin"))
            {
                sawAutoRunWrite = true;
            }
            if ((message.type ==
                    M30::Spi::SpiOutputQueue::Message::EType::Read) &&
                (path == "/apps/app_01.bin"))
            {
                sawPongRead = true;
            }
            if (message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Delete)
            {
                sawDelete = true;
            }
        }
        EXPECT_TRUE(sawAutoRunWrite);
        EXPECT_TRUE(sawPongRead);
        EXPECT_FALSE(sawDelete);

        const auto autoRunChunk = fixture.spiOutputMessages.sent[0];
        fixture.spiOutputMessages.Clear();

        // A late status for the stopped Pong write must be ignored.
        repository.OnFileStatus(MakeFileStatus(
            pongChunk.requestId, M30::Spi::EFileStatus::Ok));
        EXPECT_TRUE(repository.IsWriteActive());
        EXPECT_TRUE(fixture.spiOutputMessages.sent.empty());

        repository.OnFileStatus(MakeFileStatus(
            autoRunChunk.requestId, M30::Spi::EFileStatus::Ok));
        ASSERT_TRUE(repository.IsWriteActive());
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            autoRunFile{};
        size_t autoRunWritten = 0;
        for (uint16_t index = 0; index < autoRunChunk.dataLength; index++)
        {
            autoRunFile[index] = autoRunChunk.data[index];
        }
        autoRunWritten += autoRunChunk.dataLength;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()),
                "/apps/app_02.bin");
            for (uint16_t index = 0; index < message.dataLength; index++)
            {
                autoRunFile[message.offset + index] = message.data[index];
            }
            autoRunWritten += message.dataLength;
            repository.OnFileStatus(MakeFileStatus(
                message.requestId, M30::Spi::EFileStatus::Ok));
        }
        EXPECT_EQ(autoRunWritten, 12U + (3U * 388U));
        SendFixture autoRunLoadFixture;
        const auto loadedAutoRun = LoadPresetsFromFile(autoRunLoadFixture,
            EApplicationId::AutoRun, autoRunFile.data(), autoRunWritten);
        ASSERT_EQ(loadedAutoRun.GetCount(), 3U);
        ASSERT_NE(loadedAutoRun.GetPreset(2).GetSettings()
            .GetValue("Brightness"), nullptr);
        EXPECT_EQ(loadedAutoRun.GetPreset(2).GetSettings()
            .GetValue("Brightness")->GetInt(), 75);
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
        EXPECT_EQ(message.length,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE);
    }

    TEST(HighscoresRepositoryTest, LoadedChunkPopulatesHighscores)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        source.GetSelectedPreset().GetHighscores().Insert("ALICE", 500);
        std::array<uint8_t, M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE>
            buffer{};
        const uint16_t length =
            M20::Settings::ApplicationFileSerializer::Encode(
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

        size_t readOffset = 0;
        size_t sentIndex = 1;
        uint8_t currentRequestId = requestId;
        while (readOffset < length)
        {
            const size_t chunkLength = std::min<size_t>(
                length - readOffset,
                M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
            const bool lastChunk = (readOffset + chunkLength) >= length;
            repository.OnFileDataChunk(MakeChunk(currentRequestId,
                buffer.data() + readOffset,
                static_cast<uint16_t>(chunkLength),
                lastChunk));
            readOffset += chunkLength;
            if (!lastChunk)
            {
                ASSERT_LT(sentIndex, fixture.spiOutputMessages.sent.size());
                const auto& request =
                    fixture.spiOutputMessages.sent[sentIndex];
                EXPECT_TRUE(request.type ==
                    M30::Spi::SpiOutputQueue::Message::EType::Read);
                currentRequestId = request.requestId;
                ++sentIndex;
                status.requestId = currentRequestId;
                repository.OnFileStatus(status);
            }
        }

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

    TEST(HighscoresRepositoryTest,
         ResetClearsHighscoresAndKeepsPresetsAndSettings)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        // Load an existing file (none yet) so the presets are loaded.
        repository.RequestLoad(EApplicationId::Pong);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const uint8_t loadRequestId =
            fixture.spiOutputMessages.sent[0].requestId;
        fixture.spiOutputMessages.Clear();
        repository.OnFileStatus(
            MakeFileStatus(loadRequestId, M30::Spi::EFileStatus::FileNotFound));
        ASSERT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);

        auto& presets = repository.EditPresets(EApplicationId::Pong);
        ASSERT_TRUE(presets.Add());
        ASSERT_TRUE(presets.Rename(3, "MINE"));
        presets.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        presets.GetPreset(3).GetSettings().GetValue("Target Score")->SetInt(9);
        presets.GetPreset(2).GetHighscores().Insert("ALICE", 100);
        presets.GetPreset(3).GetHighscores().Insert("BOB", 200);
        ASSERT_TRUE(presets.SetLastSelectedIndex(3));

        fixture.spiOutputMessages.Clear();
        repository.Reset(EApplicationId::Pong);

        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 0U);
        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(presets.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Target Score")->GetInt(), 17);
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 9);
        EXPECT_EQ(presets.GetLastSelectedIndex(), 3U);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);

        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const auto& message = fixture.spiOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Write);
        EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
    }

    TEST(HighscoresRepositoryTest, ResetLoadsFileBeforeClearingHighscores)
    {
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        ASSERT_TRUE(source.SetLastSelectedIndex(2));
        ASSERT_TRUE(source.Add());
        ASSERT_TRUE(source.Rename(3, "MINE"));
        source.GetPreset(3).GetSettings().GetValue("Target Score")->SetInt(9);
        source.GetPreset(2).GetHighscores().Insert("ALICE", 100);
        source.GetPreset(3).GetHighscores().Insert("BOB", 200);
        ASSERT_TRUE(source.SetLastSelectedIndex(3));

        std::array<uint8_t,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE> file{};
        const uint16_t fileLength =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, file.data(), file.size());
        ASSERT_GT(fileLength, 0U);

        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        // The file is not loaded: Reset reads it first, then clears the
        // highscores and writes it back.
        repository.Reset(EApplicationId::Pong);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        EXPECT_TRUE(fixture.spiOutputMessages.sent[0].type ==
            M30::Spi::SpiOutputQueue::Message::EType::Read);

        size_t readOffset = 0;
        while (repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading)
        {
            ASSERT_FALSE(fixture.spiOutputMessages.sent.empty());
            const auto request = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(request.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Read);
            EXPECT_EQ(request.offset, readOffset);
            repository.OnFileStatus(
                MakeFileStatus(request.requestId, M30::Spi::EFileStatus::Ok));
            const size_t remaining = fileLength - readOffset;
            const size_t chunkLength = std::min<size_t>(remaining,
                M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
            repository.OnFileDataChunk(MakeChunk(request.requestId,
                file.data() + readOffset,
                static_cast<uint16_t>(chunkLength),
                (readOffset + chunkLength) >= fileLength));
            readOffset += chunkLength;
        }

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);
        EXPECT_EQ(repository.Get(EApplicationId::Pong).GetCount(), 0U);
        auto& presets = repository.EditPresets(EApplicationId::Pong);
        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 9);
        EXPECT_EQ(presets.GetLastSelectedIndex(), 3U);

        ASSERT_TRUE(repository.IsWriteActive());
        std::array<uint8_t,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE> writtenFile{};
        size_t written = 0;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()),
                "/apps/app_01.bin");
            for (uint16_t index = 0; index < message.dataLength; index++)
            {
                writtenFile[message.offset + index] = message.data[index];
            }
            written += message.dataLength;
            repository.OnFileStatus(MakeFileStatus(
                message.requestId, M30::Spi::EFileStatus::Ok));
        }
        EXPECT_EQ(written, 12U + (4U * 388U));

        SendFixture reloadFixture;
        const auto loaded = LoadPresetsFromFile(reloadFixture,
            EApplicationId::Pong, writtenFile.data(), written);
        ASSERT_EQ(loaded.GetCount(), 4U);
        EXPECT_EQ(loaded.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(loaded.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 9);
        EXPECT_EQ(loaded.GetPreset(2).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(loaded.GetPreset(3).GetHighscores().GetCount(), 0U);
        EXPECT_EQ(loaded.GetLastSelectedIndex(), 3U);
    }

    TEST(FixedPresetsTest,
         ResetSettingsRestoresDefaultsAndKeepsNamesAndHighscores)
    {
        M20::Settings::Presets presets{ FIXED_TEST_SCHEMA };
        ASSERT_TRUE(presets.Add());
        ASSERT_TRUE(presets.Rename(3, "MINE"));
        presets.GetPreset(0).GetSettings().GetValue("Level")->SetInt(1);
        presets.GetPreset(2).GetSettings().GetValue("Label")->SetString("CHANGED");
        presets.GetPreset(2).GetSettings().GetValue("Sound")->SetBool(false);
        presets.GetPreset(3).GetSettings().GetValue("Level")->SetInt(4);
        presets.GetPreset(0).GetHighscores().Insert("FAST", 100);
        presets.GetPreset(2).GetHighscores().Insert("DEF", 200);
        presets.GetPreset(3).GetHighscores().Insert("MINE", 300);
        ASSERT_TRUE(presets.SetLastSelectedIndex(3));

        presets.ResetSettings();

        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetFixedCount(), 2U);
        EXPECT_EQ(presets.GetLastSelectedIndex(), 3U);
        EXPECT_EQ(presets.GetPreset(0).GetName(), "Fast");
        EXPECT_EQ(
            presets.GetPreset(0).GetSettings().GetValue("Level")->GetInt(), 9);
        EXPECT_EQ(presets.GetPreset(0).GetSettings()
            .GetValue("Label")->GetString(), "TURBO");
        EXPECT_EQ(presets.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(
            presets.GetPreset(2).GetSettings().GetValue("Level")->GetInt(), 5);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Rate")->GetFloat(), 1.0F);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Label")->GetString(), "BASE");
        EXPECT_TRUE(presets.GetPreset(2).GetSettings()
            .GetValue("Sound")->GetBool());
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Mode")->GetEnumIndex(), 0U);
        EXPECT_EQ(presets.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(
            presets.GetPreset(3).GetSettings().GetValue("Level")->GetInt(), 5);
        EXPECT_EQ(presets.GetPreset(0).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores()
            .GetEntries()[0].GetScore(), 300U);
    }

    TEST(HighscoresRepositoryTest,
         ResetSettingsRestoresDefaultsAndKeepsPresetsAndHighscores)
    {
        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.RequestLoad(EApplicationId::Pong);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const uint8_t loadRequestId =
            fixture.spiOutputMessages.sent[0].requestId;
        fixture.spiOutputMessages.Clear();
        repository.OnFileStatus(
            MakeFileStatus(loadRequestId, M30::Spi::EFileStatus::FileNotFound));
        ASSERT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);

        auto& presets = repository.EditPresets(EApplicationId::Pong);
        ASSERT_TRUE(presets.Add());
        ASSERT_TRUE(presets.Rename(3, "MINE"));
        presets.GetPreset(0).GetSettings().GetValue("Target Score")->SetInt(15);
        presets.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        presets.GetPreset(3).GetSettings().GetValue("Target Score")->SetInt(9);
        presets.GetPreset(2).GetHighscores().Insert("ALICE", 100);
        presets.GetPreset(3).GetHighscores().Insert("BOB", 200);
        ASSERT_TRUE(presets.SetLastSelectedIndex(3));

        fixture.spiOutputMessages.Clear();
        repository.ResetSettings(EApplicationId::Pong);

        // Settings are back at their defaults; fixed presets keep fixed values.
        EXPECT_EQ(presets.GetPreset(0).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(1).GetSettings()
            .GetValue("Target Score")->GetInt(), 10);
        EXPECT_EQ(presets.GetPreset(1).GetSettings()
            .GetValue("Paddle Size")->GetEnumIndex(), 0);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);

        // Presets, names, selected preset and highscores stay.
        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(presets.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(presets.GetLastSelectedIndex(), 3U);
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 1U);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);

        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        const auto& message = fixture.spiOutputMessages.sent[0];
        EXPECT_TRUE(message.type ==
            M30::Spi::SpiOutputQueue::Message::EType::Write);
        EXPECT_EQ(std::string(message.fileName.data()), "/apps/app_01.bin");
    }

    TEST(HighscoresRepositoryTest, ResetSettingsLoadsFileBeforeRestoringDefaults)
    {
        const auto& schema =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        M20::Settings::Presets source{ schema };
        ASSERT_TRUE(source.SetLastSelectedIndex(2));
        ASSERT_TRUE(source.Add());
        ASSERT_TRUE(source.Rename(3, "MINE"));
        source.GetPreset(2).GetSettings().GetValue("Target Score")->SetInt(17);
        source.GetPreset(3).GetSettings().GetValue("Target Score")->SetInt(9);
        source.GetPreset(2).GetHighscores().Insert("ALICE", 100);
        source.GetPreset(3).GetHighscores().Insert("BOB", 200);
        ASSERT_TRUE(source.SetLastSelectedIndex(3));

        std::array<uint8_t,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE> file{};
        const uint16_t fileLength =
            M20::Settings::ApplicationFileSerializer::Encode(
                source, EApplicationId::Pong, file.data(), file.size());
        ASSERT_GT(fileLength, 0U);

        SendFixture fixture;
        M20::Games::HighscoresRepository repository{
            fixture.spiOutputWriter };

        repository.ResetSettings(EApplicationId::Pong);
        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading);
        ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
        EXPECT_TRUE(fixture.spiOutputMessages.sent[0].type ==
            M30::Spi::SpiOutputQueue::Message::EType::Read);

        size_t readOffset = 0;
        while (repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loading)
        {
            ASSERT_FALSE(fixture.spiOutputMessages.sent.empty());
            const auto request = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(request.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Read);
            EXPECT_EQ(request.offset, readOffset);
            repository.OnFileStatus(
                MakeFileStatus(request.requestId, M30::Spi::EFileStatus::Ok));
            const size_t remaining = fileLength - readOffset;
            const size_t chunkLength = std::min<size_t>(remaining,
                M20::Settings::ApplicationFileFormat::SPI_CHUNK_SIZE);
            repository.OnFileDataChunk(MakeChunk(request.requestId,
                file.data() + readOffset,
                static_cast<uint16_t>(chunkLength),
                (readOffset + chunkLength) >= fileLength));
            readOffset += chunkLength;
        }

        EXPECT_TRUE(repository.GetStatus(EApplicationId::Pong) ==
            M20::Games::EHighscoresStatus::Loaded);
        auto& presets = repository.EditPresets(EApplicationId::Pong);
        ASSERT_EQ(presets.GetCount(), 4U);
        EXPECT_EQ(presets.GetPreset(2).GetName(), "Default");
        EXPECT_EQ(presets.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(presets.GetLastSelectedIndex(), 3U);
        EXPECT_EQ(presets.GetPreset(2).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(presets.GetPreset(2).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(presets.GetPreset(3).GetHighscores()
            .GetEntries()[0].GetScore(), 200U);

        ASSERT_TRUE(repository.IsWriteActive());
        std::array<uint8_t,
            M20::Settings::ApplicationFileFormat::MAX_FILE_SIZE> writtenFile{};
        size_t written = 0;
        while (repository.IsWriteActive())
        {
            ASSERT_EQ(fixture.spiOutputMessages.sent.size(), 1U);
            const auto message = fixture.spiOutputMessages.sent.front();
            fixture.spiOutputMessages.Clear();
            ASSERT_TRUE(message.type ==
                M30::Spi::SpiOutputQueue::Message::EType::Write);
            EXPECT_EQ(std::string(message.fileName.data()),
                "/apps/app_01.bin");
            for (uint16_t index = 0; index < message.dataLength; index++)
            {
                writtenFile[message.offset + index] = message.data[index];
            }
            written += message.dataLength;
            repository.OnFileStatus(
                MakeFileStatus(message.requestId, M30::Spi::EFileStatus::Ok));
        }
        EXPECT_EQ(written, 12U + (4U * 388U));

        SendFixture reloadFixture;
        const auto loaded = LoadPresetsFromFile(reloadFixture,
            EApplicationId::Pong, writtenFile.data(), written);
        ASSERT_EQ(loaded.GetCount(), 4U);
        EXPECT_EQ(loaded.GetPreset(3).GetName(), "MINE");
        EXPECT_EQ(loaded.GetPreset(3).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(loaded.GetPreset(2).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(loaded.GetPreset(3).GetHighscores().GetCount(), 1U);
        EXPECT_EQ(loaded.GetLastSelectedIndex(), 3U);
    }

    TEST(FixedPresetsTest, PongAndAutoRunFixedPresetsMatchTheirSchemas)
    {
        const auto& pong =
            M20::Settings::SettingsSchemas::Get(EApplicationId::Pong);
        EXPECT_TRUE(M20::Settings::Presets::IsValidFixedPresets(pong));
        const auto& autoRun =
            M20::Settings::SettingsSchemas::Get(EApplicationId::AutoRun);
        EXPECT_TRUE(M20::Settings::Presets::IsValidFixedPresets(autoRun));

        const M20::Settings::Presets pongPresets{ pong };
        EXPECT_EQ(pongPresets.GetFixedCount(), 2U);
        EXPECT_EQ(pongPresets.GetPreset(0).GetName(), "Classic");
        EXPECT_EQ(pongPresets.GetPreset(1).GetName(), "Turbo");
        EXPECT_EQ(pongPresets.GetPreset(0).GetSettings()
            .GetValue("Target Score")->GetInt(), 11);
        EXPECT_EQ(pongPresets.GetPreset(1).GetSettings()
            .GetValue("Target Score")->GetInt(), 10);
        EXPECT_EQ(pongPresets.GetPreset(1).GetSettings()
            .GetValue("Paddle Size")->GetEnumIndex(), 0);

        const M20::Settings::Presets autoRunPresets{ autoRun };
        EXPECT_EQ(autoRunPresets.GetFixedCount(), 2U);
        EXPECT_EQ(autoRunPresets.GetPreset(0).GetName(), "Standard");
        EXPECT_EQ(autoRunPresets.GetPreset(1).GetName(), "Clock");
        EXPECT_EQ(autoRunPresets.GetPreset(1).GetSettings()
            .GetValue("Demo Mode")->GetEnumIndex(), 2U);
    }
}
