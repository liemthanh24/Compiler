# Generated RISC-V (RV32IM) assembly for KPL program: SWAP
# Target simulator: RARS

.text
.globl main
main:
    addi sp, sp, -24
    mv fp, sp
    li t0, 10
    sw t0, 16(fp)
    li t0, 20
    sw t0, 20(fp)
    lw t0, 20(fp)
    lw t1, 16(fp)
    sw t0, 16(fp)
    sw t1, 20(fp)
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
