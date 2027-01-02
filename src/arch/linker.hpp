
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace arch {
    
    extern "C" {
        extern uint8_t __bss_begin;
        extern uint8_t __bss_end;
        extern uint8_t __ram_begin;
        extern uint8_t __ram_end;
        extern uint8_t __stack_bottom;
    }
    
    inline uintptr_t bss_begin()    { return reinterpret_cast<uintptr_t>(&__bss_begin); }
    inline uintptr_t bss_end()      { return reinterpret_cast<uintptr_t>(&__bss_end); }
    inline uintptr_t ram_begin()    { return reinterpret_cast<uintptr_t>(&__ram_begin); }
    inline uintptr_t ram_end()      { return reinterpret_cast<uintptr_t>(&__ram_end); }
    inline uintptr_t stack_bottom() { return reinterpret_cast<uintptr_t>(&__stack_bottom); }
}
