# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE3
# Target simulator: RARS

.text
.globl main
main:
    j L1

proc_HANOI_1:
    addi sp, sp, -28
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    sw a2, 24(fp)
    lw t0, 16(fp)
    li t1, 0
    beq t0, t1, L2
    lw t0, 16(fp)
    li t1, 1
    sub t0, t0, t1
    lw t1, 20(fp)
    li t2, 6
    lw t3, 20(fp)
    sub t2, t2, t3
    lw t3, 24(fp)
    sub t2, t2, t3
    mv a0, t0
    mv a1, t1
    mv a2, t2
    lw t5, 12(fp)
    jal proc_HANOI_1
    lw t0, 12(fp)
    lw t0, 16(t0)
    li t1, 1
    add t0, t0, t1
    lw t5, 12(fp)
    sw t0, 16(t5)
    li a0, 10
    li a7, 11
    ecall
    lw t0, 12(fp)
    lw t0, 16(t0)
    mv a0, t0
    li a7, 1
    ecall
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    lw t0, 20(fp)
    mv a0, t0
    li a7, 1
    ecall
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    lw t0, 16(fp)
    li t1, 1
    sub t0, t0, t1
    li t1, 6
    lw t2, 20(fp)
    sub t1, t1, t2
    lw t2, 24(fp)
    sub t1, t1, t2
    lw t2, 24(fp)
    mv a0, t0
    mv a1, t1
    mv a2, t2
    lw t5, 12(fp)
    jal proc_HANOI_1
L2:
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 28
    ret
L1:
    addi sp, sp, -36
    mv fp, sp
    addi t0, fp, 20
    li t1, 1
    sw t1, 0(t0)
L3:
    lw t1, 0(t0)
    li t2, 4
    bgt t1, t2, L4
    addi t1, fp, 16
    li t2, 1
    sw t2, 0(t1)
L5:
    lw t2, 0(t1)
    li t3, 4
    bgt t2, t3, L6
    li t2, 32
    mv a0, t2
    li a7, 11
    ecall
    lw t2, 0(t1)
    addi t2, t2, 1
    sw t2, 0(t1)
    j L5
L6:
    li a7, 12
    ecall
    mv t1, a0
    sw t1, 32(fp)
    lw t1, 32(fp)
    mv a0, t1
    li a7, 11
    ecall
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L3
L4:
    li t0, 1
    sw t0, 24(fp)
    li t0, 2
    sw t0, 28(fp)
    addi t0, fp, 20
    li t1, 2
    sw t1, 0(t0)
L7:
    lw t1, 0(t0)
    li t2, 4
    bgt t1, t2, L8
    li t1, 0
    sw t1, 16(fp)
    lw t1, 20(fp)
    lw t2, 24(fp)
    lw t3, 28(fp)
    addi sp, sp, -4
    sw t0, 0(sp)
    mv a0, t1
    mv a1, t2
    mv a2, t3
    mv t5, fp
    jal proc_HANOI_1
    lw t0, 0(sp)
    addi sp, sp, 4
    li a0, 10
    li a7, 11
    ecall
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L7
L8:
    li a7, 10
    ecall
