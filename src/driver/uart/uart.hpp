
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace driver {
    constexpr uintptr_t kUartBase = 0x10000000;
    
    void uart_putchar(char c);
}
