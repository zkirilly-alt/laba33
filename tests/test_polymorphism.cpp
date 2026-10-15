#include <gtest/gtest.h>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"
using namespace smart_ptr;

struct Base {
    virtual ~Base() = default;
    virtual int id() const { return 1; }
};

struct Derived : Base {
    int id() const override { return 2; }
};

struct Unrelated {};

TEST(Polymorphism, UnqPtrDerivedToBase) {
    UnqPtr<Derived> d(new Derived);
    UnqPtr<Base> b = std::move(d);
    EXPECT_EQ(b->id(), 2);
    EXPECT_EQ(d.get(), nullptr);
}

TEST(Polymorphism, ShrdPtrDerivedToBase) {
    ShrdPtr<Derived> d(UnqPtr<Derived>(new Derived));
    ShrdPtr<Base> b = d;
    EXPECT_EQ(b->id(), 2);
    EXPECT_EQ(d.use_count(), 2u);
}

TEST(Polymorphism, VirtualDestructorIsCalled) {
    static int destroyed = 0;
    struct VBase {
        virtual ~VBase() { ++destroyed; }
    };
    struct VDerived : VBase {
        ~VDerived() override { destroyed += 100; }
    };
    {
        UnqPtr<VBase> p(new VDerived);
    }
    EXPECT_GE(destroyed, 100);
}

TEST(Polymorphism, UnrelatedTypesAreNotConvertible) {
    EXPECT_FALSE((std::is_constructible_v<UnqPtr<Base>, UnqPtr<Unrelated>&&>));
    EXPECT_FALSE((std::is_constructible_v<ShrdPtr<Base>, ShrdPtr<Unrelated>>));
}