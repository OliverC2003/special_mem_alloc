#pragma once
#include <cstddef>
#include <cstdint>

class Arena {
public:
    explicit Arena(size_t size);
    ~Arena();

    Arena(const Arena&)            = delete;
    Arena& operator=(const Arena&) = delete;

    void* alloc(size_t size);
    void  reset();

private:
    uint8_t* buffer_;
    size_t   offset_;
    size_t   capacity_;
};