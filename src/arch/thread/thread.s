
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text
.global arch_yield

arch_yield:
    ecall
    ret
