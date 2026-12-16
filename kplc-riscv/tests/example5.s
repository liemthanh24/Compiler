# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE5
# Target simulator: RARS

.text
.globl main
main:
    j L1

func_F_1:
    addi sp, sp, -20
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 20
    ret
L1:
    addi sp, sp, -16
    mv fp, sp
    li a7, 10
    ecall
