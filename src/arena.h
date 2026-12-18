#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <memory>
#include <new>
#include <utility>
#include <span>
#include <sanitizer/asan_interface.h>   // provides ASAN_POISON_MEMORY_REGION etc.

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
        std::span<T> alloc(size_t count =1); // allocate count objects (uninitialized) -> returns a non-owning view of them

        template<typename T, typename... Args>
        T& create(Args&&... args); // n different arguments can be passed down here -> constructs one T in place

        size_t used();
        size_t remaining();
        size_t capacity();

        void reset();
};

// Template definitions must live in the header so they are visible wherever they get instantiated
// https://en.cppreference.com/cpp/container/span
// alloc returns a span -> its just a view (pointer + count) into the arena's buffer, it does NOT own the memory
// the arena owns everything, so no one outside should free it -> you cant call delete on a span (compile error) so no double delete
// span also carries the size, so the caller doesnt need to track count separately -> arr.size(), arr[i], range-for, arr.subspan(...)
// PROBLEM: span is invalid after reset() or once the arena dies (dangling, same as a raw pointer would be)
template<typename T>
std::span<T> Arena::alloc(size_t count){
    T* p =  static_cast<T*>(alloc_raw(sizeof(T) * count)); // raw bytes from the buffer -> treat them as T*
    return {p, count}; // span can't be made from a void* directly, it needs a typed pointer + number of elements
}

// create builds ONE object of type T inside the arena and calls its constructor with args
// returns T& (not span) -> its always exactly one object, so a size of 1 adds nothing, and a reference can't be null
// a reference also can't be deleted directly, so same protection as span
template<typename T, typename... Args>
T& Arena::create(Args&&... args){
    T* p = alloc<T>(1).data(); // grab space for one T, .data() gives the raw T* out of the span
    return *new (p) T(std::forward<Args>(args)...);  // std::forward keeps lvalues as lvalues and rvalues as rvalues (so moves still happen)
}
