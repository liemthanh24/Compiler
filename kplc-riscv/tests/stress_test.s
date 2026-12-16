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
    li t1, 10
    add t0, t0, t1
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
    li t1, 2
    mul t0, t0, t1
    sw t0, 0(fp)
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 20
    ret
L1:
    addi sp, sp, -52
    mv fp, sp
    li t0, 17
    li t1, 5
    div t0, t0, t1
    neg t0, t0
    sw t0, 16(fp)
    lw t0, 16(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 3
    li t1, 4
    li t2, 2
    mul t1, t1, t2
    add t0, t0, t1
    neg t0, t0
    sw t0, 20(fp)
    lw t0, 20(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 1
    li t1, 2
    li t2, 3
    li t3, 4
    li t4, 5
    li s1, 6
    li s2, 7
    li s3, 8
    li s4, 9
    li s5, 10
    addi sp, sp, -4
    sw s5, 0(sp)
    li s5, 11
    addi sp, sp, -4
    sw s5, 0(sp)
    li s5, 12
    addi sp, sp, -4
    sw s5, 0(sp)
    li s5, 13
    addi sp, sp, -4
    sw s5, 0(sp)
    li s5, 14
    addi sp, sp, -4
    sw s5, 0(sp)
    li s5, 15
    lw s6, 0(sp)
    addi sp, sp, 4
    add s6, s6, s5
    lw s5, 0(sp)
    addi sp, sp, 4
    add s5, s5, s6
    lw s6, 0(sp)
    addi sp, sp, 4
    add s6, s6, s5
    lw s5, 0(sp)
    addi sp, sp, 4
    add s5, s5, s6
    lw s6, 0(sp)
    addi sp, sp, 4
    add s6, s6, s5
    add s4, s4, s6
    add s3, s3, s4
    add s2, s2, s3
    add s1, s1, s2
    add t4, t4, s1
    add t3, t3, t4
    add t2, t2, t3
    add t1, t1, t2
    add t0, t0, t1
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 1
    mv a0, t0
    mv t5, fp
    jal func_DOUBLE_4
    mv t0, a0
    li t1, 2
    addi sp, sp, -4
    sw t0, 0(sp)
    mv a0, t1
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    addi sp, sp, 4
    mv t1, a0
    li t2, 3
    li t3, 4
    li t4, 5
    li s1, 6
    li s2, 7
    li s3, 8
    li s4, 9
    addi sp, sp, -32
    sw t0, 0(sp)
    sw t1, 4(sp)
    sw t2, 8(sp)
    sw t3, 12(sp)
    sw t4, 16(sp)
    sw s1, 20(sp)
    sw s2, 24(sp)
    sw s3, 28(sp)
    mv a0, s4
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    lw t1, 4(sp)
    lw t2, 8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw s1, 20(sp)
    lw s2, 24(sp)
    lw s3, 28(sp)
    addi sp, sp, 32
    mv s4, a0
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 10
    addi sp, sp, -32
    sw t0, 0(sp)
    sw t1, 4(sp)
    sw t2, 8(sp)
    sw t3, 12(sp)
    sw t4, 16(sp)
    sw s1, 20(sp)
    sw s2, 24(sp)
    sw s3, 28(sp)
    mv a0, s4
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    lw t1, 4(sp)
    lw t2, 8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw s1, 20(sp)
    lw s2, 24(sp)
    lw s3, 28(sp)
    addi sp, sp, 32
    mv s4, a0
    addi sp, sp, -8
    lw t5, 8(sp)
    sw t5, 0(sp)
    sw s4, 4(sp)
    mv a0, t0
    mv a1, t1
    mv a2, t2
    mv a3, t3
    mv a4, t4
    mv a5, s1
    mv a6, s2
    mv a7, s3
    mv t5, fp
    jal func_ADD10_2
    addi sp, sp, 8
    addi sp, sp, 4
    mv t0, a0
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 1
    li t1, 2
    li t2, 3
    li t3, 4
    li t4, 5
    li s1, 6
    li s2, 7
    li s3, 8
    li s4, 9
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 10
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 11
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 12
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 13
    addi sp, sp, -4
    sw s4, 0(sp)
    li s4, 7
    addi sp, sp, -32
    sw t0, 0(sp)
    sw t1, 4(sp)
    sw t2, 8(sp)
    sw t3, 12(sp)
    sw t4, 16(sp)
    sw s1, 20(sp)
    sw s2, 24(sp)
    sw s3, 28(sp)
    mv a0, s4
    mv t5, fp
    jal func_DOUBLE_4
    lw t0, 0(sp)
    lw t1, 4(sp)
    lw t2, 8(sp)
    lw t3, 12(sp)
    lw t4, 16(sp)
    lw s1, 20(sp)
    lw s2, 24(sp)
    lw s3, 28(sp)
    addi sp, sp, 32
    mv s4, a0
    addi sp, sp, -24
    lw t5, 40(sp)
    sw t5, 0(sp)
    lw t5, 36(sp)
    sw t5, 4(sp)
    lw t5, 32(sp)
    sw t5, 8(sp)
    lw t5, 28(sp)
    sw t5, 12(sp)
    lw t5, 24(sp)
    sw t5, 16(sp)
    sw s4, 20(sp)
    mv a0, t0
    mv a1, t1
    mv a2, t2
    mv a3, t3
    mv a4, t4
    mv a5, s1
    mv a6, s2
    mv a7, s3
    mv t5, fp
    jal func_ADD14_3
    addi sp, sp, 24
    addi sp, sp, 20
    mv t0, a0
    sw t0, 24(fp)
    lw t0, 24(fp)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li t0, 0
    sw t0, 28(fp)
L2:
    lw t0, 28(fp)
    li t1, 5
    bge t0, t1, L3
    addi t0, fp, 32
    lw t1, 28(fp)
    slli t1, t1, 2
    add t0, t0, t1
    lw t1, 28(fp)
    li t2, 1
    add t1, t1, t2
    sw t1, 0(t0)
    addi t0, fp, 32
    lw t1, 28(fp)
    slli t1, t1, 2
    add t0, t0, t1
    mv a0, t0
    mv t5, fp
    jal proc_INCVAR_1
    lw t0, 28(fp)
    li t1, 1
    add t0, t0, t1
    sw t0, 28(fp)
    j L2
L3:
    addi t0, fp, 32
    li t1, 0
    slli t1, t1, 2
    add t0, t0, t1
    lw t0, 0(t0)
    addi t1, fp, 32
    li t2, 4
    slli t2, t2, 2
    add t1, t1, t2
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
    li t0, 3
    li t1, 3
    bne t0, t1, L4
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L5
L4:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L5:
    li t0, 3
    li t1, 4
    beq t0, t1, L6
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L7
L6:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L7:
    li t0, 3
    li t1, 4
    bge t0, t1, L8
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L9
L8:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L9:
    li t0, 3
    li t1, 3
    bgt t0, t1, L10
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L11
L10:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L11:
    li t0, 5
    li t1, 4
    ble t0, t1, L12
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L13
L12:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L13:
    li t0, 5
    li t1, 5
    blt t0, t1, L14
    li t0, 1
    mv a0, t0
    li a7, 1
    ecall
    j L15
L14:
    li t0, 0
    mv a0, t0
    li a7, 1
    ecall
L15:
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
