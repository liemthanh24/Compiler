# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE2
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
    lw t0, 16(fp)
    li t1, 0
    bne t0, t1, L2
    li t0, 1
    sw t0, 0(fp)
    j L3
L2:
    lw t0, 16(fp)
    lw t1, 16(fp)
    li t2, 1
    sub t1, t1, t2
    addi sp, sp, -4
    sw t0, 0(sp)
    mv a0, t1
    lw t5, 12(fp)
    jal func_F_1
    lw t0, 0(sp)
    addi sp, sp, 4
    mv t1, a0
    mul t0, t0, t1
    sw t0, 0(fp)
L3:
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 20
    ret
L1:
    addi sp, sp, -20
    mv fp, sp
    addi t0, fp, 16
    li t1, 1
    sw t1, 0(t0)
L4:
    lw t1, 0(t0)
    li t2, 7
    bgt t1, t2, L5
    li a0, 10
    li a7, 11
    ecall
    lw t1, 16(fp)
    addi sp, sp, -4
    sw t0, 0(sp)
    mv a0, t1
    mv t5, fp
    jal func_F_1
    lw t0, 0(sp)
    addi sp, sp, 4
    mv t1, a0
    mv a0, t1
    li a7, 1
    ecall
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L4
L5:
    li a7, 10
    ecall
