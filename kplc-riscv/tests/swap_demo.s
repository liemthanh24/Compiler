# Generated RISC-V (RV32IM) assembly for KPL program: SWAPDEMO
# Target simulator: RARS

.text
.globl main
main:
    j L1

proc_SWAP_1:
    addi sp, sp, -28
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    lw t0, 16(fp)
    lw t0, 0(t0)
    sw t0, 24(fp)
    lw t0, 20(fp)
    lw t0, 0(t0)
    lw t5, 16(fp)
    sw t0, 0(t5)
    lw t0, 24(fp)
    lw t5, 20(fp)
    sw t0, 0(t5)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 28
    ret
L1:
    addi sp, sp, -24
    mv fp, sp
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 16(fp)
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 20(fp)
    addi t0, fp, 16
    addi t1, fp, 20
    mv a0, t0
    mv a1, t1
    mv t5, fp
    jal proc_SWAP_1
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    lw t0, 20(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
