
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstddef>
#include <cstdint>

extern "C" {

    void* memset(void* dst, int c, size_t n) {
        auto* p = (volatile uint8_t*)(dst);
        while (n--) {
            *p++ = (uint8_t)(c);
        }
        return dst;
    }
}
