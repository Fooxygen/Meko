
//  Meko
//  Copyright (c) 2027 Fooxygen.
//  Licensed under the MIT License.

#pragma once

#include "arch/trap/trap.hpp"

namespace kernel {

    extern "C"
    arch::trap_frame* trap_handler(uintptr_t cause, arch::trap_frame* frame);
}
