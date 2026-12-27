
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "arch/trap/trap.hpp"
#include "kernel/thread.hpp"

namespace {
    constexpr uintptr_t Meko_UART_Base = 0x10000000;

    void putchar(char c) {
        auto uart = reinterpret_cast<volatile uint8_t*>(Meko_UART_Base);
        while((uart[5] & 0b00100000) == 0) {}   // busy
        uart[0] = (uint8_t)c;
    }
}

extern "C"
arch::TrapFrame* trap_handler(uintptr_t cause, arch::TrapFrame* frame) {
    // Ecall in M-mode
    if (cause == 11) {
        frame->mepc_ += 4;
        return kernel::ThreadScheduler::Get().Schedule(frame);
    }

    // Other
    else {
        putchar('E');
        putchar((char)('0' + (cause & 0b1111)));
        putchar('\n');
        
        // Handle 16-bit compression instructions
        auto      epc_half = *reinterpret_cast<const volatile uint16_t*>(frame->mepc_);
        uintptr_t epc_len  = ((epc_half & 0b11) == 0b11) ? 4 : 2;
        frame->mepc_ += epc_len;
        return frame;
    }
}

extern "C" [[noreturn]]
void ThreadA() {
    for (uint32_t i = 0; i < 5; ++i) {
        putchar('A');
        kernel::ThreadScheduler::Get().Yield();
    }
    for (;;) {}
}

extern "C" [[noreturn]]
void ThreadB() {
    for (uint32_t i = 0; i < 5; ++i) {
        putchar('B');
        kernel::ThreadScheduler::Get().Yield();
    }
    for (;;) {}
}

extern "C" [[noreturn]]
void main() {
    putchar('M');
    putchar('e');
    putchar('k');
    putchar('o');
    putchar('\n');

    kernel::ThreadScheduler::Get().Create(ThreadA);
    kernel::ThreadScheduler::Get().Create(ThreadB);
    kernel::ThreadScheduler::Get().Yield();

    for (;;) {}
}
