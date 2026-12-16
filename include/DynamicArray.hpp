#pragma once

#include <cstddef>
#include <memory>
#include <utility>
#include "UnqPtr.hpp"

namespace smart_ptr {

template <typename T>
class DynamicArray {
    UnqPtr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

public:
    DynamicArray() = default;

    void reserve(std::size_t new_capacity) {
        if (new_capacity <= capacity_) return;

        UnqPtr<T[]> new_data(new T[new_capacity]);
        for (std::size_t i = 0; i < size_; ++i) {
            new_data[i] = std::move(data_[i]);
        }
        data_ = std::move(new_data);
        capacity_ = new_capacity;
    }

    void push_back(T value) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data_[size_] = std::move(value);
        ++size_;
    }

    T* begin() noexcept { return data_ ? std::addressof(data_[0]) : nullptr; }
    const T* begin() const noexcept { return data_ ? std::addressof(data_[0]) : nullptr; }
    T* end() noexcept { return empty() ? begin() : begin() + size_; }
    const T* end() const noexcept { return empty() ? begin() : begin() + size_; }

    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }
    std::size_t size() const noexcept { return size_; }
    std::size_t capacity() const noexcept { return capacity_; }
    bool empty() const noexcept { return size_ == 0; }
};

}
