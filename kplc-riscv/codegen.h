/*
 * Direct RISC-V (RV32IM) Code Generator for KPL (target: RARS simulator).
 * All expression evaluation, addressing, and control flow are generated
 * directly using RISC-V registers (no intermediate stack-machine code).
 */

#ifndef __CODEGEN_H__
#define __CODEGEN_H__

#include "symtab.h"
#include "token.h"

#define RESERVED_WORDS 4
#define WORD_SIZE 4

#define RETURN_VALUE_OFFSET   0
#define DYNAMIC_LINK_OFFSET   1
#define RETURN_ADDRESS_OFFSET 2
#define STATIC_LINK_OFFSET    3

#define PROCEDURE_PARAM_COUNT(proc) (proc->procAttrs->paramCount)
#define PROCEDURE_SCOPE(proc)       (proc->procAttrs->scope)
#define PROCEDURE_FRAME_SIZE(proc)  (proc->procAttrs->scope->frameSize)

#define FUNCTION_PARAM_COUNT(func)  (func->funcAttrs->paramCount)
#define FUNCTION_SCOPE(func)        (func->funcAttrs->scope)
#define FUNCTION_FRAME_SIZE(func)   (func->funcAttrs->scope->frameSize)

#define PROGRAM_SCOPE(prog)         (prog->progAttrs->scope)
#define PROGRAM_FRAME_SIZE(prog)    (prog->progAttrs->scope->frameSize)

#define VARIABLE_OFFSET(var)        (var->varAttrs->localOffset)
#define VARIABLE_SCOPE(var)         (var->varAttrs->scope)

#define PARAMETER_OFFSET(param)     (param->paramAttrs->localOffset)
#define PARAMETER_SCOPE(param)      (param->paramAttrs->scope)

/* Allocatable register pool: t0-t4, s1-s7 (12 registers, indices 0..11). */
#define NUM_ALLOC_REGS 12
#define REG_NONE (-1)

/* Optimization level: 0 = V0 (baseline), 1 = V1 (expr/imm/zero opts) */
extern int optLevel;

/* Expression value descriptor (either compile-time constant or allocated register). */
typedef struct {
  int isConst;
  int constVal;
  int reg;
} ExprVal;

ExprVal makeConstExpr(int value);
ExprVal makeRegExpr(int reg);
int materializeExpr(ExprVal* v);
void releaseExpr(ExprVal* v);

/* Scope & nesting helper */
int computeNestedLevel(Scope* scope);

/* Register allocation & spilling */
int allocReg(void);
void freeReg(int reg);
int freeRegCount(void);
int getLiveRegMask(void);
int saveLiveRegs(int mask);
void restoreLiveRegs(int mask);
void pushRegToStack(int reg);
int popStackToReg(void);

/* Label & subroutine ID management */
int newLabel(void);
int nextSubId(void);
void emitLabel(int labelId);
void emitSubLabel(const char* prefix, const char* name, int id);

/* Program, block, function, procedure framing */
void genProgramHeader(const char* programName);
void genBlockPrologue(Scope* scope);
void genProcEpilogue(int frameSize);
void genFuncEpilogue(int frameSize);
void genHalt(void);

/* Addressing & memory access (directly into/from registers) */
int genLoadConst(int value);
int genVariableAddress(Object* var);
int genVariableValue(Object* var);
int genParameterAddress(Object* param);
int genParameterValue(Object* param);
int genReturnValueAddress(Object* func);
int genLoadIndirect(int addrReg);
int genLoadFromAddr(int addrReg);
void genStoreIndirect(int addrReg, int valReg);
void genStoreToObject(Object* obj, int valReg);
void genArrayIndexStep(int baseAddrReg, int indexReg, int elementWordSize);

/* Register-to-register ALU operations (result stored in r1, r2 freed by caller or helper) */
void genAdd(int dstReg, int srcReg);
void genSub(int dstReg, int srcReg);
void genMul(int dstReg, int srcReg);
void genDiv(int dstReg, int srcReg);
void genNeg(int reg);
void genAddImmToReg(int reg, int imm);

/* Control flow (direct RISC-V branches and jumps) */
void genJump(int labelId);
void genBranchOnFalse(TokenType cmpOp, int r1, int r2, int falseLabelId);
void genBranchGreater(int r1, int r2, int targetLabelId);

/* Subroutine calls (user-defined & predefined RARS syscalls) */
int isPredefinedProcedure(Object* proc);
int isPredefinedFunction(Object* func);
void genPredefinedProcedureCall(Object* proc, int* argRegs, int argCount);
int genPredefinedFunctionCall(Object* func);
void genUserProcedureCall(Object* proc, int* argRegs, int argCount);
int genUserFunctionCall(Object* func, int* argRegs, int argCount);

/* V1 expression/branch/store/index helpers (respect optLevel) */
ExprVal genNegExpr(ExprVal v);
ExprVal genBinaryExpr(TokenType op, ExprVal lhs, ExprVal rhs);
void genBranchOnFalseExpr(TokenType cmpOp, ExprVal lhs, ExprVal rhs, int falseLabelId);
void genBranchGreaterExpr(ExprVal lhs, ExprVal rhs, int targetLabelId);
void genStoreIndirectExpr(int addrReg, ExprVal val);
void genStoreToObjectExpr(Object* obj, ExprVal val);
void genArrayIndexStepExpr(int baseAddrReg, ExprVal idx, int elementWordSize);
void genPredefinedProcedureCallExpr(Object* proc, ExprVal* args, int argCount);
void genUserProcedureCallExpr(Object* proc, ExprVal* args, int argCount);
int genUserFunctionCallExpr(Object* func, ExprVal* args, int argCount);

/* Assembly text buffer lifecycle */
void initCodeBuffer(void);
void printCodeBuffer(void);
void cleanCodeBuffer(void);
int serialize(char* fileName);

#endif
