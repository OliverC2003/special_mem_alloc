#include "arena.h"
#include <cstdlib>
#include <cassert>

Arena::Arena(size_t size) {
    auto* ptr  = malloc(size);
    assert(ptr != nullptr);
    capacity_ = size;
    offset_ = 0;
    buffer_ = (uint8_t*)ptr;
}

Arena::~Arena() {
    free(buffer_);
}

void* Arena::alloc(size_t size) {
    if (offset_ + size > capacity_) {
        return nullptr;
    }
    size_t tmp = offset_;
    offset_ += size;
    return (void*)(buffer_ + tmp);
}

void Arena::reset() {
    offset_ = 0;
}