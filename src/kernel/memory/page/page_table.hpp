
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>
#include <optional>

namespace kernel {

    class page_table {
    private:
        uintptr_t root_ptr_;

    public:
        uintptr_t root_ptr() const { return root_ptr_; }

    public:
        bool init();

        bool address_map(uintptr_t va, uintptr_t pa, uint64_t flags);
    };
}
