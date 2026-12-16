#include <gtest/gtest.h>
#include <future>
#include <thread>
#include <utility>
#include "DynamicArray.hpp"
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
    EXPECT_FALSE(static_cast<bool>(u));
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

    b = std::move(c);
    EXPECT_EQ(a.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);
    EXPECT_EQ(c.get(), nullptr);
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

TEST(ShrdPtr, ConcurrentCopiesAndResets) {
    ShrdPtr<int> value(UnqPtr<int>(new int(5)));
    ShrdPtr<int[]> array(UnqPtr<int[]>(new int[1]{7}));
    std::promise<void> start;
    const auto ready = start.get_future().share();

    DynamicArray<std::thread> workers;
    workers.reserve(4);
    for (int i = 0; i < 4; ++i) {
        workers.push_back(std::thread([ready, value, array] {
            ready.wait();
            for (int n = 0; n < 10000; ++n) {
                auto value_copy = value;
                ShrdPtr<int[]> array_copy;
                array_copy = array;
                array_copy.reset();
            }
        }));
    }

    start.set_value();
    for (auto& worker : workers) {
        worker.join();
    }
    EXPECT_EQ(value.use_count(), 1u);
    EXPECT_EQ(array.use_count(), 1u);
    EXPECT_EQ(*value, 5);
    EXPECT_EQ(array[0], 7);
}

TEST(ShrdPtr, WithLockProtectsSharedObject) {
    ShrdPtr<int> counter(UnqPtr<int>(new int(0)));
    auto increment = [counter] {
        for (int i = 0; i < 10000; ++i) {
            counter.with_lock([](int& value) {
                ++value;
            });
        }
    };

    std::thread first(increment);
    std::thread second(increment);
    first.join();
    second.join();

    EXPECT_EQ(*counter, 20000);
}
