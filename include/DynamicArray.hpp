#pragma once

#include <cstddef>
#include <utility>
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"

namespace smart_ptr {

template <typename T>
class DynamicArray {
    UnqPtr<ShrdPtr<T>[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void reallocate(std::size_t new_cap) {
        UnqPtr<ShrdPtr<T>[]> new_data(new ShrdPtr<T>[new_cap]);
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        data_ = std::move(new_data);
        capacity_ = new_cap;
    }

public:
    DynamicArray() = default;

    void push_back(const ShrdPtr<T>& value) {
        if (size_ == capacity_) reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
        data_[size_++] = value;
    }

    void push_back(ShrdPtr<T>&& value) {
        if (size_ == capacity_) reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
        data_[size_++] = std::move(value);
    }

    ShrdPtr<T>& operator[](std::size_t i) { return data_[i]; }
    const ShrdPtr<T>& operator[](std::size_t i) const { return data_[i]; }

    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
};

}