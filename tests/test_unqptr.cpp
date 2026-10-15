#include <gtest/gtest.h>
#include "UnqPtr.hpp"
using namespace smart_ptr;

TEST(UnqPtr, DefaultIsNull) {
    UnqPtr<int> p;
    EXPECT_EQ(p.get(), nullptr);
    EXPECT_FALSE(static_cast<bool>(p));
}

TEST(UnqPtr, StoresAndDereferences) {
    UnqPtr<int> p(new int(7));
    EXPECT_EQ(*p, 7);
}

TEST(UnqPtr, MoveTransfersOwnership) {
    UnqPtr<int> a(new int(10));
    UnqPtr<int> b = std::move(a);
    EXPECT_EQ(a.get(), nullptr);
    EXPECT_EQ(*b, 10);
}

TEST(UnqPtr, MoveAssignmentReleasesOld) {
    UnqPtr<int> a(new int(1));
    UnqPtr<int> b(new int(2));
    b = std::move(a);
    EXPECT_EQ(*b, 1);
    EXPECT_EQ(a.get(), nullptr);
}

TEST(UnqPtr, ReleaseDoesNotDelete) {
    int* raw = new int(5);
    UnqPtr<int> p(raw);
    int* got = p.release();
    EXPECT_EQ(got, raw);
    EXPECT_EQ(p.get(), nullptr);
    delete got;
}

TEST(UnqPtr, ResetDeletesOldAndTakesNew) {
    UnqPtr<int> p(new int(1));
    p.reset(new int(2));
    EXPECT_EQ(*p, 2);
    p.reset();
    EXPECT_EQ(p.get(), nullptr);
}

TEST(UnqPtr, DestructorDeletesObject) {
    static int counter = 0;
    struct Tracked {
        int* c;
        explicit Tracked(int* c) : c(c) {}
        ~Tracked() { ++(*c); }
    };
    {
        UnqPtr<Tracked> p(new Tracked(&counter));
    }
    EXPECT_EQ(counter, 1);
}

TEST(UnqPtrArray, UsesDeleteBracket) {
    static int counter = 0;
    struct Tracked {
        int* c;
        explicit Tracked(int* c) : c(c) {}
        ~Tracked() { ++(*c); }
    };
    {
        UnqPtr<Tracked[]> arr(new Tracked[3]{Tracked(&counter),
                                             Tracked(&counter),
                                             Tracked(&counter)});
    }
    EXPECT_EQ(counter, 3);
}

TEST(UnqPtrArray, IndexAccess) {
    UnqPtr<int[]> arr(new int[5]{1, 2, 3, 4, 5});
    EXPECT_EQ(arr[0], 1);
    EXPECT_EQ(arr[4], 5);
}