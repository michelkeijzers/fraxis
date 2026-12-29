// @file DirtyAndInitializableTests.cpp
// Copyright (c) 2026 Michel Keijzers
// SPDX-License-Identifier: GPL-3.0-only

#include "TestFramework.hpp"
#include "M90_Utilities/Dirty/Dirty.hpp"
#include "M90_Utilities/Initializable/Initializable.hpp"

namespace
{
    class TestInitializable final : public M90::Initializable::Initializable
    {
    public:
        void Initialize() override
        {
            ++initializeCalls;
            MarkInitialized();
        }

        int initializeCalls = 0;
    };

    TEST(M90Dirty, NewObjectIsNotDirty)
    {
        M90::Dirty::Dirty dirty;
        CHECK(!dirty.IsDirty());
    }

    TEST(M90Dirty, MarkDirtySetsDirtyState)
    {
        M90::Dirty::Dirty dirty;
        dirty.MarkDirty();
        CHECK(dirty.IsDirty());
    }

    TEST(M90Dirty, ClearDirtyResetsDirtyState)
    {
        M90::Dirty::Dirty dirty;
        dirty.MarkDirty();
        dirty.ClearDirty();
        CHECK(!dirty.IsDirty());
    }

    TEST(M90Dirty, DirtyStateCanBeToggledRepeatedly)
    {
        M90::Dirty::Dirty dirty;
        dirty.MarkDirty();
        dirty.MarkDirty();
        CHECK(dirty.IsDirty());
        dirty.ClearDirty();
        dirty.MarkDirty();
        CHECK(dirty.IsDirty());
    }

    TEST(M90Initializable, NewObjectIsNotInitialized)
    {
        TestInitializable initializable;
        CHECK(!initializable.IsInitialized());
        CHECK_EQ(initializable.initializeCalls, 0);
    }

    TEST(M90Initializable, InitializeMarksObjectAsInitialized)
    {
        TestInitializable initializable;
        initializable.Initialize();
        CHECK(initializable.IsInitialized());
        CHECK_EQ(initializable.initializeCalls, 1);
    }

    TEST(M90Initializable, MarkInitializedSetsInitializedState)
    {
        TestInitializable initializable;
        initializable.MarkInitialized();
        CHECK(initializable.IsInitialized());
        CHECK_EQ(initializable.initializeCalls, 0);
    }
}
