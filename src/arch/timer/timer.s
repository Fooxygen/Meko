
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text
.global timer_interrupt_enable
.global timer_set

timer_interrupt_enable:
    li      t0, (1 << 5) | (1 << 1)     # set stie|ssie to enable timer and software interrupts
    csrs    sie, t0
    csrsi   sstatus, (1 << 1)           # set spie      to enable global interrupt
    ret

timer_set:
    csrw    stimecmp, a0
    ret
