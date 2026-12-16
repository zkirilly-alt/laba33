#pragma once
#include <atomic>
#include <cstddef>
#include <mutex>
#include <stdexcept>
#include <type_traits>
#include <utility>
#include "UnqPtr.hpp"

namespace smart_ptr {

namespace detail {

struct SharedControlBlock {
    std::atomic<std::size_t> count{1};
    std::mutex object_mutex;
    virtual ~SharedControlBlock() = default;
};

template <typename T>
struct SharedOwner final : SharedControlBlock {
    explicit SharedOwner(UnqPtr<T>&& owner) noexcept
        : owner(std::move(owner)) {}
    UnqPtr<T> owner;
};

}

template <typename T>
class ShrdPtr {
    T* ptr_ = nullptr;
    detail::SharedControlBlock* control_ = nullptr;

    template <typename U> friend class ShrdPtr;

public:
    ShrdPtr() noexcept = default;

    ShrdPtr(UnqPtr<T>&& unq)
        : ptr_(unq.ptr_), control_(new detail::SharedOwner<T>(std::move(unq))) {}

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr(UnqPtr<U>&& unq)
        : ptr_(unq.ptr_), control_(new detail::SharedOwner<U>(std::move(unq))) {}

    ShrdPtr(const ShrdPtr& other) noexcept
        : ptr_(other.ptr_), control_(other.control_) {
        if (control_) control_->count.fetch_add(1);
    }

    template <typename U, typename = std::enable_if_t<std::is_convertible_v<U*, T*>>>
    ShrdPtr(const ShrdPtr<U>& other) noexcept
        : ptr_(other.ptr_), control_(other.control_) {
        if (control_) control_->count.fetch_add(1);
    }

    ShrdPtr(ShrdPtr&& other) noexcept
        : ptr_(std::exchange(other.ptr_, nullptr)),
          control_(std::exchange(other.control_, nullptr)) {}

    ShrdPtr& operator=(ShrdPtr other) noexcept {
        std::swap(ptr_, other.ptr_);
        std::swap(control_, other.control_);
        return *this;
    }

    ~ShrdPtr() { reset(); }

    T* get() const noexcept { return ptr_; }
    T& operator*() const { return *ptr_; }
    T* operator->() const noexcept { return ptr_; }
    operator bool() const noexcept { return ptr_ != nullptr; }

    template <typename Function>
    void with_lock(Function operation) const {
        ShrdPtr owner(*this);
        if (!owner) {
            throw std::logic_error("Cannot lock an empty ShrdPtr");
        }

        std::lock_guard<std::mutex> lock(owner.control_->object_mutex);
        operation(*owner);
    }

    void reset() noexcept {
        auto* control = std::exchange(control_, nullptr);
        ptr_ = nullptr;
        if (control && control->count.fetch_sub(1) == 1) {
            delete control;
        }
    }

    std::size_t use_count() const noexcept {
        return control_ ? control_->count.load() : 0;
    }
};

template <typename T>
class ShrdPtr<T[]> {
    T* ptr_ = nullptr;
    detail::SharedControlBlock* control_ = nullptr;

    template <typename U> friend class ShrdPtr;

public:
    ShrdPtr() noexcept = default;

    ShrdPtr(UnqPtr<T[]>&& unq)
        : ptr_(unq.ptr_), control_(new detail::SharedOwner<T[]>(std::move(unq))) {}

    ShrdPtr(const ShrdPtr& other) noexcept
        : ptr_(other.ptr_), control_(other.control_) {
        if (control_) control_->count.fetch_add(1);
    }

    ShrdPtr(ShrdPtr&& other) noexcept
        : ptr_(std::exchange(other.ptr_, nullptr)),
          control_(std::exchange(other.control_, nullptr)) {}

    ShrdPtr& operator=(ShrdPtr other) noexcept {
        std::swap(ptr_, other.ptr_);
        std::swap(control_, other.control_);
        return *this;
    }

    ~ShrdPtr() { reset(); }

    T& operator[](std::size_t i) const { return ptr_[i]; }
    T* get() const noexcept { return ptr_; }
    operator bool() const noexcept { return ptr_ != nullptr; }

    void reset() noexcept {
        auto* control = std::exchange(control_, nullptr);
        ptr_ = nullptr;
        if (control && control->count.fetch_sub(1) == 1) {
            delete control;
        }
    }

    std::size_t use_count() const noexcept {
        return control_ ? control_->count.load() : 0;
    }
};

}
