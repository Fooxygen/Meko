
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#include <initializer_list>

#include "arch/memory/page/page.hpp"
#include "kernel/memory/page/page_allocator.hpp"
#include "kernel/memory/page/page_table.hpp"

namespace kernel {

    // page_table

    bool page_table::init() {
        auto page = page_allocator::get().allocate();
        if (page.has_value()) {
            root_ptr_ = *page;
            return true;
        }
        return false;
    }

    bool page_table::address_map(uintptr_t va, uintptr_t pa, uint64_t flags) {
        auto table = reinterpret_cast<uint64_t*>(root_ptr_);

        // Virtual Address Layout
        // sign_extend  VPN[2]  VPN[1]  VPN[0]  offset
        // 63:39        38:30   29:21   20:12   11:0

        uint64_t vpn2  = (va >> 30) & 0b111111111;
        uint64_t vpn1  = (va >> 21) & 0b111111111;
        uint64_t vpn0  = (va >> 12) & 0b111111111;
        uint64_t ppn   = (pa >> 12);

        // Page Table Entry(PTE) Layout
        // reserved     PPN     RSW     D A G U X W R V
        // 63:54        53:10   9:8     7:0

        // Level 2~1
        for (auto vpn : { vpn2, vpn1 }) {
            auto& entry = table[vpn];
            if (!(entry & arch::kPageTableEntryV)) {
                auto page = kernel::page_allocator::get().allocate();
                if (page.has_value()) {
                    entry = ((*page >> 12) << 10) | arch::kPageTableEntryV;
                    table = reinterpret_cast<uint64_t*>(*page);
                }
                else return false;
            }
            else {
                uintptr_t page = (entry >> 10) << 12;
                table = reinterpret_cast<uint64_t*>(page);
            }
        }

        // Level 0
        table[vpn0] = (ppn << 10) | flags | arch::kPageTableEntryV;

        return true;
    }
}
