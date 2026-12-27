
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <cstdint>

#include "kernel/thread.hpp"

namespace kernel {

    namespace {
        ThreadScheduler thread_scheduler;
    }

    // ThreadScheduler

    ThreadScheduler& ThreadScheduler::Get() { return thread_scheduler; }

    Thread*          ThreadScheduler::Create(void (*entry)()) {
        if (threads_cnt >= Thread::Cnt_Max) return nullptr;
        auto* thread = &threads[threads_cnt];
        
        // Trap
        auto* trap_frame = reinterpret_cast<arch::TrapFrame*>(
            threads_stack[threads_cnt] + Thread::Stack_Size - sizeof(arch::TrapFrame)
        );
        *trap_frame          = {};
        trap_frame->mepc_    = reinterpret_cast<uint64_t>(entry);
        trap_frame->mstatus_ = 0b1'1000'0000'0000;      // set MPP to M-mode so that it can return to this mode after trap returns
        thread->trap_frame_  = trap_frame;
        
        // State
        thread->state_      = Thread::State::Ready;

        threads_cnt++;
        return thread;
    }

    arch::TrapFrame* ThreadScheduler::Schedule(arch::TrapFrame* frame) {
        if (threads_cur) {
            threads_cur->trap_frame_ = frame;
            threads_cur->state_ = Thread::State::Ready;
        }

        for (uint32_t i = 0; i < threads_cnt; i++) {
            uint32_t next_idx = threads_cur
                ? ((uint32_t)(threads_cur - threads) + 1 + i) % threads_cnt
                : i;
            auto* next = &threads[next_idx];
            if (next == threads_cur) continue;

            // Update
            if (next->state_ == Thread::State::Ready) {
                next->state_ = Thread::State::Running;
                threads_cur = next;
                return next->trap_frame_;
            }
        }

        // Failed to find any schedulable thread
        if (threads_cur) {
            threads_cur->state_ = Thread::State::Running;
        }
        return frame;
    }
}
