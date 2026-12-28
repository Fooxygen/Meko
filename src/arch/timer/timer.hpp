
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace arch {

    constexpr uintptr_t kMTimeAddr    = 0x0200bff8;
    constexpr uintptr_t kMTimeCmpAddr = 0x02004000;

    extern "C" {
        void timer_interrupt_enable();
    }

    uint64_t timer_now();
    void     timer_arm(uint64_t ticks);
}
