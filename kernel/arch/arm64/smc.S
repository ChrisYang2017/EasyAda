.global do_smc
.section ".text","ax"

do_smc:
    smc #0
    ldr x5, [sp]
    cbz x5, 1f
    stp x0, x1, [x4, #0]
    stp x2, x3, [x4, #16]
1:
    ret
