#include <iostream>
#include <utility>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"
#include "DynamicArray.hpp"

using namespace smart_ptr;

struct Base {
    virtual ~Base() = default;
    virtual void hello() const { std::cout << "Base\n"; }
};

struct Derived : Base {
    void hello() const override { std::cout << "Derived\n"; }
};

int main() {
    UnqPtr<int> u(new int(42));
    std::cout << "u = " << *u << "\n";

    ShrdPtr<int> s(std::move(u));
    std::cout << "use_count = " << s.use_count() << "\n";

    ShrdPtr<int> s2 = s;
    std::cout << "use_count = " << s.use_count() << "\n";

    UnqPtr<Derived> d(new Derived);
    ShrdPtr<Base> sb(std::move(d));
    sb->hello();

    DynamicArray<ShrdPtr<int>> arr;
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(1))));
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(2))));
    arr.push_back(ShrdPtr<int>(UnqPtr<int>(new int(3))));

    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << "arr[" << i << "] = " << *arr[i] << "\n";
    }

    return 0;
}