
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

namespace {
    constexpr uintptr_t Meko_Exit_Device = 0x100000;
    constexpr uint32_t  Meko_Exit_Pass   = 0x5555;
    constexpr uintptr_t Meko_UART_Base   = 0x10000000;

    [[noreturn]] void exit(uint32_t code) {
        *reinterpret_cast<volatile uint32_t*>(Meko_Exit_Device) = code;
        for(;;) {}
    }

    void putchar(char c) {
        auto uart = reinterpret_cast<volatile uint8_t*>(Meko_UART_Base);
        while((uart[5] & 0b00100000) == 0) {}   // busy
        uart[0] = (uint8_t)c;
    }
}

extern "C" [[noreturn]] void main() {
    putchar('M');
    putchar('e');
    putchar('k');
    putchar('o');
    exit(Meko_Exit_Pass);
}
