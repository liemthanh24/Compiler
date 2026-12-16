# Generated RISC-V (RV32IM) assembly for KPL program: STRESSTEST
# Target simulator: RARS

.text
.globl main
main:
    j L1

proc_INCVAR_1:
    addi sp, sp, -20
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    lw t0, 16(fp)
    lw t0, 0(t0)
    addi t0, t0, 10
    lw t5, 16(fp)
    sw t0, 0(t5)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 20
    ret

func_ADD10_2:
    addi sp, sp, -56
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    sw a2, 24(fp)
    sw a3, 28(fp)
    sw a4, 32(fp)
    sw a5, 36(fp)
    sw a6, 40(fp)
    sw a7, 44(fp)
    lw t5, 56(fp)
    sw t5, 48(fp)
    lw t5, 60(fp)
    sw t5, 52(fp)
    lw t0, 16(fp)
    lw t1, 20(fp)
    add t0, t0, t1
    lw t1, 24(fp)
    add t0, t0, t1
    lw t1, 28(fp)
    add t0, t0, t1
    lw t1, 32(fp)
    add t0, t0, t1
    lw t1, 36(fp)
    add t0, t0, t1
    lw t1, 40(fp)
    add t0, t0, t1
    lw t1, 44(fp)
    add t0, t0, t1
    lw t1, 48(fp)
    add t0, t0, t1
    lw t1, 52(fp)
    add t0, t0, t1
    sw t0, 0(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 56
    ret

func_ADD14_3:
    addi sp, sp, -72
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    sw a2, 24(fp)
    sw a3, 28(fp)
    sw a4, 32(fp)
    sw a5, 36(fp)
    sw a6, 40(fp)
    sw a7, 44(fp)
    lw t5, 72(fp)
    sw t5, 48(fp)
    lw t5, 76(fp)
    sw t5, 52(fp)
    lw t5, 80(fp)
    sw t5, 56(fp)
    lw t5, 84(fp)
    sw t5, 60(fp)
    lw t5, 88(fp)
    sw t5, 64(fp)
    lw t5, 92(fp)
    sw t5, 68(fp)
    lw t0, 16(fp)
    lw t1, 20(fp)
    add t0, t0, t1
    lw t1, 24(fp)
    add t0, t0, t1
    lw t1, 28(fp)
    add t0, t0, t1
    lw t1, 32(fp)
    add t0, t0, t1
    lw t1, 36(fp)
    add t0, t0, t1
    lw t1, 40(fp)
    add t0, t0, t1
    lw t1, 44(fp)
    add t0, t0, t1
    lw t1, 48(fp)
    add t0, t0, t1
    lw t1, 52(fp)
    add t0, t0, t1
    lw t1, 56(fp)
    add t0, t0, t1
    lw t1, 60(fp)
    add t0, t0, t1
    lw t1, 64(fp)
    add t0, t0, t1
    lw t1, 68(fp)
    add t0, t0, t1
    sw t0, 0(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 72
    ret

func_DOUBLE_4:
    addi sp, sp, -20
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    lw t0, 16(fp)
    slli t0, t0, 1
    sw t0, 0(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 20
    ret
L1:
    addi sp, sp, -52
    mv fp, sp
    li t0, -3
    sw t0, 16(fp)
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, -11
    sw t0, 20(fp)
    lw t0, 20(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 120
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a0, 1
    mv t5, fp
    jal func_DOUBLE_4
    mv t0, a0
    addi sp, sp, -4
    sw t0, 0(sp)
    li a0, 2
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    addi sp, sp, 4
    mv t1, a0
    addi sp, sp, -8
    sw t0, 0(sp)
    sw t1, 4(sp)
    li a0, 9
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    lw t1, 4(sp)
    addi sp, sp, 8
    mv t2, a0
    addi sp, sp, -12
    sw t0, 0(sp)
    sw t1, 4(sp)
    sw t2, 8(sp)
    li a0, 10
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    lw t1, 4(sp)
    lw t2, 8(sp)
    addi sp, sp, 12
    mv t3, a0
    addi sp, sp, -8
    sw t2, 0(sp)
    sw t3, 4(sp)
    mv a0, t0
    mv a1, t1
    li a2, 3
    li a3, 4
    li a4, 5
    li a5, 6
    li a6, 7
    li a7, 8
    mv t5, fp
    jal func_ADD10_2
    addi sp, sp, 8
    mv t0, a0
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a0, 7
    mv t5, fp
    jal func_DOUBLE_4
    mv t0, a0
    addi sp, sp, -24
    li t5, 9
    sw t5, 0(sp)
    li t5, 10
    sw t5, 4(sp)
    li t5, 11
    sw t5, 8(sp)
    li t5, 12
    sw t5, 12(sp)
    li t5, 13
    sw t5, 16(sp)
    sw t0, 20(sp)
    li a0, 1
    li a1, 2
    li a2, 3
    li a3, 4
    li a4, 5
    li a5, 6
    li a6, 7
    li a7, 8
    mv t5, fp
    jal func_ADD14_3
    addi sp, sp, 24
    mv t0, a0
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    sw zero, 28(fp)
L2:
    lw t0, 28(fp)
    li t1, 5
    bge t0, t1, L3
    addi t0, fp, 32
    lw t1, 28(fp)
    slli t1, t1, 2
    add t0, t0, t1
    lw t1, 28(fp)
    addi t1, t1, 1
    sw t1, 0(t0)
    addi t0, fp, 32
    lw t1, 28(fp)
    slli t1, t1, 2
    add t0, t0, t1
    mv a0, t0
    mv t5, fp
    jal proc_INCVAR_1
    lw t0, 28(fp)
    addi t0, t0, 1
    sw t0, 28(fp)
    j L2
L3:
    addi t0, fp, 32
    lw t0, 0(t0)
    addi t1, fp, 32
    addi t1, t1, 16
    lw t1, 0(t1)
    add t0, t0, t1
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 1
    sw t0, 16(fp)
    li t0, 2
    sw t0, 20(fp)
    li t0, 3
    sw t0, 24(fp)
    lw t0, 20(fp)
    lw t1, 24(fp)
    lw t2, 16(fp)
    sw t0, 16(fp)
    sw t1, 20(fp)
    sw t2, 24(fp)
    lw t0, 16(fp)
    li t1, 100
    mul t0, t0, t1
    lw t1, 20(fp)
    li t2, 10
    mul t1, t1, t2
    add t0, t0, t1
    lw t1, 24(fp)
    add t0, t0, t1
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a0, 1
    li a7, 1
    ecall
    j L5
L4:
    li a0, 0
    li a7, 1
    ecall
L5:
    li a0, 1
    li a7, 1
    ecall
    j L7
L6:
    li a0, 0
    li a7, 1
    ecall
L7:
    li a0, 1
    li a7, 1
    ecall
    j L9
L8:
    li a0, 0
    li a7, 1
    ecall
L9:
    li a0, 1
    li a7, 1
    ecall
    j L11
L10:
    li a0, 0
    li a7, 1
    ecall
L11:
    li a0, 1
    li a7, 1
    ecall
    j L13
L12:
    li a0, 0
    li a7, 1
    ecall
L13:
    li a0, 1
    li a7, 1
    ecall
    j L15
L14:
    li a0, 0
    li a7, 1
    ecall
L15:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
