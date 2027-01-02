
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include <cstdint>
#include <optional>

namespace kernel {

    class page_allocator {
    public:
        static constexpr uint64_t kPageSize = 4096;

    private:
        uintptr_t next_ptr_;
        uintptr_t end_ptr_;

    public:
        static page_allocator& get();

    public:
        void init();

        std::optional<uintptr_t> allocate();
    };
}
