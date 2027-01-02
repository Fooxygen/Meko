
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>
#include <optional>

#include "arch/trap/trap.hpp"

namespace kernel {

    [[noreturn]]
    void thread_exit();

    struct thread {
        static constexpr uint32_t kCntMax    = 2;
        static constexpr uint32_t kStackSize = 4096;

        enum class status : uint32_t {
            ready, running, dead
        };

        status            status_;
        arch::trap_frame* trap_frame_;
    };

    class  thread_scheduler {
    public:
        static constexpr uint64_t kTimeSlice = 50000;

    private:
        thread              threads_[thread::kCntMax];
        thread*             threads_cur_;
        uint32_t            threads_cnt_;
        alignas(16) uint8_t threads_stack_[thread::kCntMax][thread::kStackSize];

    public:
        static thread_scheduler& get();

    public:
        std::optional<thread*> create(void (*entry)());
        arch::trap_frame*      schedule(arch::trap_frame* trap_frame);

        void yield() {
            arch::trap_interrupt_soft_set();
        }
        void kill();
    };
}
