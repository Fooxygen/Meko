
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

#include "arch/thread/asm.hpp"
#include "arch/trap/trap.hpp"

namespace kernel {

    struct Thread {
        static constexpr uint32_t Cnt_Max    = 2;
        static constexpr uint32_t Stack_Size = 4096;

        enum class State : uint32_t {
            Ready, Running, Dead
        };

        State            state_;
        arch::TrapFrame* trap_frame_;
    };

    class  ThreadScheduler {
    private:
        alignas(16) uint8_t threads_stack[Thread::Cnt_Max][Thread::Stack_Size];
        Thread              threads[Thread::Cnt_Max];
        Thread*             threads_cur;
        uint32_t            threads_cnt;

    public:
        static ThreadScheduler& Get();

    public:
        Thread*          Create(void (*entry)());
        void             Yield() { arch::arch_yield(); }
        arch::TrapFrame* Schedule(arch::TrapFrame* trap_frame);
    };
}
