#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <memory>
#include <new>
#include <utility>
#include <span>

// Bump allocator
class Arena {
    private:
        size_t offset;
        size_t size;
        std::unique_ptr<std::byte[]> arr; // we want to use smart pointers so that we dont need to call destructors
        size_t alignment; // we will use alignment for aligning 8 bytes (I think??) -> can change

        void allocate(size_t size, size_t alignment);

        void* alloc_raw(size_t bytes); // https://en.cppreference.com/cpp/types/max_align_t

    public:
        Arena(size_t size, size_t alignment= alignof(std::max_align_t));  // https://en.cppreference.com/cpp/types/max_align_t

        Arena(const Arena&) =delete; // non-movable
        Arena& operator=(const Arena&) = delete;

        Arena(Arena&&) = delete; // non-copyable
        Arena& operator=(Arena&&) = delete;

        template<typename T>
        std::span<T> alloc(size_t count =1); // allocate a object directy

        template<typename T, typename... Args>
        std::span<T> create(Args&&... args); // n different arguments can be passed down here

        size_t used();
        size_t remaining();
        size_t capacity();

        void reset();
};

// Template definitions must live in the header so they are visible wherever they get instantiated
// https://en.cppreference.com/cpp/container/span
template<typename T>
std::span<T> Arena::alloc(size_t count){
    T* p =  static_cast<T*>(alloc_raw(sizeof(T) * count));
    return {p, count};
}

template<typename T, typename... Args>
std::span<T> Arena::create(Args&&... args){
    T* p = alloc<T>(1).data();
    return *new (p) T(std::forward<Args>(args)...);
}
