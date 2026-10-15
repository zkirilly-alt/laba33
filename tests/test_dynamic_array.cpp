#include <gtest/gtest.h>
#include "DynamicArray.hpp"
using namespace smart_ptr;

TEST(DynamicArray, StartsEmpty) {
    DynamicArray<int> arr;
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0u);
}

TEST(DynamicArray, PushBackIncreasesSize) {
    DynamicArray<int> arr;
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(1))));
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(2))));
    EXPECT_EQ(arr.size(), 2u);
    EXPECT_EQ(*arr[0], 1);
    EXPECT_EQ(*arr[1], 2);
}

TEST(DynamicArray, ReallocatesAndPreservesValues) {
    DynamicArray<int> arr;
    for (int i = 0; i < 100; ++i) {
        arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(i))));
    }
    ASSERT_EQ(arr.size(), 100u);
    for (int i = 0; i < 100; ++i) {
        EXPECT_EQ(*arr[i], i);
    }
}

TEST(DynamicArray, KeepsSharedOwnershipAlive) {
    ShrdPtr<int> outer(UnqPtr<int>(new int(42)));
    {
        DynamicArray<int> arr;
        arr.push_back(outer);
        EXPECT_EQ(outer.use_count(), 2u);
    }
    EXPECT_EQ(outer.use_count(), 1u);
}