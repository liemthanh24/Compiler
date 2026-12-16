/*
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * Basic size and address definitions shared with symtab.h.
 * Stack-machine opcodes have been removed for direct RISC-V (RV32IM) codegen.
 */

#ifndef __INSTRUCTIONS_H__
#define __INSTRUCTIONS_H__

#define TRUE 1
#define FALSE 0
#define DC_VALUE 0
#define INT_SIZE 1
#define CHAR_SIZE 1

typedef int WORD;
typedef int CodeAddress;

#endif
