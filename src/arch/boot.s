
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text.entry, "ax"
.global _start

_start:
    la      sp, __stack_bottom
    la      t0, __bss_start
    la      t1, __bss_end

.Lbss_clear:
    bgeu    t0, t1, .Lmain_enter    # if t0 >= t1 then jump to .main_enter
    sb      zero, 0(t0)             # store zero in t0 + 0
    addi    t0, t0, 1               # t0 = t0 + 1
    j       .Lbss_clear             # loop

.Lmain_enter:
    la      t0, trap_entry
    csrw    mtvec, t0

    call    main

.Lidle:
    wfi
    j       .Lidle
