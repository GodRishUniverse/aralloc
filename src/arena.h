#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>
#include <memory>

// Bump allocator
class Arena {
    private:
        size_t offset;
        size_t size;
        std::unique_ptr<std::byte[]> arr; // we want to use smart pointers so that we dont need to call destructors
        size_t alignment; // we will use alignment for aligning 8 bytes (I think??) -> can change

        void allocate(size_t size, size_t alignment);

    public:
        Arena(size_t size, size_t alignment= 8); // 8 bytes is our default alignment

        Arena(const Arena&) =delete; // non-movable
        Arena& operator=(const Arena&) = delete;

        Arena(Arena&&) = delete; // non-copyable
        Arena& operator=(Arena&&) = delete;

        size_t used();
        size_t remaining();
        size_t capacity();

        void reset();
};
