// @file ApplicationArenaTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include <gtest/gtest.h>
#include "../../../main/M20_Applications/ApplicationArena.hpp"
#include <cstdint>

namespace M20::ApplicationArenaTests
{
    namespace
    {
        class TestObject
        {
        public:
            explicit TestObject(uint32_t value)
            : _value(value)
            {
                ++constructCalls;
            }

            ~TestObject()
            {
                ++destructCalls;
            }

            uint32_t GetValue() const { return _value; }

            static int constructCalls;
            static int destructCalls;

        private:
            uint32_t _value;
        };

        int TestObject::constructCalls = 0;
        int TestObject::destructCalls = 0;
    }

    TEST(ApplicationArenaTest, ConstantsMatchArenaBuffer)
    {
        M20::ApplicationArena arena;
        EXPECT_EQ(M20::ApplicationArena::MAX_APPLICATION_SIZE, 4096);
        EXPECT_EQ(M20::ApplicationArena::ARENA_ALIGNMENT, 16U);
        EXPECT_EQ(arena.GetMemory().size(),
            M20::ApplicationArena::MAX_APPLICATION_SIZE);
    }

    TEST(ApplicationArenaTest, ConstructPlacesObjectAtArenaStart)
    {
        M20::ApplicationArena arena;
        TestObject::constructCalls = 0;
        TestObject::destructCalls = 0;

        TestObject* object = arena.Construct<TestObject>(1234);

        EXPECT_EQ(reinterpret_cast<uint8_t*>(object),
            arena.GetMemory().data());
        const auto address = reinterpret_cast<uintptr_t>(object);
        EXPECT_EQ(address % M20::ApplicationArena::ARENA_ALIGNMENT, 0U);
        EXPECT_EQ(object->GetValue(), 1234U);
        EXPECT_EQ(TestObject::constructCalls, 1);
        EXPECT_EQ(TestObject::destructCalls, 0);

        arena.Destroy(object);
        EXPECT_EQ(TestObject::destructCalls, 1);
    }

    TEST(ApplicationArenaTest, DestroyNullDoesNothing)
    {
        M20::ApplicationArena arena{};
        TestObject::destructCalls = 0;

        arena.Destroy(static_cast<TestObject*>(nullptr));

        EXPECT_EQ(TestObject::destructCalls, 0);
    }
}
