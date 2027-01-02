
#   Meko
#   Copyright (c) 2027 Fooxygen.
#   Licensed under the MIT License.

.section .text
.global page_table_enable

page_table_enable:
    csrw    satp, a0
    sfence.vma
    ret
