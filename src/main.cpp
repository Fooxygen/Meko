
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "arch/trap/trap.hpp"
#include "kernel/thread/thread.hpp"
#include "driver/uart/uart.hpp"

extern "C" [[noreturn]]
void thread_A() {
    for (uint32_t i = 0; i < 5; ++i) {
        driver::uart_putchar('A');
        kernel::thread_scheduler::get().yield();
    }
    for (;;) {}
}

extern "C" [[noreturn]]
void thread_B() {
    for (uint32_t i = 0; i < 5; ++i) {
        driver::uart_putchar('B');
        kernel::thread_scheduler::get().yield();
    }
    for (;;) {}
}

extern "C" [[noreturn]]
void main() {
    driver::uart_putchar('M');
    driver::uart_putchar('e');
    driver::uart_putchar('k');
    driver::uart_putchar('o');
    driver::uart_putchar('\n');

    kernel::thread_scheduler::get().create(thread_A);
    kernel::thread_scheduler::get().create(thread_B);
    kernel::thread_scheduler::get().yield();

    for (;;) {}
}
