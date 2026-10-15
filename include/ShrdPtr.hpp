#pragma once

#include <cstddef>
#include <type_traits>
#include <utility>
#include "UnqPtr.hpp"

namespace smart_ptr {

template <typename T>
class ShrdPtr {
    T* ptr_ = nullptr;
    std::size_t* ref_count_ = nullptr;

    template <typename U> friend class ShrdPtr;

    void release() noexcept {
        if (ref_count_ && --(*ref_count_) == 0) {
            delete ptr_;
            delete ref_count_;
        }
    }

public:
    ShrdPtr() noexcept = default;

    explicit ShrdPtr(UnqPtr<T>&& unq)
        : ptr_(unq.release()), ref_count_(new std::size_t(1)) {}

    ShrdPtr(const ShrdPtr& other) noexcept
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        if (ref_count_) ++(*ref_count_);
    }

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr(const ShrdPtr<U>& other) noexcept
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        if (ref_count_) ++(*ref_count_);
    }

    ShrdPtr(ShrdPtr&& other) noexcept
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        other.ptr_ = nullptr;
        other.ref_count_ = nullptr;
    }

    ShrdPtr& operator=(const ShrdPtr& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            ref_count_ = other.ref_count_;
            if (ref_count_) ++(*ref_count_);
        }
        return *this;
    }

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr& operator=(const ShrdPtr<U>& other) noexcept {
        release();
        ptr_ = other.ptr_;
        ref_count_ = other.ref_count_;
        if (ref_count_) ++(*ref_count_);
        return *this;
    }

    ShrdPtr& operator=(ShrdPtr&& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            ref_count_ = other.ref_count_;
            other.ptr_ = nullptr;
            other.ref_count_ = nullptr;
        }
        return *this;
    }

    ~ShrdPtr() { release(); }

    T* get() const noexcept { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* operator->() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    void reset() noexcept {
        release();
        ptr_ = nullptr;
        ref_count_ = nullptr;
    }

    std::size_t use_count() const noexcept {
        return ref_count_ ? *ref_count_ : 0;
    }
};

template <typename T>
class ShrdPtr<T[]> {
    T* ptr_ = nullptr;
    std::size_t* ref_count_ = nullptr;

    template <typename U> friend class ShrdPtr;

    void release() noexcept {
        if (ref_count_ && --(*ref_count_) == 0) {
            delete[] ptr_;
            delete ref_count_;
        }
    }

public:
    ShrdPtr() noexcept = default;

    explicit ShrdPtr(UnqPtr<T[]>&& unq)
        : ptr_(unq.release()), ref_count_(new std::size_t(1)) {}

    ShrdPtr(const ShrdPtr& other) noexcept
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        if (ref_count_) ++(*ref_count_);
    }

    ShrdPtr(ShrdPtr&& other) noexcept
        : ptr_(other.ptr_), ref_count_(other.ref_count_) {
        other.ptr_ = nullptr;
        other.ref_count_ = nullptr;
    }

    ShrdPtr& operator=(const ShrdPtr& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            ref_count_ = other.ref_count_;
            if (ref_count_) ++(*ref_count_);
        }
        return *this;
    }

    ShrdPtr& operator=(ShrdPtr&& other) noexcept {
        if (this != &other) {
            release();
            ptr_ = other.ptr_;
            ref_count_ = other.ref_count_;
            other.ptr_ = nullptr;
            other.ref_count_ = nullptr;
        }
        return *this;
    }

    ~ShrdPtr() { release(); }

    T& operator[](std::size_t i) const { return ptr_[i]; }
    T* get() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    void reset() noexcept {
        release();
        ptr_ = nullptr;
        ref_count_ = nullptr;
    }

    std::size_t use_count() const noexcept {
        return ref_count_ ? *ref_count_ : 0;
    }
};

}