#include "src/arena.h"
#include <iostream>
#include <memory>
// We have usage for arena allocator here
using namespace std;
int main(){
    // cout << "hello world!" << endl;
    Arena arena(1024*1024); // 1 MB
    span<int> arr = arena.alloc<int>(101); // will use 16 bytes of padding usually cause of std::align

    cout << arena.remaining() << endl;
    cout << arena.used() << endl;

    arena.reset();

    arena.alloc<int>(201);


    cout << arena.remaining() << endl;
    cout << arena.used() << endl;
}
