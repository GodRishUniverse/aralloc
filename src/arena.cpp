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
    if (this->offset+real_bytes>=this->size) throw bad_alloc(); // bad allocation
    size_t local_offset = this->offset;
    this->offset+= real_bytes;
    // I need to return pointer
    return this->arr.get()+local_offset;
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
    this->offset = 0;
}
