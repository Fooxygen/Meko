
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "arch/timer/timer.hpp"
#include "arch/trap/trap.hpp"
#include "kernel/thread/thread.hpp"
#include "driver/uart/uart.hpp"

extern "C"
void thread_A() {
    for (;;) {
        driver::uart_putchar('A');
    }
}

extern "C"
void thread_B() {
    for (;;) {
        driver::uart_putchar('B');
    }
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

    arch::timer_arm(kernel::thread_scheduler::kTimeSlice);
    arch::timer_interrupt_enable();

    kernel::thread_scheduler::get().yield();

    for (;;) {}
}
