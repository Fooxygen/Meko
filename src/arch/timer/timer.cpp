
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include "arch/timer/timer.hpp"

namespace arch {
    
    uint64_t timer_now() {
        return *reinterpret_cast<volatile uint64_t*>(kMTimeAddr);
    }

    void     timer_arm(uint64_t ticks) {
        *reinterpret_cast<volatile uint64_t*>(kMTimeCmpAddr) = timer_now() + ticks;
    }
}
