# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE1
# Target simulator: RARS

.text
.globl main
main:
    addi sp, sp, -16
    mv fp, sp
    li a7, 10
    ecall
