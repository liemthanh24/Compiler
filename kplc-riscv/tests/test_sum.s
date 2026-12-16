# Generated RISC-V (RV32IM) assembly for KPL program: TESTSUM
# Target simulator: RARS

.text
.globl main
main:
    addi sp, sp, -20
    mv fp, sp
    li t0, 10
    sw t0, 16(fp)
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 60
    sw t0, 16(fp)
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
