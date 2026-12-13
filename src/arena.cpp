#include "arena.h"
#include <iostream>
#include <cmath>


using namespace std;

template<typename T>
void Arena<T>::allocate(size_t size, size_t alignment) {
    this->arr= make_unique<byte[]>(ceil(size/alignment)*alignment); // padding to the closest multiple of alignment
}

template<typename T>
Arena<T>::Arena(size_t size, size_t alignment): size(size), alignment(alignment){
    this->allocate(this->size, this->alignment);
}

template<typename T>
size_t Arena<T>::used(){
    cout << "" << endl;
    return this->offset;
}

template<typename T>
size_t Arena<T>::remaining(){
    cout << "" << endl;
    return this->size- this->offset;
}

template<typename T>
size_t Arena<T>::capacity(){
    cout << "" << endl;
    return this->size;
}
