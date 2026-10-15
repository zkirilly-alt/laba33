#include <gtest/gtest.h>
#include <utility>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"

using namespace smart_ptr;

TEST(ShrdPtr, DefaultIsNull) {
    ShrdPtr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_EQ(p.use_count(), 0u);
}

TEST(ShrdPtr, CreatedFromUnqPtr) {
    ShrdPtr<int> s(UnqPtr<int>(new int(11)));
    EXPECT_EQ(*s, 11);
    EXPECT_EQ(s.use_count(), 1u);
}

TEST(ShrdPtr, CreatedFromLvalueUnqPtrWithMove) {
    UnqPtr<int> u(new int(11));
    ShrdPtr<int> s(std::move(u));
    EXPECT_EQ(u.get(), nullptr);
    EXPECT_EQ(*s, 11);
    EXPECT_EQ(s.use_count(), 1u);
}

TEST(ShrdPtr, CopyIncrementsCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    ShrdPtr<int> b = a;
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(*a, *b);
}

TEST(ShrdPtr, DestructionDecrementsCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    {
        ShrdPtr<int> b = a;
        EXPECT_EQ(a.use_count(), 2u);
    }
    EXPECT_EQ(a.use_count(), 1u);
}

TEST(ShrdPtr, MoveDoesNotChangeCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    ShrdPtr<int> b = a;
    ShrdPtr<int> c = std::move(b);
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(c.use_count(), 2u);
    EXPECT_EQ(b.get(), nullptr);
}

TEST(ShrdPtr, ResetReleasesOwnership) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    ShrdPtr<int> b = a;
    b.reset();
    EXPECT_EQ(b.get(), nullptr);
    EXPECT_EQ(a.use_count(), 1u);
}

TEST(ShrdPtr, ArraySpecialization) {
    ShrdPtr<int[]> arr(UnqPtr<int[]>(new int[3]));
    arr[0] = 1;
    arr[1] = 2;
    arr[2] = 3;
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[2], 3);
    EXPECT_EQ(arr.use_count(), 1u);
}