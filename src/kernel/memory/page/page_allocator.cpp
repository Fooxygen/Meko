
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <optional>

#include "arch/linker.hpp"
#include "kernel/memory/page/page_allocator.hpp"
#include "lib/support/memory.hpp"

namespace kernel {

    namespace {
        page_allocator page_allocator_instance;
    }

    // page_allocator

    page_allocator&
            page_allocator::get()
    {
        return page_allocator_instance;
    }

    void    page_allocator::init() {
        next_ptr_ = (arch::bss_end() + kPageSize - 1) & ~(kPageSize - 1);   // align to page boundary
        end_ptr_  = arch::stack_bottom();
    }

    std::optional<uintptr_t>
            page_allocator::allocate()
    {
        if (next_ptr_ >= end_ptr_) return std::nullopt;

        // Page Base Address Layout (Based on Sv39)
        // unused   PPN     offset
        // 63:56    55:12   11:0

        uint64_t begin_ptr = next_ptr_;
        next_ptr_ += kPageSize;
        memset(reinterpret_cast<void*>(begin_ptr), 0, kPageSize);
        return begin_ptr;
    }
}
