#include <gtest/gtest.h>
#include <utility>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"
#include "DynamicArray.hpp"

using namespace smart_ptr;

TEST(DynamicArray, StartsEmpty) {
    DynamicArray<ShrdPtr<int>> arr;
    EXPECT_TRUE(arr.empty());
    EXPECT_EQ(arr.size(), 0u);
    EXPECT_EQ(arr.begin(), arr.end());
}

TEST(DynamicArray, ReservePreservesValuesAndSkipsUnusedSlots) {
    DynamicArray<UnqPtr<int>> arr;
    arr.push_back(UnqPtr<int>(new int(7)));
    arr.reserve(5);
    arr.reserve(2);
    EXPECT_EQ(arr.capacity(), 5u);
    EXPECT_EQ(arr.size(), 1u);

    arr.push_back(UnqPtr<int>(new int(8)));
    int sum = 0;
    for (const auto& value : arr) {
        ASSERT_TRUE(value);
        sum += *value;
    }
    EXPECT_EQ(sum, 15);
}

TEST(DynamicArray, CanAppendOwnElementDuringGrowth) {
    DynamicArray<int> arr;
    arr.push_back(42);
    arr.push_back(arr[0]);
    EXPECT_EQ(arr.size(), 2u);
    EXPECT_EQ(arr[1], 42);
}

TEST(DynamicArray, PushBackIncreasesSize) {
    DynamicArray<ShrdPtr<int>> arr;
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(1))));
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(2))));
    EXPECT_EQ(arr.size(), 2u);
    EXPECT_EQ(*arr[0], 1);
    EXPECT_EQ(*arr[1], 2);
}

TEST(DynamicArray, GrowthPreservesValues) {
    DynamicArray<ShrdPtr<int>> arr;
    const std::size_t N = 1000;
    for (std::size_t i = 0; i < N; ++i) {
        arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(static_cast<int>(i)))));
    }
    ASSERT_EQ(arr.size(), N);
    for (std::size_t i = 0; i < N; ++i) {
        EXPECT_EQ(*arr[i], static_cast<int>(i));
    }
}

TEST(DynamicArray, KeepsSharedOwnershipAlive) {
    ShrdPtr<int> outer(UnqPtr<int>(new int(42)));
    {
        DynamicArray<ShrdPtr<int>> arr;
        arr.push_back(outer);
        EXPECT_EQ(outer.use_count(), 2u);
    }
    EXPECT_EQ(outer.use_count(), 1u);
}

TEST(DynamicArray, CopiesElements) {
    DynamicArray<ShrdPtr<int>> a;
    a.push_back(ShrdPtr<int>(UnqPtr<int>(new int(7))));
    a.push_back(ShrdPtr<int>(UnqPtr<int>(new int(8))));

    DynamicArray<ShrdPtr<int>> b;
    b.push_back(a[0]);
    b.push_back(a[1]);

    EXPECT_EQ(*b[0], 7);
    EXPECT_EQ(*b[1], 8);
    EXPECT_EQ(a[0].use_count(), 2u);
    EXPECT_EQ(a[1].use_count(), 2u);
}
