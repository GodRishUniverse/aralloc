#include "arena.h"
#include <iostream>
#include <new>

using namespace std;

void Arena::allocate(size_t size, size_t alignment) {
    this->arr= make_unique<byte[]>((size+alignment-1)/alignment*alignment); // padding to the closest multiple of alignment
}

Arena::Arena(size_t size, size_t alignment): size(size), alignment(alignment){
    this->allocate(this->size, this->alignment);
    this->offset = 0;
}


void* Arena::alloc_raw(size_t bytes){
    size_t real_bytes = ((bytes+this->alignment-1)/this->alignment)*this->alignment;
    if (this->offset+real_bytes>this->size) throw bad_alloc(); // bad allocation
    void* p = arr.get() + this->offset;
    ASAN_UNPOISON_MEMORY_REGION(p, real_bytes); // unpoison real bytes
    this->offset+= real_bytes;
    // I need to return pointer
    return p;
}

size_t Arena::used(){
    cout << "" << endl;
    return this->offset;
}

size_t Arena::remaining(){
    cout << "" << endl;
    return this->size- this->offset;
}

size_t Arena::capacity(){
    cout << "" << endl;
    return this->size;
}


void Arena::reset(){
    ASAN_POISON_MEMORY_REGION(this->arr.get(), this->size); // to avoid dangling pointers we tell ASAN that we have reset this memory
    this->offset = 0;
}
