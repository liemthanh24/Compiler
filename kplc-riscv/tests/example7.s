# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE2
# Target simulator: RARS

.text
.globl main
main:
    addi sp, sp, -20
    mv fp, sp
    addi t0, fp, 16
    li t1, 1
    sw t1, 0(t0)
L1:
    lw t1, 0(t0)
    li t2, 7
    bgt t1, t2, L2
    li a0, 10
    li a7, 11
    ecall
    lw t1, 16(fp)
    mv a0, t1
    li a7, 1
    ecall
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L1
L2:
    li a7, 10
    ecall
