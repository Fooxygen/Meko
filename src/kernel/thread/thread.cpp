
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>
#include <optional>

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

    thread_scheduler& 
            thread_scheduler::get()
    {
        return thread_scheduler_instance;
    }

    std::optional<thread*>
            thread_scheduler::create(void (*entry)())
    {
        if (threads_cnt_ >= thread::kCntMax) return std::nullopt;
        auto* new_thread = &threads_[threads_cnt_];

        // Trap
        auto* trap_frame = reinterpret_cast<arch::trap_frame*>(
            threads_stack_[threads_cnt_] + thread::kStackSize - sizeof(arch::trap_frame)
        );
        *trap_frame  = {};
        {
            // Entry
            trap_frame->sepc_ = reinterpret_cast<uint64_t>(entry);

            // Stay in S-mode after sret
            trap_frame->sstatus_ = 0b1'0010'0000;

            // Return Entry
            trap_frame->ra_ = reinterpret_cast<uint64_t>(thread_exit);
        }
        new_thread->trap_frame_ = trap_frame;

        // Status
        new_thread->status_     = thread::status::ready;

        threads_cnt_++;
        return new_thread;
    }

    arch::trap_frame*
            thread_scheduler::schedule(arch::trap_frame* frame)
    {
        if (threads_cur_) {
            // Recording for current thread
            threads_cur_->trap_frame_ = frame;

            if (threads_cur_->status_ == thread::status::running) {
                threads_cur_->status_ = thread::status::ready;
            }
        }

        // Find
        for (uint32_t i = 0; i < threads_cnt_; i++) {
            uint32_t next_idx = threads_cur_
                ? ((uint32_t)(threads_cur_ - threads_) + 1 + i) % threads_cnt_
                : i;
            auto* next_thread = &threads_[next_idx];
            if (next_thread == threads_cur_) continue;

            if (next_thread->status_ == thread::status::ready) {
                next_thread->status_ = thread::status::running;
                threads_cur_ = next_thread;
                return next_thread->trap_frame_;
            }
        }

        // Failed to find
        if (threads_cur_) {
            if (threads_cur_->status_ != thread::status::dead) {
                threads_cur_->status_ = thread::status::running;
            }
        }
        return frame;
    }

    void    thread_scheduler::kill() {
        if (threads_cur_) {
            threads_cur_->status_ = thread::status::dead;
        }
        yield();
    }
}
