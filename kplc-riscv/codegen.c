/*
 * Direct RISC-V (RV32IM) Code Generator for KPL (target: RARS simulator).
 * Generates register-based RV32IM assembly directly without any stack-machine IR.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#include "reader.h"
#include "codegen.h"

extern SymTab* symtab;
extern Object* readiFunction;
extern Object* readcFunction;
extern Object* writeiProcedure;
extern Object* writecProcedure;
extern Object* writelnProcedure;

/* =========================================================================
 * Dynamic Assembly Text Buffer
 * ========================================================================= */

typedef struct {
  char* data;
  size_t length;
  size_t capacity;
} AsmBuffer;

static AsmBuffer asmBuf = { NULL, 0, 0 };
static int labelCounter = 0;
static int subCounter = 0;
int optLevel = 1;

static void appendAsm(const char* fmt, ...) {
  va_list args;
  va_list argsCopy;
  int needed;

  va_start(args, fmt);
  va_copy(argsCopy, args);
  needed = vsnprintf(NULL, 0, fmt, args);
  va_end(args);

  if (needed < 0) {
    va_end(argsCopy);
    return;
  }

  while (asmBuf.length + (size_t)needed + 1 > asmBuf.capacity) {
    size_t newCap = (asmBuf.capacity == 0) ? 16384 : asmBuf.capacity * 2;
    char* newData = (char*)realloc(asmBuf.data, newCap);
    if (newData == NULL) {
      fprintf(stderr, "codegen: out of memory\n");
      va_end(argsCopy);
      exit(1);
    }
    asmBuf.data = newData;
    asmBuf.capacity = newCap;
  }

  vsnprintf(asmBuf.data + asmBuf.length, (size_t)needed + 1, fmt, argsCopy);
  asmBuf.length += (size_t)needed;
  va_end(argsCopy);
}

void initCodeBuffer(void) {
  asmBuf.capacity = 16384;
  asmBuf.data = (char*)malloc(asmBuf.capacity);
  if (asmBuf.data == NULL) {
    fprintf(stderr, "codegen: out of memory\n");
    exit(1);
  }
  asmBuf.data[0] = '\0';
  asmBuf.length = 0;
  labelCounter = 0;
  subCounter = 0;
}

void printCodeBuffer(void) {
  if (asmBuf.data != NULL) {
    fputs(asmBuf.data, stdout);
  }
}

void cleanCodeBuffer(void) {
  free(asmBuf.data);
  asmBuf.data = NULL;
  asmBuf.length = 0;
  asmBuf.capacity = 0;
}

int serialize(char* fileName) {
  FILE* f = fopen(fileName, "w");
  if (f == NULL) return IO_ERROR;
  if (asmBuf.data != NULL && asmBuf.length > 0) {
    fwrite(asmBuf.data, 1, asmBuf.length, f);
  }
  fclose(f);
  return IO_SUCCESS;
}

/* =========================================================================
 * Register Allocator (Pool: t0-t4, s1-s7)
 * Reserved registers:
 *   zero (x0)  : constant 0
 *   ra   (x1)  : return address
 *   sp   (x2)  : stack pointer
 *   fp   (s0)  : frame pointer (points to bottom of current activation record)
 *   a0 - a7    : call arguments, function return value (a0), RARS syscalls (a0, a7)
 *   t5         : static link transfer / internal scratch
 *   t6         : large-immediate / offset calculation scratch
 * ========================================================================= */

static const char* regNames[NUM_ALLOC_REGS] = {
  "t0", "t1", "t2", "t3", "t4",
  "s1", "s2", "s3", "s4", "s5", "s6", "s7"
};

static int regUsed[NUM_ALLOC_REGS] = {0};

static const char* regName(int reg) {
  if (reg < 0 || reg >= NUM_ALLOC_REGS) {
    fprintf(stderr, "codegen: invalid register index %d\n", reg);
    exit(1);
  }
  return regNames[reg];
}

int allocReg(void) {
  int i;
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (!regUsed[i]) {
      regUsed[i] = 1;
      return i;
    }
  }
  fprintf(stderr, "codegen: register pool exhausted (all %d registers in use)\n", NUM_ALLOC_REGS);
  exit(1);
}

void freeReg(int reg) {
  if (reg >= 0 && reg < NUM_ALLOC_REGS) {
    regUsed[reg] = 0;
  }
}

int freeRegCount(void) {
  int i, count = 0;
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (!regUsed[i]) count++;
  }
  return count;
}

int getLiveRegMask(void) {
  int i, mask = 0;
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (regUsed[i]) mask |= (1 << i);
  }
  return mask;
}

int saveLiveRegs(int mask) {
  int i, count = 0, offset = 0;
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (mask & (1 << i)) count++;
  }
  if (count == 0) return 0;

  appendAsm("    addi sp, sp, %d\n", -(count * WORD_SIZE));
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (mask & (1 << i)) {
      appendAsm("    sw %s, %d(sp)\n", regNames[i], offset);
      offset += WORD_SIZE;
    }
  }
  return count;
}

void restoreLiveRegs(int mask) {
  int i, count = 0, offset = 0;
  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (mask & (1 << i)) count++;
  }
  if (count == 0) return;

  for (i = 0; i < NUM_ALLOC_REGS; i++) {
    if (mask & (1 << i)) {
      appendAsm("    lw %s, %d(sp)\n", regNames[i], offset);
      offset += WORD_SIZE;
    }
  }
  appendAsm("    addi sp, sp, %d\n", count * WORD_SIZE);
}

void pushRegToStack(int reg) {
  appendAsm("    addi sp, sp, -4\n");
  appendAsm("    sw %s, 0(sp)\n", regName(reg));
  freeReg(reg);
}

int popStackToReg(void) {
  int reg = allocReg();
  appendAsm("    lw %s, 0(sp)\n", regName(reg));
  appendAsm("    addi sp, sp, 4\n");
  return reg;
}

/* =========================================================================
 * Low-level RISC-V Emission Helpers (Safe for Large 32-bit Offsets)
 * ========================================================================= */

static int fitsImm12(int imm) {
  return (imm >= -2048 && imm <= 2047);
}

static void emitAddImmRaw(const char* rd, const char* rs, int imm) {
  if (imm == 0) {
    if (strcmp(rd, rs) != 0)
      appendAsm("    mv %s, %s\n", rd, rs);
  } else if (fitsImm12(imm)) {
    appendAsm("    addi %s, %s, %d\n", rd, rs, imm);
  } else {
    appendAsm("    li t6, %d\n", imm);
    appendAsm("    add %s, %s, t6\n", rd, rs);
  }
}

static void emitLoadWordRaw(const char* rd, const char* base, int byteOffset) {
  if (fitsImm12(byteOffset)) {
    appendAsm("    lw %s, %d(%s)\n", rd, byteOffset, base);
  } else {
    appendAsm("    li t6, %d\n", byteOffset);
    appendAsm("    add t6, %s, t6\n", base);
    appendAsm("    lw %s, 0(t6)\n", rd);
  }
}

static void emitStoreWordRaw(const char* rs, const char* base, int byteOffset) {
  if (fitsImm12(byteOffset)) {
    appendAsm("    sw %s, %d(%s)\n", rs, byteOffset, base);
  } else {
    appendAsm("    li t6, %d\n", byteOffset);
    appendAsm("    add t6, %s, t6\n", base);
    appendAsm("    sw %s, 0(t6)\n", rs);
  }
}

/* Follow static link chain `level` times from fp into `dstRaw` (e.g. "t5" or regName(r)). */
static void emitStaticLinkChain(const char* dstRaw, int level) {
  int i;
  if (level <= 0) {
    appendAsm("    mv %s, fp\n", dstRaw);
    return;
  }
  appendAsm("    lw %s, %d(fp)\n", dstRaw, STATIC_LINK_OFFSET * WORD_SIZE);
  for (i = 1; i < level; i++) {
    appendAsm("    lw %s, %d(%s)\n", dstRaw, STATIC_LINK_OFFSET * WORD_SIZE, dstRaw);
  }
}

/* =========================================================================
 * Labels & Comments
 * ========================================================================= */

int newLabel(void) {
  return ++labelCounter;
}

int nextSubId(void) {
  return ++subCounter;
}

void emitLabel(int labelId) {
  appendAsm("L%d:\n", labelId);
}

void emitSubLabel(const char* prefix, const char* name, int id) {
  appendAsm("\n%s_%s_%d:\n", prefix, name, id);
}

/* =========================================================================
 * Scope & Nesting Level
 * ========================================================================= */

int computeNestedLevel(Scope* scope) {
  int level = 0;
  Scope* tmp = symtab->currentScope;
  while (tmp != scope && tmp != NULL) {
    tmp = tmp->outer;
    level++;
  }
  return level;
}

/* =========================================================================
 * Program, Block, Function, Procedure Framing
 * ========================================================================= */

void genProgramHeader(const char* programName) {
  appendAsm("# Generated RISC-V (RV32IM) assembly for KPL program: %s\n", programName);
  appendAsm("# Target simulator: RARS\n\n");
  appendAsm(".text\n");
  appendAsm(".globl main\n");
  appendAsm("main:\n");
}

void genBlockPrologue(Scope* scope) {
  int frameBytes = scope->frameSize * WORD_SIZE;
  Object* owner = scope->owner;
  int paramCount = 0;
  int i;

  /* Allocate stack frame: sp -= frameBytes */
  emitAddImmRaw("sp", "sp", -frameBytes);

  if (owner->kind == OBJ_PROGRAM) {
    /* Top-level main exits via syscall 10 and has no enclosing scope. */
    appendAsm("    mv fp, sp\n");
    return;
  }

  /* Save dynamic link (old fp), return address (ra), and static link */
  emitStoreWordRaw("fp", "sp", DYNAMIC_LINK_OFFSET * WORD_SIZE);
  emitStoreWordRaw("ra", "sp", RETURN_ADDRESS_OFFSET * WORD_SIZE);
  emitStoreWordRaw("t5", "sp", STATIC_LINK_OFFSET * WORD_SIZE);

  /* Establish frame pointer at base of current activation record */
  appendAsm("    mv fp, sp\n");

  /* Copy incoming arguments into frame parameter slots (offsets 4, 5, ...) */
  if (owner->kind == OBJ_FUNCTION) {
    paramCount = owner->funcAttrs->paramCount;
  } else if (owner->kind == OBJ_PROCEDURE) {
    paramCount = owner->procAttrs->paramCount;
  }

  for (i = 0; i < paramCount; i++) {
    int slotByteOffset = (RESERVED_WORDS + i) * WORD_SIZE;
    if (i < 8) {
      char argReg[8];
      snprintf(argReg, sizeof(argReg), "a%d", i);
      emitStoreWordRaw(argReg, "fp", slotByteOffset);
    } else {
      /* Arguments beyond a0-a7 were pushed by caller right above our frame */
      int callerArgOffset = frameBytes + (i - 8) * WORD_SIZE;
      emitLoadWordRaw("t5", "fp", callerArgOffset);
      emitStoreWordRaw("t5", "fp", slotByteOffset);
    }
  }
}

void genProcEpilogue(int frameSize) {
  int frameBytes = frameSize * WORD_SIZE;
  emitLoadWordRaw("ra", "fp", RETURN_ADDRESS_OFFSET * WORD_SIZE);
  emitLoadWordRaw("fp", "fp", DYNAMIC_LINK_OFFSET * WORD_SIZE);
  emitAddImmRaw("sp", "sp", frameBytes);
  appendAsm("    ret\n");
}

void genFuncEpilogue(int frameSize) {
  int frameBytes = frameSize * WORD_SIZE;
  /* Return value is stored at RETURN_VALUE_OFFSET (0(fp)) */
  emitLoadWordRaw("a0", "fp", RETURN_VALUE_OFFSET * WORD_SIZE);
  emitLoadWordRaw("ra", "fp", RETURN_ADDRESS_OFFSET * WORD_SIZE);
  emitLoadWordRaw("fp", "fp", DYNAMIC_LINK_OFFSET * WORD_SIZE);
  emitAddImmRaw("sp", "sp", frameBytes);
  appendAsm("    ret\n");
}

void genHalt(void) {
  appendAsm("    li a7, 10\n");
  appendAsm("    ecall\n");
}

/* =========================================================================
 * Addressing & Memory Access
 * ========================================================================= */

int genLoadConst(int value) {
  int reg = allocReg();
  appendAsm("    li %s, %d\n", regName(reg), value);
  return reg;
}

static int genAddressAt(int level, int wordOffset) {
  int reg = allocReg();
  int byteOffset = wordOffset * WORD_SIZE;

  if (level == 0) {
    emitAddImmRaw(regName(reg), "fp", byteOffset);
  } else {
    emitStaticLinkChain(regName(reg), level);
    emitAddImmRaw(regName(reg), regName(reg), byteOffset);
  }
  return reg;
}

static int genValueAt(int level, int wordOffset) {
  int reg = allocReg();
  int byteOffset = wordOffset * WORD_SIZE;

  if (level == 0) {
    emitLoadWordRaw(regName(reg), "fp", byteOffset);
  } else {
    emitStaticLinkChain(regName(reg), level);
    emitLoadWordRaw(regName(reg), regName(reg), byteOffset);
  }
  return reg;
}

int genVariableAddress(Object* var) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  return genAddressAt(level, offset);
}

int genVariableValue(Object* var) {
  int level = computeNestedLevel(VARIABLE_SCOPE(var));
  int offset = VARIABLE_OFFSET(var);
  return genValueAt(level, offset);
}

int genParameterAddress(Object* param) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  return genAddressAt(level, offset);
}

int genParameterValue(Object* param) {
  int level = computeNestedLevel(PARAMETER_SCOPE(param));
  int offset = PARAMETER_OFFSET(param);
  return genValueAt(level, offset);
}

int genReturnValueAddress(Object* func) {
  int level = computeNestedLevel(FUNCTION_SCOPE(func));
  return genAddressAt(level, RETURN_VALUE_OFFSET);
}

int genLoadIndirect(int addrReg) {
  appendAsm("    lw %s, 0(%s)\n", regName(addrReg), regName(addrReg));
  return addrReg;
}

int genLoadFromAddr(int addrReg) {
  int dstReg = allocReg();
  appendAsm("    lw %s, 0(%s)\n", regName(dstReg), regName(addrReg));
  return dstReg;
}

void genStoreIndirect(int addrReg, int valReg) {
  appendAsm("    sw %s, 0(%s)\n", regName(valReg), regName(addrReg));
}

static void emitStoreAt(int level, int wordOffset, int valReg) {
  int byteOffset = wordOffset * WORD_SIZE;
  if (level == 0) {
    emitStoreWordRaw(regName(valReg), "fp", byteOffset);
  } else {
    emitStaticLinkChain("t5", level);
    emitStoreWordRaw(regName(valReg), "t5", byteOffset);
  }
}

void genStoreToObject(Object* obj, int valReg) {
  switch (obj->kind) {
  case OBJ_VARIABLE:
    emitStoreAt(computeNestedLevel(VARIABLE_SCOPE(obj)), VARIABLE_OFFSET(obj), valReg);
    break;
  case OBJ_PARAMETER: {
    int level = computeNestedLevel(PARAMETER_SCOPE(obj));
    int byteOffset = PARAMETER_OFFSET(obj) * WORD_SIZE;
    if (obj->paramAttrs->kind == PARAM_VALUE) {
      emitStoreAt(level, PARAMETER_OFFSET(obj), valReg);
    } else {
      if (level == 0) {
        emitLoadWordRaw("t5", "fp", byteOffset);
      } else {
        emitStaticLinkChain("t5", level);
        emitLoadWordRaw("t5", "t5", byteOffset);
      }
      appendAsm("    sw %s, 0(t5)\n", regName(valReg));
    }
    break;
  }
  case OBJ_FUNCTION:
    emitStoreAt(computeNestedLevel(FUNCTION_SCOPE(obj)), RETURN_VALUE_OFFSET, valReg);
    break;
  default:
    fprintf(stderr, "codegen: invalid store target object kind %d\n", obj->kind);
    exit(1);
  }
}

/* Check if positive integer n is a power of two; returns shift amount or -1. */
static int powerOfTwoShift(int n) {
  int shift = 0;
  if (n <= 0 || (n & (n - 1)) != 0) return -1;
  while ((n & 1) == 0) {
    n >>= 1;
    shift++;
  }
  return shift;
}

void genArrayIndexStep(int baseAddrReg, int indexReg, int elementWordSize) {
  int elemBytes = elementWordSize * WORD_SIZE;
  int shift = powerOfTwoShift(elemBytes);

  if (shift > 0) {
    appendAsm("    slli %s, %s, %d\n", regName(indexReg), regName(indexReg), shift);
  } else if (elemBytes != 1) {
    appendAsm("    li t6, %d\n", elemBytes);
    appendAsm("    mul %s, %s, t6\n", regName(indexReg), regName(indexReg));
  }
  appendAsm("    add %s, %s, %s\n", regName(baseAddrReg), regName(baseAddrReg), regName(indexReg));
}

/* =========================================================================
 * Register-to-Register ALU Operations
 * ========================================================================= */

void genAdd(int dstReg, int srcReg) {
  appendAsm("    add %s, %s, %s\n", regName(dstReg), regName(dstReg), regName(srcReg));
}

void genSub(int dstReg, int srcReg) {
  appendAsm("    sub %s, %s, %s\n", regName(dstReg), regName(dstReg), regName(srcReg));
}

void genMul(int dstReg, int srcReg) {
  appendAsm("    mul %s, %s, %s\n", regName(dstReg), regName(dstReg), regName(srcReg));
}

void genDiv(int dstReg, int srcReg) {
  appendAsm("    div %s, %s, %s\n", regName(dstReg), regName(dstReg), regName(srcReg));
}

void genNeg(int reg) {
  appendAsm("    neg %s, %s\n", regName(reg), regName(reg));
}

void genAddImmToReg(int reg, int imm) {
  emitAddImmRaw(regName(reg), regName(reg), imm);
}

/* =========================================================================
 * Control Flow (Direct RISC-V Branches & Jumps)
 * ========================================================================= */

void genJump(int labelId) {
  appendAsm("    j L%d\n", labelId);
}

void genBranchOnFalse(TokenType cmpOp, int r1, int r2, int falseLabelId) {
  const char* op = NULL;
  switch (cmpOp) {
  case SB_EQ:  op = "bne"; break;
  case SB_NEQ: op = "beq"; break;
  case SB_LT:  op = "bge"; break;
  case SB_LE:  op = "bgt"; break;
  case SB_GT:  op = "ble"; break;
  case SB_GE:  op = "blt"; break;
  default:
    fprintf(stderr, "codegen: unknown comparator token %d\n", cmpOp);
    exit(1);
  }
  appendAsm("    %s %s, %s, L%d\n", op, regName(r1), regName(r2), falseLabelId);
}

void genBranchGreater(int r1, int r2, int targetLabelId) {
  appendAsm("    bgt %s, %s, L%d\n", regName(r1), regName(r2), targetLabelId);
}

/* =========================================================================
 * Subroutine Calls & Predefined RARS I/O Syscalls
 * ========================================================================= */

int isPredefinedFunction(Object* func) {
  return (func == readiFunction || func == readcFunction);
}

int isPredefinedProcedure(Object* proc) {
  return (proc == writeiProcedure || proc == writecProcedure || proc == writelnProcedure);
}

void genPredefinedProcedureCall(Object* proc, int* argRegs, int argCount) {
  if (proc == writeiProcedure) {
    if (argCount >= 1) {
      appendAsm("    mv a0, %s\n", regName(argRegs[0]));
      freeReg(argRegs[0]);
    }
    appendAsm("    li a7, 1\n");
    appendAsm("    ecall\n");
  } else if (proc == writecProcedure) {
    if (argCount >= 1) {
      appendAsm("    mv a0, %s\n", regName(argRegs[0]));
      freeReg(argRegs[0]);
    }
    appendAsm("    li a7, 11\n");
    appendAsm("    ecall\n");
  } else if (proc == writelnProcedure) {
    appendAsm("    li a0, 10\n");
    appendAsm("    li a7, 11\n");
    appendAsm("    ecall\n");
  }
}

int genPredefinedFunctionCall(Object* func) {
  int dstReg = allocReg();
  if (func == readiFunction) {
    appendAsm("    li a7, 5\n");
    appendAsm("    ecall\n");
    appendAsm("    mv %s, a0\n", regName(dstReg));
  } else if (func == readcFunction) {
    appendAsm("    li a7, 12\n");
    appendAsm("    ecall\n");
    appendAsm("    mv %s, a0\n", regName(dstReg));
  }
  return dstReg;
}

static void emitUserCallCore(const char* prefix, const char* name, int subId,
                             int staticLevel, int* argRegs, int argCount) {
  int i;
  int extraArgs = (argCount > 8) ? (argCount - 8) : 0;
  int liveMask;
  int savedCount;
  int spilledCount = 0;
  int spillRank[64];

  /* 1. Count any spilled args (argRegs[i] == REG_NONE) and release in-reg args. */
  for (i = 0; i < argCount; i++) {
    if (argRegs[i] == REG_NONE) {
      spillRank[i] = spilledCount++;
    } else {
      spillRank[i] = -1;
      freeReg(argRegs[i]);
    }
  }

  /* 2. Save any remaining live caller registers (from enclosing expressions or FOR loops). */
  liveMask = getLiveRegMask();
  savedCount = saveLiveRegs(liveMask);

  /*
   * Spilled args were pushed in increasing index order before saveLiveRegs.
   * With `savedCount` saved regs and `extraArgs` pushed below them,
   * spilled arg with rank `r` (0 = earliest pushed) sits at:
   *   offset = (extraArgs + savedCount + (spilledCount - 1 - r)) * WORD_SIZE from sp.
   */

  /* 3. Push arguments beyond a0-a7 onto the stack (if any). */
  if (extraArgs > 0) {
    emitAddImmRaw("sp", "sp", -(extraArgs * WORD_SIZE));
    for (i = 8; i < argCount; i++) {
      if (argRegs[i] == REG_NONE) {
        int srcOff = (extraArgs + savedCount + (spilledCount - 1 - spillRank[i])) * WORD_SIZE;
        emitLoadWordRaw("t5", "sp", srcOff);
        emitStoreWordRaw("t5", "sp", (i - 8) * WORD_SIZE);
      } else {
        emitStoreWordRaw(regName(argRegs[i]), "sp", (i - 8) * WORD_SIZE);
      }
    }
  }

  /* 4. Move up to 8 arguments into a0..a7 (pool regs never overlap with a0..a7). */
  for (i = 0; i < argCount && i < 8; i++) {
    if (argRegs[i] == REG_NONE) {
      char dstReg[8];
      int srcOff = (extraArgs + savedCount + (spilledCount - 1 - spillRank[i])) * WORD_SIZE;
      snprintf(dstReg, sizeof(dstReg), "a%d", i);
      emitLoadWordRaw(dstReg, "sp", srcOff);
    } else {
      appendAsm("    mv a%d, %s\n", i, regName(argRegs[i]));
    }
  }

  /* 5. Compute static link into t5 and invoke callee. */
  emitStaticLinkChain("t5", staticLevel);
  appendAsm("    jal %s_%s_%d\n", prefix, name, subId);

  /* 6. Pop extra stack arguments, restore caller's live registers, and pop spilled args. */
  if (extraArgs > 0) {
    emitAddImmRaw("sp", "sp", extraArgs * WORD_SIZE);
  }
  restoreLiveRegs(liveMask);
  if (spilledCount > 0) {
    emitAddImmRaw("sp", "sp", spilledCount * WORD_SIZE);
  }
}

void genUserProcedureCall(Object* proc, int* argRegs, int argCount) {
  int level = computeNestedLevel(proc->procAttrs->scope->outer);
  emitUserCallCore("proc", proc->name, proc->procAttrs->codeAddress,
                   level, argRegs, argCount);
}

int genUserFunctionCall(Object* func, int* argRegs, int argCount) {
  int level = computeNestedLevel(func->funcAttrs->scope->outer);
  int resReg;
  emitUserCallCore("func", func->name, func->funcAttrs->codeAddress,
                   level, argRegs, argCount);
  resReg = allocReg();
  appendAsm("    mv %s, a0\n", regName(resReg));
  return resReg;
}

/* =========================================================================
 * V1 (-O1): Expression, Immediate, Strength-Reduction & Zero-Register Opts
 * ========================================================================= */

ExprVal makeConstExpr(int value) {
  ExprVal v;
  if (optLevel == 0) {
    v.isConst = 0;
    v.constVal = 0;
    v.reg = genLoadConst(value);
    return v;
  }
  v.isConst = 1;
  v.constVal = value;
  v.reg = REG_NONE;
  return v;
}

ExprVal makeRegExpr(int reg) {
  ExprVal v;
  v.isConst = 0;
  v.constVal = 0;
  v.reg = reg;
  return v;
}

int materializeExpr(ExprVal* v) {
  if (v->isConst) {
    v->reg = genLoadConst(v->constVal);
    v->isConst = 0;
  }
  return v->reg;
}

void releaseExpr(ExprVal* v) {
  if (!v->isConst && v->reg != REG_NONE) {
    freeReg(v->reg);
    v->reg = REG_NONE;
  }
}

ExprVal genNegExpr(ExprVal v) {
  if (optLevel >= 1 && v.isConst) {
    v.constVal = -v.constVal;
    return v;
  }
  materializeExpr(&v);
  genNeg(v.reg);
  return v;
}

ExprVal genBinaryExpr(TokenType op, ExprVal lhs, ExprVal rhs) {
  if (optLevel >= 1) {
    /* 1. Constant folding when both operands are compile-time constants */
    if (lhs.isConst && rhs.isConst) {
      int a = lhs.constVal;
      int b = rhs.constVal;
      if (op == SB_PLUS)  return makeConstExpr(a + b);
      if (op == SB_MINUS) return makeConstExpr(a - b);
      if (op == SB_TIMES) return makeConstExpr(a * b);
      if (op == SB_SLASH && b != 0 && !(a == (-2147483647 - 1) && b == -1)) {
        return makeConstExpr(a / b);
      }
    }

    /* 2. Right operand is a compile-time constant */
    if (!lhs.isConst && rhs.isConst) {
      int c = rhs.constVal;
      if (op == SB_PLUS) {
        if (c == 0) return lhs;
        if (fitsImm12(c)) {
          appendAsm("    addi %s, %s, %d\n", regName(lhs.reg), regName(lhs.reg), c);
          return lhs;
        }
      } else if (op == SB_MINUS) {
        if (c == 0) return lhs;
        if (fitsImm12(-c)) {
          appendAsm("    addi %s, %s, %d\n", regName(lhs.reg), regName(lhs.reg), -c);
          return lhs;
        }
      } else if (op == SB_TIMES) {
        int shift = powerOfTwoShift(c);
        if (c == 1) return lhs;
        if (c == 0) {
          freeReg(lhs.reg);
          return makeConstExpr(0);
        }
        if (c == -1) {
          genNeg(lhs.reg);
          return lhs;
        }
        if (shift > 0) {
          appendAsm("    slli %s, %s, %d\n", regName(lhs.reg), regName(lhs.reg), shift);
          return lhs;
        }
      } else if (op == SB_SLASH) {
        if (c == 1) return lhs;
        if (c == -1) {
          genNeg(lhs.reg);
          return lhs;
        }
      }
    }

    /* 3. Left operand is a compile-time constant */
    if (lhs.isConst && !rhs.isConst) {
      int c = lhs.constVal;
      if (op == SB_PLUS) {
        if (c == 0) return rhs;
        if (fitsImm12(c)) {
          appendAsm("    addi %s, %s, %d\n", regName(rhs.reg), regName(rhs.reg), c);
          return rhs;
        }
      } else if (op == SB_TIMES) {
        int shift = powerOfTwoShift(c);
        if (c == 1) return rhs;
        if (c == 0) {
          freeReg(rhs.reg);
          return makeConstExpr(0);
        }
        if (c == -1) {
          genNeg(rhs.reg);
          return rhs;
        }
        if (shift > 0) {
          appendAsm("    slli %s, %s, %d\n", regName(rhs.reg), regName(rhs.reg), shift);
          return rhs;
        }
      } else if (op == SB_MINUS) {
        if (c == 0) {
          genNeg(rhs.reg);
          return rhs;
        }
      }
    }
  }

  /* Fallback: materialize both operands into registers */
  {
    int r1 = materializeExpr(&lhs);
    int r2 = materializeExpr(&rhs);
    switch (op) {
    case SB_PLUS:  genAdd(r1, r2); break;
    case SB_MINUS: genSub(r1, r2); break;
    case SB_TIMES: genMul(r1, r2); break;
    case SB_SLASH: genDiv(r1, r2); break;
    default:
      fprintf(stderr, "codegen: unknown binary op %d\n", op);
      exit(1);
    }
    freeReg(r2);
    return makeRegExpr(r1);
  }
}

static const char* falseBranchMnemonic(TokenType cmpOp) {
  switch (cmpOp) {
  case SB_EQ:  return "bne";
  case SB_NEQ: return "beq";
  case SB_LT:  return "bge";
  case SB_LE:  return "bgt";
  case SB_GT:  return "ble";
  case SB_GE:  return "blt";
  default:
    fprintf(stderr, "codegen: unknown comparator token %d\n", cmpOp);
    exit(1);
  }
}

void genBranchOnFalseExpr(TokenType cmpOp, ExprVal lhs, ExprVal rhs, int falseLabelId) {
  if (optLevel >= 1) {
    if (lhs.isConst && rhs.isConst) {
      int a = lhs.constVal;
      int b = rhs.constVal;
      int cond = 0;
      switch (cmpOp) {
      case SB_EQ:  cond = (a == b); break;
      case SB_NEQ: cond = (a != b); break;
      case SB_LT:  cond = (a < b);  break;
      case SB_LE:  cond = (a <= b); break;
      case SB_GT:  cond = (a > b);  break;
      case SB_GE:  cond = (a >= b); break;
      default: break;
      }
      if (!cond) genJump(falseLabelId);
      return;
    }
    if (!lhs.isConst && rhs.isConst && rhs.constVal == 0) {
      appendAsm("    %s %s, zero, L%d\n", falseBranchMnemonic(cmpOp), regName(lhs.reg), falseLabelId);
      freeReg(lhs.reg);
      return;
    }
    if (lhs.isConst && lhs.constVal == 0 && !rhs.isConst) {
      appendAsm("    %s zero, %s, L%d\n", falseBranchMnemonic(cmpOp), regName(rhs.reg), falseLabelId);
      freeReg(rhs.reg);
      return;
    }
  }

  {
    int r1 = materializeExpr(&lhs);
    int r2 = materializeExpr(&rhs);
    genBranchOnFalse(cmpOp, r1, r2, falseLabelId);
    freeReg(r1);
    freeReg(r2);
  }
}

void genBranchGreaterExpr(ExprVal lhs, ExprVal rhs, int targetLabelId) {
  if (optLevel >= 1) {
    if (lhs.isConst && rhs.isConst) {
      if (lhs.constVal > rhs.constVal) genJump(targetLabelId);
      return;
    }
    if (!lhs.isConst && rhs.isConst && rhs.constVal == 0) {
      appendAsm("    bgt %s, zero, L%d\n", regName(lhs.reg), targetLabelId);
      freeReg(lhs.reg);
      return;
    }
    if (lhs.isConst && lhs.constVal == 0 && !rhs.isConst) {
      appendAsm("    bgt zero, %s, L%d\n", regName(rhs.reg), targetLabelId);
      freeReg(rhs.reg);
      return;
    }
  }

  {
    int r1 = materializeExpr(&lhs);
    int r2 = materializeExpr(&rhs);
    genBranchGreater(r1, r2, targetLabelId);
    freeReg(r1);
    freeReg(r2);
  }
}

void genStoreIndirectExpr(int addrReg, ExprVal val) {
  if (optLevel >= 1 && val.isConst && val.constVal == 0) {
    appendAsm("    sw zero, 0(%s)\n", regName(addrReg));
    return;
  }
  {
    int r = materializeExpr(&val);
    genStoreIndirect(addrReg, r);
    freeReg(r);
  }
}

static void emitStoreRawAt(int level, int wordOffset, const char* valRegName) {
  int byteOffset = wordOffset * WORD_SIZE;
  if (level == 0) {
    emitStoreWordRaw(valRegName, "fp", byteOffset);
  } else {
    emitStaticLinkChain("t5", level);
    emitStoreWordRaw(valRegName, "t5", byteOffset);
  }
}

void genStoreToObjectExpr(Object* obj, ExprVal val) {
  if (optLevel >= 1 && val.isConst && val.constVal == 0) {
    switch (obj->kind) {
    case OBJ_VARIABLE:
      emitStoreRawAt(computeNestedLevel(VARIABLE_SCOPE(obj)), VARIABLE_OFFSET(obj), "zero");
      return;
    case OBJ_PARAMETER: {
      int level = computeNestedLevel(PARAMETER_SCOPE(obj));
      int byteOffset = PARAMETER_OFFSET(obj) * WORD_SIZE;
      if (obj->paramAttrs->kind == PARAM_VALUE) {
        emitStoreRawAt(level, PARAMETER_OFFSET(obj), "zero");
      } else {
        if (level == 0) {
          emitLoadWordRaw("t5", "fp", byteOffset);
        } else {
          emitStaticLinkChain("t5", level);
          emitLoadWordRaw("t5", "t5", byteOffset);
        }
        appendAsm("    sw zero, 0(t5)\n");
      }
      return;
    }
    case OBJ_FUNCTION:
      emitStoreRawAt(computeNestedLevel(FUNCTION_SCOPE(obj)), RETURN_VALUE_OFFSET, "zero");
      return;
    default:
      break;
    }
  }
  {
    int r = materializeExpr(&val);
    genStoreToObject(obj, r);
    freeReg(r);
  }
}

void genArrayIndexStepExpr(int baseAddrReg, ExprVal idx, int elementWordSize) {
  if (optLevel >= 1 && idx.isConst) {
    int byteOff = idx.constVal * elementWordSize * WORD_SIZE;
    emitAddImmRaw(regName(baseAddrReg), regName(baseAddrReg), byteOff);
    return;
  }
  {
    int idxReg = materializeExpr(&idx);
    genArrayIndexStep(baseAddrReg, idxReg, elementWordSize);
    freeReg(idxReg);
  }
}

void genPredefinedProcedureCallExpr(Object* proc, ExprVal* args, int argCount) {
  if (optLevel >= 1 && argCount >= 1 && args[0].isConst) {
    if (proc == writeiProcedure) {
      appendAsm("    li a0, %d\n", args[0].constVal);
      appendAsm("    li a7, 1\n");
      appendAsm("    ecall\n");
      return;
    } else if (proc == writecProcedure) {
      appendAsm("    li a0, %d\n", args[0].constVal);
      appendAsm("    li a7, 11\n");
      appendAsm("    ecall\n");
      return;
    }
  }
  {
    int argRegs[8];
    int i;
    for (i = 0; i < argCount && i < 8; i++) {
      argRegs[i] = materializeExpr(&args[i]);
    }
    genPredefinedProcedureCall(proc, argRegs, argCount);
  }
}

static void emitUserCallCoreExpr(const char* prefix, const char* name, int subId,
                                 int staticLevel, ExprVal* args, int argCount) {
  int i;
  int extraArgs = (argCount > 8) ? (argCount - 8) : 0;
  int liveMask;
  int savedCount;
  int spilledCount = 0;
  int spillRank[64];

  /* 1. Count spilled args and release in-reg args. */
  for (i = 0; i < argCount; i++) {
    if (!args[i].isConst && args[i].reg == REG_NONE) {
      spillRank[i] = spilledCount++;
    } else {
      spillRank[i] = -1;
      if (!args[i].isConst) {
        freeReg(args[i].reg);
      }
    }
  }

  /* 2. Save remaining live caller registers. */
  liveMask = getLiveRegMask();
  savedCount = saveLiveRegs(liveMask);

  /* 3. Push arguments beyond a0-a7 onto the stack (if any). */
  if (extraArgs > 0) {
    emitAddImmRaw("sp", "sp", -(extraArgs * WORD_SIZE));
    for (i = 8; i < argCount; i++) {
      if (args[i].isConst) {
        if (args[i].constVal == 0) {
          emitStoreWordRaw("zero", "sp", (i - 8) * WORD_SIZE);
        } else {
          appendAsm("    li t5, %d\n", args[i].constVal);
          emitStoreWordRaw("t5", "sp", (i - 8) * WORD_SIZE);
        }
      } else if (args[i].reg == REG_NONE) {
        int srcOff = (extraArgs + savedCount + (spilledCount - 1 - spillRank[i])) * WORD_SIZE;
        emitLoadWordRaw("t5", "sp", srcOff);
        emitStoreWordRaw("t5", "sp", (i - 8) * WORD_SIZE);
      } else {
        emitStoreWordRaw(regName(args[i].reg), "sp", (i - 8) * WORD_SIZE);
      }
    }
  }

  /* 4. Load up to 8 arguments into a0..a7. */
  for (i = 0; i < argCount && i < 8; i++) {
    if (args[i].isConst) {
      appendAsm("    li a%d, %d\n", i, args[i].constVal);
    } else if (args[i].reg == REG_NONE) {
      char dstReg[8];
      int srcOff = (extraArgs + savedCount + (spilledCount - 1 - spillRank[i])) * WORD_SIZE;
      snprintf(dstReg, sizeof(dstReg), "a%d", i);
      emitLoadWordRaw(dstReg, "sp", srcOff);
    } else {
      appendAsm("    mv a%d, %s\n", i, regName(args[i].reg));
    }
  }

  /* 5. Compute static link into t5 and invoke callee. */
  emitStaticLinkChain("t5", staticLevel);
  appendAsm("    jal %s_%s_%d\n", prefix, name, subId);

  /* 6. Pop extra stack arguments, restore live registers, pop spilled args. */
  if (extraArgs > 0) {
    emitAddImmRaw("sp", "sp", extraArgs * WORD_SIZE);
  }
  restoreLiveRegs(liveMask);
  if (spilledCount > 0) {
    emitAddImmRaw("sp", "sp", spilledCount * WORD_SIZE);
  }
}

void genUserProcedureCallExpr(Object* proc, ExprVal* args, int argCount) {
  int level = computeNestedLevel(proc->procAttrs->scope->outer);
  emitUserCallCoreExpr("proc", proc->name, proc->procAttrs->codeAddress,
                       level, args, argCount);
}

int genUserFunctionCallExpr(Object* func, ExprVal* args, int argCount) {
  int level = computeNestedLevel(func->funcAttrs->scope->outer);
  int resReg;
  emitUserCallCoreExpr("func", func->name, func->funcAttrs->codeAddress,
                       level, args, argCount);
  resReg = allocReg();
  appendAsm("    mv %s, a0\n", regName(resReg));
  return resReg;
}
