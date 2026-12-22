
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

namespace {
    constexpr uintptr_t Meko_Exit_Device = 0x100000;
    constexpr uint32_t  Meko_Exit_Pass   = 0x5555;
    constexpr uintptr_t Meko_UART_Base   = 0x10000000;

    [[noreturn]]
    void exit(uint32_t code) {
        *reinterpret_cast<volatile uint32_t*>(Meko_Exit_Device) = code;
        for(;;) {}
    }

    void putchar(char c) {
        auto uart = reinterpret_cast<volatile uint8_t*>(Meko_UART_Base);
        while((uart[5] & 0b00100000) == 0) {}   // busy
        uart[0] = (uint8_t)c;
    }
}

extern "C"
uintptr_t trap_handler(uintptr_t cause, uintptr_t epc) {
    putchar('E');
    putchar((char)('0' + (cause & 0b1111)));
    putchar('\n');
    
    // Handle 16-bit compression instructions
    auto      epc_half = *reinterpret_cast<const volatile uint16_t*>(epc);
    uintptr_t epc_len  = ((epc_half & 0b11) == 0b11) ? 4 : 2;
    return epc + epc_len;
}

extern "C"
void trigger_break();

extern "C" [[noreturn]]
void main() {
    putchar('M');
    putchar('e');
    putchar('k');
    putchar('o');
    putchar('\n');

    trigger_break();

    putchar('D');
    putchar('o');
    putchar('n');
    putchar('e');
    putchar('\n');

    exit(Meko_Exit_Pass);
}
