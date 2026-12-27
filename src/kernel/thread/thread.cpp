
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "kernel/thread/thread.hpp"

namespace kernel {

    namespace {
        thread_scheduler thread_scheduler_instance;
    }

    // thread_scheduler

    thread_scheduler&  thread_scheduler::get() { return thread_scheduler_instance; }

    thread*            thread_scheduler::create(void (*entry)()) {
        if (threads_cnt >= thread::kCntMax) return nullptr;
        auto* thread = &threads[threads_cnt];
        
        // Trap
        auto* trap_frame = reinterpret_cast<arch::trap_frame*>(
            threads_stack[threads_cnt] + thread::kStackSize - sizeof(arch::trap_frame)
        );
        *trap_frame          = {};
        trap_frame->mepc_    = reinterpret_cast<uint64_t>(entry);
        trap_frame->mstatus_ = 0b1'1000'0000'0000;      // set MPP to M-mode so that it can return to this mode after trap returns
        thread->trap_frame_  = trap_frame;
        
        // Status
        thread->status_      = thread::status::ready;

        threads_cnt++;
        return thread;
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
            auto* next = &threads[next_idx];
            if (next == threads_cur) continue;

            if (next->status_ == thread::status::ready) {
                next->status_ = thread::status::running;
                threads_cur = next;
                return next->trap_frame_;
            }
        }

        // Failed to find
        if (threads_cur) {
            threads_cur->status_ = thread::status::running;
        }
        return frame;
    }
}
