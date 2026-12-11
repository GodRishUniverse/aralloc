#include <algorithm>
#include <cstddef>
#include <vector>
#include <memory>


template <typename T>
class Arena {
    private:
        size_t offset;
        size_t size;
        std::unique_ptr<std::byte[]> arr; // we want to use smart pointers
        size_t alignment; // we will use alignment for aligning 8 bytes (I think??) -> can change
    public:
        Arena<T>(size_t size);


        void reserve_more();
};
