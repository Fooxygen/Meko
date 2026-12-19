
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text.entry, "ax"
.global _start

_start:
    la      sp, __stack_top
    la      t0, __bss_start
    la      t1, __bss_end

1:
    bgeu    t0, t1, 2f      # if t0 >= t1 then 2f
    sb      zero, 0(t0)     # store zero in t0 + 0
    addi    t0, t0, 1       # t0 = t0 + 1
    j       1b              # jump to 1b

2:
    call    main

3:
    wfi
    j       3b
