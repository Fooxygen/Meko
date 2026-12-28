
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text
.global timer_interrupt_enable

timer_interrupt_enable:
    li      t0, (1 << 7)
    csrs    mie, t0             # allow interrupts from timer
    csrsi   mstatus, (1 << 3)   # allow global interrupts
    ret
