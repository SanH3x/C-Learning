#include "buffer/buffer.hpp"

#include <gtest/gtest.h>

#include <utility>

using memory::Buffer;

TEST(Buffer, StartsZeroInitialized) {
    const Buffer buffer(4);
    ASSERT_EQ(buffer.size(), 4U);
    for (std::size_t i = 0; i < buffer.size(); ++i) {
        EXPECT_EQ(buffer.get(i), 0);
    }
}

TEST(Buffer, DefaultBufferIsEmpty) {
    const Buffer buffer;
    EXPECT_EQ(buffer.size(), 0U);
    EXPECT_EQ(buffer.data(), nullptr);
    EXPECT_FALSE(buffer.get(0).has_value());
}

TEST(Buffer, SetAndGetRespectBounds) {
    Buffer buffer(3);
    EXPECT_TRUE(buffer.set(2, 99));
    EXPECT_EQ(buffer.get(2), 99);
    EXPECT_FALSE(buffer.set(3, 1));
    EXPECT_FALSE(buffer.get(3).has_value());
}

TEST(Buffer, CopyConstructorMakesIndependentCopy) {
    Buffer original(2);
    original.set(0, 7);

    Buffer copy = original;
    copy.set(0, 1);

    EXPECT_NE(copy.data(), original.data());
    EXPECT_EQ(original.get(0), 7);
    EXPECT_EQ(copy.get(0), 1);
}

TEST(Buffer, CopyAssignmentReplacesContents) {
    Buffer source(3);
    source.set(1, 5);
    Buffer target(1);

    target = source;

    EXPECT_EQ(target.size(), 3U);
    EXPECT_EQ(target.get(1), 5);
    EXPECT_NE(target.data(), source.data());
}

TEST(Buffer, SelfAssignmentIsSafe) {
    Buffer buffer(2);
    buffer.set(0, 3);
    Buffer& alias = buffer;
    buffer = alias;
    EXPECT_EQ(buffer.get(0), 3);
}

TEST(Buffer, MoveConstructorStealsStorage) {
    Buffer source(4);
    source.set(0, 11);
    const int* storage = source.data();

    Buffer target = std::move(source);

    EXPECT_EQ(target.data(), storage);
    EXPECT_EQ(target.get(0), 11);
    EXPECT_EQ(source.size(), 0U);
    EXPECT_EQ(source.data(), nullptr);
}

TEST(Buffer, MoveAssignmentStealsStorage) {
    Buffer source(2);
    source.set(1, 8);
    const int* storage = source.data();
    Buffer target(5);

    target = std::move(source);

    EXPECT_EQ(target.data(), storage);
    EXPECT_EQ(target.size(), 2U);
    EXPECT_EQ(source.size(), 0U);
}

TEST(Buffer, MovedFromBufferCanBeReassigned) {
    Buffer source(2);
    Buffer sink = std::move(source);
    source = Buffer(3);
    EXPECT_EQ(source.size(), 3U);
    EXPECT_EQ(sink.size(), 2U);
}
