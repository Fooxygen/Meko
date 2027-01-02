
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>

namespace arch {

    inline constexpr uint64_t kPageTableEntryV = 1 << 0;    // is_valid
    inline constexpr uint64_t kPageTableEntryR = 1 << 1;    // read
    inline constexpr uint64_t kPageTableEntryW = 1 << 2;    // write
    inline constexpr uint64_t kPageTableEntryX = 1 << 3;    // execute
    inline constexpr uint64_t kPageTableEntryA = 1 << 6;    // is_accessed
    inline constexpr uint64_t kPageTableEntryD = 1 << 7;    // is_dirty

    extern "C" {
        void page_table_enable(uint64_t satp);
    }
}
