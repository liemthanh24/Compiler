# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE6
# Target simulator: RARS

.text
.globl main
main:
    j L1

func_F_1:
    addi sp, sp, -24
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    li t0, 10
    sw t0, 0(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 24
    ret

proc_P_2:
    addi sp, sp, -64
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    li t0, 97
    sw t0, 60(fp)
    li t0, 10
    addi t1, fp, 60
    mv a0, t0
    mv a1, t1
    lw t5, 12(fp)
    jal func_F_1
    mv t0, a0
    sw t0, 16(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 64
    ret
L1:
    addi sp, sp, -420
    mv fp, sp
    li t0, 10
    mv a0, t0
    mv t5, fp
    jal proc_P_2
    li a7, 10
    ecall
