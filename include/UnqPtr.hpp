#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>

namespace smart_ptr {

template <typename T>
class UnqPtr {
    T* ptr_ = nullptr;

public:
    UnqPtr() noexcept = default;
    explicit UnqPtr(T* p) noexcept : ptr_(p) {}
    ~UnqPtr() { delete ptr_; }

    UnqPtr(const UnqPtr&) = delete;
    UnqPtr& operator=(const UnqPtr&) = delete;

    UnqPtr(UnqPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    UnqPtr& operator=(UnqPtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    UnqPtr(UnqPtr<U>&& other) noexcept : ptr_(other.release()) {}

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    UnqPtr& operator=(UnqPtr<U>&& other) noexcept {
        reset(other.release());
        return *this;
    }

    T* release() noexcept {
        T* tmp = ptr_;
        ptr_ = nullptr;
        return tmp;
    }

    void reset(T* p = nullptr) noexcept {
        if (ptr_ != p) {
            delete ptr_;
            ptr_ = p;
        }
    }

    T* get() const noexcept { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* operator->() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }
};

template <typename T>
class UnqPtr<T[]> {
    T* ptr_ = nullptr;

public:
    UnqPtr() noexcept = default;
    explicit UnqPtr(T* p) noexcept : ptr_(p) {}
    ~UnqPtr() { delete[] ptr_; }

    UnqPtr(const UnqPtr&) = delete;
    UnqPtr& operator=(const UnqPtr&) = delete;

    UnqPtr(UnqPtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }
    UnqPtr& operator=(UnqPtr&& other) noexcept {
        if (this != &other) {
            delete[] ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    T* release() noexcept {
        T* tmp = ptr_;
        ptr_ = nullptr;
        return tmp;
    }

    void reset(T* p = nullptr) noexcept {
        if (ptr_ != p) {
            delete[] ptr_;
            ptr_ = p;
        }
    }

    T& operator[](std::size_t i) const { return ptr_[i]; }
    T* get() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }
};

} 