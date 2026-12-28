
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace arch {

    constexpr uintptr_t kTrapCauseInterrupt = uintptr_t{1} << 63;
    constexpr uintptr_t kTrapCauseTimer     = kTrapCauseInterrupt | 7;
    constexpr uintptr_t kTrapCauseEcall     = 11;

    extern "C" {
        void trap_ecall();
    }

    struct trap_frame {
        uint64_t mepc_;     // mepc,    0
        uint64_t mstatus_;  // mstatus, 8

        uint64_t ra_;       // x1,      16
        uint64_t gp_;       // x3,      24
        uint64_t tp_;       // x4,      32
        uint64_t t0_;
        uint64_t t1_;
        uint64_t t2_;
        uint64_t s0_;
        uint64_t s1_;
        uint64_t a0_;
        uint64_t a1_;
        uint64_t a2_;
        uint64_t a3_;
        uint64_t a4_;
        uint64_t a5_;
        uint64_t a6_;
        uint64_t a7_;
        uint64_t s2_;
        uint64_t s3_;
        uint64_t s4_;
        uint64_t s5_;
        uint64_t s6_;
        uint64_t s7_;
        uint64_t s8_;
        uint64_t s9_;
        uint64_t s10_;
        uint64_t s11_;
        uint64_t t3_;
        uint64_t t4_;
        uint64_t t5_;
        uint64_t t6_;       // x31,     248
    };
    static_assert(sizeof(trap_frame) == 256);
}
