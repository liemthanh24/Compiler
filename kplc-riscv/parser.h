/*
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0 (Updated for direct RISC-V RV32IM code generation)
 */
#ifndef __PARSER_H__
#define __PARSER_H__
#include "token.h"
#include "symtab.h"

void scan(void);
void eat(TokenType tokenType);

void compileProgram(void);
void compileBlock(void);
void compileConstDecls(void);
void compileTypeDecls(void);
void compileVarDecls(void);
void compileSubDecls(void);
void compileFuncDecl(void);
void compileProcDecl(void);
ConstantValue* compileUnsignedConstant(void);
ConstantValue* compileConstant(void);
ConstantValue* compileConstant2(void);
Type* compileType(void);
Type* compileBasicType(void);
void compileParams(void);
void compileParam(void);
void compileStatements(void);
void compileStatement(void);
Type* compileLValue(int* outAddrReg);
void compileAssignSt(void);
void compileCallSt(void);
void compileGroupSt(void);
void compileIfSt(void);
void compileWhileSt(void);
void compileForSt(void);
void compileArgument(Object* param, int* outReg);
void compileArguments(ObjectNode* paramList, int* argRegs, int* argCount);
void compileCondition(int falseLabel);
Type* compileExpression(int* outReg);
Type* compileExpression2(int* outReg);
Type* compileExpression3(Type* argType1, int* reg1);
Type* compileTerm(int* outReg);
Type* compileTerm2(Type* argType1, int* reg1);
Type* compileFactor(int* outReg);
Type* compileIndexes(Type* arrayType, int* baseAddrReg);

int compile(char *fileName);

#endif
