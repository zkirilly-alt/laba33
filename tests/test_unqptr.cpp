#include <gtest/gtest.h>
#include <utility>
#include "UnqPtr.hpp"

using namespace smart_ptr;

TEST(UnqPtr, DefaultIsNull) {
    UnqPtr<int> p;
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST(UnqPtr, StoresAndDereferences) {
    UnqPtr<int> p(new int(7));
    ASSERT_TRUE(static_cast<bool>(p));
    EXPECT_EQ(*p, 7);
}

TEST(UnqPtr, MoveTransfersOwnership) {
    UnqPtr<int> a(new int(10));
    UnqPtr<int> b = std::move(a);
    EXPECT_FALSE(static_cast<bool>(a));
    EXPECT_EQ(*b, 10);
}

TEST(UnqPtr, ReleaseReturnsRawPointer) {
    UnqPtr<int> p(new int(5));
    int* raw = p.release();
    EXPECT_FALSE(static_cast<bool>(p));
    EXPECT_EQ(*raw, 5);
    delete raw;
}

TEST(UnqPtr, ResetDeletesOld) {
    UnqPtr<int> p(new int(1));
    p.reset(new int(2));
    EXPECT_EQ(*p, 2);
}

TEST(UnqPtr, ArraySpecialization) {
    UnqPtr<int[]> arr(new int[3]);
    arr[0] = 10;
    arr[1] = 20;
    arr[2] = 30;
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
    EXPECT_EQ(arr[2], 30);
}
