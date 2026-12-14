#include <gtest/gtest.h>
#include <utility>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"

using namespace smart_ptr;

struct Base {
    virtual ~Base() = default;
    virtual int value() const { return 1; }
};

struct Derived : Base {
    int value() const override { return 2; }
};

TEST(Polymorphism, UnqPtrDerivedToBase) {
    UnqPtr<Derived> d(new Derived);
    UnqPtr<Base> b = std::move(d);
    EXPECT_FALSE(static_cast<bool>(d));
    EXPECT_EQ(b->value(), 2);
}

TEST(Polymorphism, ShrdPtrDerivedToBase) {
    ShrdPtr<Derived> d(UnqPtr<Derived>(new Derived));
    ShrdPtr<Base> b = d;
    EXPECT_EQ(b->value(), 2);
    EXPECT_EQ(d.use_count(), 2u);
    EXPECT_EQ(b.use_count(), 2u);

    ShrdPtr<Base> assigned(UnqPtr<Base>(new Base));
    assigned = d;
    EXPECT_EQ(assigned->value(), 2);
    EXPECT_EQ(d.use_count(), 3u);
}

TEST(Polymorphism, VirtualDestructorCalled) {
    static int destroyed = 0;
    struct B {
        virtual ~B() { destroyed++; }
    };
    struct D : B {
        ~D() override { destroyed++; }
    };

    destroyed = 0;
    {
        ShrdPtr<B> p(UnqPtr<D>(new D));
    }
    EXPECT_EQ(destroyed, 2);
}

TEST(Polymorphism, LastBaseOwnerDestroysDerivedWithoutVirtualDestructor) {
    struct B {};
    struct D : B {
        explicit D(bool& destroyed) : destroyed(destroyed) {}
        ~D() { destroyed = true; }
        bool& destroyed;
    };

    bool destroyed = false;
    ShrdPtr<D> derived(UnqPtr<D>(new D(destroyed)));
    ShrdPtr<B> base = derived;
    derived.reset();
    EXPECT_FALSE(destroyed);
    base.reset();
    EXPECT_TRUE(destroyed);
}
