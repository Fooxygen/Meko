
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "kernel/thread/thread.hpp"

namespace kernel {

    namespace {
        thread_scheduler thread_scheduler_instance;
    }

    void thread_exit() {
        kernel::thread_scheduler::get().kill();     // kill current thread
        for (;;) {}
    }

    // thread_scheduler

    thread_scheduler&  thread_scheduler::get() { return thread_scheduler_instance; }

    thread*            thread_scheduler::create(void (*entry)()) {
        if (threads_cnt >= thread::kCntMax) return nullptr;
        auto* new_thread = &threads[threads_cnt];
        
        // Trap
        auto* trap_frame = reinterpret_cast<arch::trap_frame*>(
            threads_stack[threads_cnt] + thread::kStackSize - sizeof(arch::trap_frame)
        );
        *trap_frame  = {};
        {
            // Start Entry
            trap_frame->mepc_ = reinterpret_cast<uint64_t>(entry);

            // Stay in M-mode after mret
            trap_frame->mstatus_ = 0b1'1000'0000'0000;

            // Return Entry
            trap_frame->ra_ = reinterpret_cast<uint64_t>(thread_exit);
        }
        new_thread->trap_frame_ = trap_frame;
        
        // Status
        new_thread->status_     = thread::status::ready;

        threads_cnt++;
        return new_thread;
    }

    arch::trap_frame*  thread_scheduler::schedule(arch::trap_frame* frame) {
        if (threads_cur) {
            // Recording for current thread
            threads_cur->trap_frame_ = frame;

            if (threads_cur->status_ == thread::status::running) {
                threads_cur->status_ = thread::status::ready;
            }
        }

        // Find
        for (uint32_t i = 0; i < threads_cnt; i++) {
            uint32_t next_idx = threads_cur
                ? ((uint32_t)(threads_cur - threads) + 1 + i) % threads_cnt
                : i;
            auto* next_thread = &threads[next_idx];
            if (next_thread == threads_cur) continue;

            if (next_thread->status_ == thread::status::ready) {
                next_thread->status_ = thread::status::running;
                threads_cur = next_thread;
                return next_thread->trap_frame_;
            }
        }

        // Failed to find
        if (threads_cur) {
            if (threads_cur->status_ != thread::status::dead) {
                threads_cur->status_ = thread::status::running;
            }
        }
        return frame;
    }

    void               thread_scheduler::kill() {
        if (threads_cur) {
            threads_cur->status_ = thread::status::dead;
        }
        yield();
    }
}
