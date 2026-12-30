
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include "arch/timer/timer.hpp"
#include "arch/trap/trap.hpp"
#include "kernel/thread/thread.hpp"
#include "kernel/trap/trap.hpp"
#include "driver/uart/uart.hpp"

namespace kernel {
 
    arch::trap_frame* trap_handler(uintptr_t cause, arch::trap_frame* frame) {
        switch (cause) {
            // Timer Interrupt
            case arch::kTrapCauseInterruptTimer: {
                arch::timer_arm(kernel::thread_scheduler::kTimeSlice);
                return kernel::thread_scheduler::get().schedule(frame);
            }

            // Software Interrupt
            case arch::kTrapCauseInterruptSoft: {
                arch::trap_interrupt_soft_clear();
                return kernel::thread_scheduler::get().schedule(frame);
            }

            default: {
                driver::uart_putchar('E');
                driver::uart_putchar((char)('0' + (cause & 0b1111)));
                driver::uart_putchar('\n');
                
                // Handle 16-bit compression instructions
                auto      epc_half = *reinterpret_cast<const volatile uint16_t*>(frame->sepc_);
                uintptr_t epc_len  = ((epc_half & 0b11) == 0b11) ? 4 : 2;
                frame->sepc_ += epc_len;
                return frame;
            }
        }
    }
}
