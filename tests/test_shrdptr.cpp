#include <gtest/gtest.h>
#include "ShrdPtr.hpp"
using namespace smart_ptr;

TEST(ShrdPtr, CreatedFromUnqPtr) {
    UnqPtr<int> u(new int(11));
    ShrdPtr<int> s(std::move(u));
    EXPECT_EQ(u.get(), nullptr);
    ASSERT_NE(s.get(), nullptr);
    EXPECT_EQ(*s, 11);
    EXPECT_EQ(s.use_count(), 1u);
}

TEST(ShrdPtr, CopyIncrementsCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    ShrdPtr<int> b = a;
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(a.get(), b.get());
}

TEST(ShrdPtr, CopyScopeDecrementsCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(5)));
    {
        ShrdPtr<int> b = a;
        EXPECT_EQ(a.use_count(), 2u);
    }
    EXPECT_EQ(a.use_count(), 1u);
}

TEST(ShrdPtr, MoveDoesNotChangeCounter) {
    ShrdPtr<int> a(UnqPtr<int>(new int(3)));
    ShrdPtr<int> b = std::move(a);
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(a.use_count(), 0u);
    EXPECT_EQ(b.use_count(), 1u);
}

TEST(ShrdPtr, SelfAssignmentKeepsAlive) {
    ShrdPtr<int> a(UnqPtr<int>(new int(1)));
    auto& ref = a;
    a = ref;
    EXPECT_EQ(a.use_count(), 1u);
    EXPECT_EQ(*a, 1);
}

TEST(ShrdPtr, AssignmentReleasesOldObject) {
    static int deleted = 0;
    struct Tracked {
        int* c;
        explicit Tracked(int* c) : c(c) {}
        ~Tracked() { ++(*c); }
    };

    ShrdPtr<Tracked> a(UnqPtr<Tracked>(new Tracked(&deleted)));
    ShrdPtr<Tracked> b(UnqPtr<Tracked>(new Tracked(&deleted)));
    a = b;
    EXPECT_EQ(deleted, 1);
    EXPECT_EQ(a.use_count(), 2u);
}

TEST(ShrdPtr, ResetReleasesOwnership) {
    static int deleted = 0;
    struct Tracked {
        int* c;
        explicit Tracked(int* c) : c(c) {}
        ~Tracked() { ++(*c); }
    };

    ShrdPtr<Tracked> a(UnqPtr<Tracked>(new Tracked(&deleted)));
    a.reset();
    EXPECT_EQ(deleted, 1);
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(a.use_count(), 0u);
}

TEST(ShrdPtrArray, UsesDeleteBracket) {
    static int counter = 0;
    struct Tracked {
        int* c;
        explicit Tracked(int* c) : c(c) {}
        ~Tracked() { ++(*c); }
    };

    {
        ShrdPtr<Tracked[]> arr(UnqPtr<Tracked[]>(
            new Tracked[4]{Tracked(&counter), Tracked(&counter),
                           Tracked(&counter), Tracked(&counter)}));
        EXPECT_EQ(counter, 0);
    }
    EXPECT_EQ(counter, 4);
}

TEST(ShrdPtrArray, IndexAccess) {
    ShrdPtr<int[]> arr(UnqPtr<int[]>(new int[3]{7, 8, 9}));
    EXPECT_EQ(arr[0], 7);
    EXPECT_EQ(arr[2], 9);
}