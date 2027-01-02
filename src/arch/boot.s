
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text.entry, "ax"
.global _start

_start:
    la      sp, __stack_bottom
    la      t0, __bss_begin
    la      t1, __bss_end

.Lbss_clear:
    bgeu    t0, t1, .Lpmp_set       # if t0 >= t1 then jump to .Lpmp_set
    sb      zero, 0(t0)             # store zero in t0 + 0
    addi    t0, t0, 1               # t0 = t0 + 1
    j       .Lbss_clear             # loop

.Lpmp_set:
    li      t0, -1
    csrw    pmpaddr0, t0            # cover maximum address range
    li      t0, 0x1f
    csrw    pmpcfg0, t0             # NAPOT, set rwx permission
    j       .Ls_entry

.Ls_entry:
    la      t0, .Lmain_entry
    csrw    mepc, t0

    li      t0, ~(0b11 << 11)       # stay s-mode after mret
    csrc    mstatus, t0
    li      t0,  (0b01 << 11)
    csrs    mstatus, t0

    li      t0, (1 << 63)
    csrs    menvcfg, t0             # enable stimecmp in s/u-mode

    li      t0, (1 << 1)
    csrs    mcounteren, t0          # allow reading of time in s-mode
    
    li      t0, 0x222
    csrs    mideleg, t0             # deleg partial interrupts of s-mode to s-mode

    mret

.Lmain_entry:
    la      t0, trap_entry
    csrw    stvec, t0

    call    main

.Lidle:
    wfi
    j       .Lidle
