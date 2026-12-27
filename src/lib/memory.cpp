
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstddef>
#include <cstdint>

extern "C" void* memset(void* dst, int c, size_t n) {
    auto* p = static_cast<volatile uint8_t*>(dst);
    while (n--) {
        *p++ = static_cast<uint8_t>(c);
    }
    return dst;
}
