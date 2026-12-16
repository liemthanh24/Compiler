# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE2
# Target simulator: RARS

.text
.globl main
main:
    li t6, -4044
    add sp, sp, t6
    mv fp, sp
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 20(fp)
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 16(fp)
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 24(fp)
    li t6, 4028
    add t0, fp, t6
    li t1, 0
    sw t1, 0(t0)
L1:
    lw t1, 0(t0)
    lw t2, 20(fp)
    li t3, 1
    sub t2, t2, t3
    bgt t1, t2, L2
    li t6, 4032
    add t1, fp, t6
    li t2, 0
    sw t2, 0(t1)
L3:
    lw t2, 0(t1)
    lw t3, 16(fp)
    li t4, 1
    sub t3, t3, t4
    bgt t2, t3, L4
    li t6, 4036
    add t2, fp, t6
    li t3, 0
    sw t3, 0(t2)
L5:
    lw t3, 0(t2)
    lw t4, 24(fp)
    li s1, 1
    sub t4, t4, s1
    bgt t3, t4, L6
    addi t3, fp, 28
    li t6, 4028
    add t6, fp, t6
    lw t4, 0(t6)
    li t6, 400
    mul t4, t4, t6
    add t3, t3, t4
    li t6, 4032
    add t6, fp, t6
    lw t4, 0(t6)
    li t6, 40
    mul t4, t4, t6
    add t3, t3, t4
    li t6, 4036
    add t6, fp, t6
    lw t4, 0(t6)
    slli t4, t4, 2
    add t3, t3, t4
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    lw t3, 0(t2)
    addi t3, t3, 1
    sw t3, 0(t2)
    j L5
L6:
    lw t2, 0(t1)
    addi t2, t2, 1
    sw t2, 0(t1)
    j L3
L4:
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L1
L2:
    li t0, 0
    li t6, 4040
    add t6, fp, t6
    sw t0, 0(t6)
    li t6, 4028
    add t0, fp, t6
    li t1, 0
    sw t1, 0(t0)
L7:
    lw t1, 0(t0)
    lw t2, 20(fp)
    li t3, 1
    sub t2, t2, t3
    bgt t1, t2, L8
    li t6, 4032
    add t1, fp, t6
    li t2, 0
    sw t2, 0(t1)
L9:
    lw t2, 0(t1)
    lw t3, 16(fp)
    li t4, 1
    sub t3, t3, t4
    bgt t2, t3, L10
    li t6, 4036
    add t2, fp, t6
    li t3, 0
    sw t3, 0(t2)
L11:
    lw t3, 0(t2)
    lw t4, 24(fp)
    li s1, 1
    sub t4, t4, s1
    bgt t3, t4, L12
    li t6, 4040
    add t6, fp, t6
    lw t3, 0(t6)
    addi t4, fp, 28
    li t6, 4028
    add t6, fp, t6
    lw s1, 0(t6)
    li t6, 400
    mul s1, s1, t6
    add t4, t4, s1
    li t6, 4032
    add t6, fp, t6
    lw s1, 0(t6)
    li t6, 40
    mul s1, s1, t6
    add t4, t4, s1
    li t6, 4036
    add t6, fp, t6
    lw s1, 0(t6)
    slli s1, s1, 2
    add t4, t4, s1
    lw t4, 0(t4)
    add t3, t3, t4
    li t6, 4040
    add t6, fp, t6
    sw t3, 0(t6)
    lw t3, 0(t2)
    addi t3, t3, 1
    sw t3, 0(t2)
    j L11
L12:
    lw t2, 0(t1)
    addi t2, t2, 1
    sw t2, 0(t1)
    j L9
L10:
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L7
L8:
    li t6, 4040
    add t6, fp, t6
    lw t0, 0(t6)
    mv a0, t0
    li a7, 1
    ecall
    li a7, 10
    ecall
