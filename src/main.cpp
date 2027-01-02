
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "arch/linker.hpp"
#include "arch/memory/page/page.hpp"
#include "arch/timer/timer.hpp"
#include "arch/trap/trap.hpp"
#include "kernel/memory/page/page_allocator.hpp"
#include "kernel/memory/page/page_table.hpp"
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

    // PageAllocator
    kernel::page_allocator::get().init();

    // PageTable
    kernel::page_table page_table;
    if (!page_table.init()) {
        driver::uart_putchar('!');
        for (;;) {};
    }
    else {
        // Mapping
        auto flags =
            arch::kPageTableEntryR | arch::kPageTableEntryW | arch::kPageTableEntryX |
            arch::kPageTableEntryA | arch::kPageTableEntryD;

        // └─ RAM
        {
            for (auto addr = arch::ram_begin();
                addr <  arch::ram_end();
                addr += kernel::page_allocator::kPageSize
            ) {
                page_table.address_map(addr, addr, flags);
            }
        }

        // └─ MMIO
        {
            auto page_timer = arch::kMTimeAddr & ~0xfff;
            page_table.address_map(driver::kUartBase, driver::kUartBase, flags);
            page_table.address_map(page_timer, page_timer, flags);
        }

        // SATP
        uint64_t satp = 
            (uint64_t{8} << 60) | (page_table.root_ptr() >> 12);
        arch::page_table_enable(satp);
    }

    // Threads
    kernel::thread_scheduler::get().create(thread_A);
    kernel::thread_scheduler::get().create(thread_B);

    // Timer
    arch::timer_arm(kernel::thread_scheduler::kTimeSlice);
    arch::timer_interrupt_enable();

    kernel::thread_scheduler::get().yield();

    for (;;) {}
}
