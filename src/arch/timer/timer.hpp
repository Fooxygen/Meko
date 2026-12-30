
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace arch {

    constexpr uintptr_t kMTimeAddr = 0x0200bff8;

    extern "C" {
        void timer_interrupt_enable();
        void timer_set(uint64_t);
    }

    uint64_t timer_now();
    void     timer_arm(uint64_t ticks);
}
