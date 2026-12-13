#include "arena.h"
#include <iostream>

using namespace std;

void Arena::allocate(size_t size, size_t alignment) {
    this->arr= make_unique<byte[]>((size+alignment-1)/alignment*alignment); // padding to the closest multiple of alignment
}

Arena::Arena(size_t size, size_t alignment): size(size), alignment(alignment){
    this->allocate(this->size, this->alignment);
    this->offset = 0;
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
