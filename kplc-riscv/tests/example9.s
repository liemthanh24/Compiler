# Generated RISC-V (RV32IM) assembly for KPL program: EXAMPLE2
# Target simulator: RARS

.text
.globl main
main:
    j L1

func_FSUM_1:
    j L2

proc_PSUM1_2:
    addi sp, sp, -28
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    li t0, 0
    sw t0, 24(fp)
    addi t0, fp, 20
    li t1, 1
    sw t1, 0(t0)
L3:
    lw t1, 0(t0)
    lw t2, 16(fp)
    bgt t1, t2, L4
    lw t1, 24(fp)
    lw t2, 20(fp)
    add t1, t1, t2
    sw t1, 24(fp)
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L3
L4:
    lw t0, 24(fp)
    lw t1, 12(fp)
    lw t1, 12(t1)
    lw t1, 24(t1)
    add t0, t0, t1
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    lw t0, 24(fp)
    lw t1, 12(fp)
    lw t1, 12(t1)
    lw t1, 24(t1)
    add t0, t0, t1
    lw t5, 12(fp)
    sw t0, 0(t5)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 28
    ret

proc_PSUM2_3:
    addi sp, sp, -28
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    sw a1, 20(fp)
    lw t0, 16(fp)
    mv a0, t0
    lw t5, 12(fp)
    jal proc_PSUM1_2
    li t0, 0
    lw t5, 20(fp)
    sw t0, 0(t5)
    addi t0, fp, 24
    li t1, 1
    sw t1, 0(t0)
L5:
    lw t1, 0(t0)
    lw t2, 16(fp)
    bgt t1, t2, L6
    lw t1, 20(fp)
    lw t1, 0(t1)
    lw t2, 24(fp)
    add t1, t1, t2
    lw t5, 20(fp)
    sw t1, 0(t5)
    lw t1, 0(t0)
    addi t1, t1, 1
    sw t1, 0(t0)
    j L5
L6:
    lw t0, 20(fp)
    lw t0, 0(t0)
    lw t1, 12(fp)
    lw t1, 12(t1)
    lw t1, 24(t1)
    add t0, t0, t1
    lw t5, 20(fp)
    sw t0, 0(t5)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 28
    ret
L2:
    addi sp, sp, -24
    sw fp, 4(sp)
    sw ra, 8(sp)
    sw t5, 12(sp)
    mv fp, sp
    sw a0, 16(fp)
    lw t0, 16(fp)
    addi t1, fp, 20
    mv a0, t0
    mv a1, t1
    mv t5, fp
    jal proc_PSUM2_3
    lw a0, 0(fp)
    lw ra, 8(fp)
    lw fp, 4(fp)
    addi sp, sp, 24
    ret
L1:
    addi sp, sp, -28
    mv fp, sp
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 24(fp)
    li a7, 5
    ecall
    mv t0, a0
    sw t0, 16(fp)
    lw t0, 16(fp)
    mv a0, t0
    mv t5, fp
    jal func_FSUM_1
    mv t0, a0
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
