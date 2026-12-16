#include <cstdio>
#include <chrono>
#include <memory>

#include "DynamicArray.hpp"
#include "UnqPtr.hpp"
#include "ShrdPtr.hpp"

using namespace smart_ptr;

template <typename F>
double measure_seconds(F&& f) {
    auto t0 = std::chrono::high_resolution_clock::now();
    f();
    auto t1 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double>(t1 - t0).count();
}

int main() {
    constexpr std::size_t sizes[] = {
        1'000, 5'000, 10'000, 50'000, 100'000, 500'000,
        1'000'000, 5'000'000, 10'000'000, 50'000'000};

    std::printf("%10s | %14s | %14s | %14s | %14s\n",
                "N", "Raw (s)", "UnqPtr (s)", "ShrdPtr (s)", "std::shared(s)");

    for (auto N : sizes) {
        double t_raw = measure_seconds([&] {
            DynamicArray<int*> v;
            v.reserve(N);
            for (std::size_t i = 0; i < N; ++i) v.push_back(new int((int)i));
            for (auto* p : v) delete p;
        });

        double t_unq = measure_seconds([&] {
            DynamicArray<UnqPtr<int>> v;
            v.reserve(N);
            for (std::size_t i = 0; i < N; ++i)
                v.push_back(UnqPtr<int>(new int((int)i)));
        });

        double t_shr = measure_seconds([&] {
            DynamicArray<ShrdPtr<int>> v;
            v.reserve(N);
            for (std::size_t i = 0; i < N; ++i)
                v.push_back(UnqPtr<int>(new int((int)i)));
        });

        double t_std = measure_seconds([&] {
            DynamicArray<std::shared_ptr<int>> v;
            v.reserve(N);
            for (std::size_t i = 0; i < N; ++i)
                v.push_back(std::make_shared<int>((int)i));
        });

        std::printf("%10zu | %14.6f | %14.6f | %14.6f | %14.6f\n",
                    N, t_raw, t_unq, t_shr, t_std);
    }
}
