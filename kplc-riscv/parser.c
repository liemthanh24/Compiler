/*
 * @copyright (c) 2008, Hedspi, Hanoi University of Technology
 * @author Huu-Duc Nguyen
 * @version 1.0
 *
 * Modified for direct register-based RISC-V (RV32IM) code generation (RARS).
 * Lexical analysis, syntax analysis, and semantic checks remain unchanged;
 * only the code generation calls have been replaced with direct RISC-V emitters.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "reader.h"
#include "scanner.h"
#include "parser.h"
#include "semantics.h"
#include "error.h"
#include "debug.h"
#include "codegen.h"

#define MAX_CALL_ARGS 64

Token *currentToken;
Token *lookAhead;

extern Type* intType;
extern Type* charType;
extern SymTab* symtab;

void scan(void) {
  Token* tmp = currentToken;
  currentToken = lookAhead;
  lookAhead = getValidToken();
  free(tmp);
}

void eat(TokenType tokenType) {
  if (lookAhead->tokenType == tokenType) {
    scan();
  } else missingToken(tokenType, lookAhead->lineNo, lookAhead->colNo);
}

void compileProgram(void) {
  Object* program;

  eat(KW_PROGRAM);
  eat(TK_IDENT);

  program = createProgramObject(currentToken->string);
  program->progAttrs->codeAddress = 0;
  enterBlock(program->progAttrs->scope);

  genProgramHeader(program->name);

  eat(SB_SEMICOLON);

  compileBlock();
  eat(SB_PERIOD);

  genHalt();

  exitBlock();
}

void compileConstDecls(void) {
  Object* constObj;
  ConstantValue* constValue;

  if (lookAhead->tokenType == KW_CONST) {
    eat(KW_CONST);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      constObj = createConstantObject(currentToken->string);
      declareObject(constObj);

      eat(SB_EQ);
      constValue = compileConstant();
      constObj->constAttrs->value = constValue;

      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  }
}

void compileTypeDecls(void) {
  Object* typeObj;
  Type* actualType;

  if (lookAhead->tokenType == KW_TYPE) {
    eat(KW_TYPE);
    do {
      eat(TK_IDENT);

      checkFreshIdent(currentToken->string);
      typeObj = createTypeObject(currentToken->string);
      declareObject(typeObj);

      eat(SB_EQ);
      actualType = compileType();
      typeObj->typeAttrs->actualType = actualType;

      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  }
}

void compileVarDecls(void) {
  Object* varObj;
  Type* varType;

  if (lookAhead->tokenType == KW_VAR) {
    eat(KW_VAR);
    do {
      eat(TK_IDENT);
      checkFreshIdent(currentToken->string);
      varObj = createVariableObject(currentToken->string);
      eat(SB_COLON);
      varType = compileType();
      varObj->varAttrs->type = varType;
      declareObject(varObj);
      eat(SB_SEMICOLON);
    } while (lookAhead->tokenType == TK_IDENT);
  }
}

void compileBlock(void) {
  compileConstDecls();
  compileTypeDecls();
  compileVarDecls();

  if (lookAhead->tokenType == KW_FUNCTION || lookAhead->tokenType == KW_PROCEDURE) {
    int bodyLabel = newLabel();
    genJump(bodyLabel);
    compileSubDecls();
    emitLabel(bodyLabel);
  }

  genBlockPrologue(symtab->currentScope);

  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
}

void compileSubDecls(void) {
  while ((lookAhead->tokenType == KW_FUNCTION) || (lookAhead->tokenType == KW_PROCEDURE)) {
    if (lookAhead->tokenType == KW_FUNCTION)
      compileFuncDecl();
    else compileProcDecl();
  }
}

void compileFuncDecl(void) {
  Object* funcObj;
  Type* returnType;
  int subId;

  eat(KW_FUNCTION);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  funcObj = createFunctionObject(currentToken->string);
  subId = nextSubId();
  funcObj->funcAttrs->codeAddress = subId;
  declareObject(funcObj);

  enterBlock(funcObj->funcAttrs->scope);

  compileParams();

  eat(SB_COLON);
  returnType = compileBasicType();
  funcObj->funcAttrs->returnType = returnType;

  eat(SB_SEMICOLON);

  emitSubLabel("func", funcObj->name, subId);
  compileBlock();

  genFuncEpilogue(symtab->currentScope->frameSize);
  eat(SB_SEMICOLON);

  exitBlock();
}

void compileProcDecl(void) {
  Object* procObj;
  int subId;

  eat(KW_PROCEDURE);
  eat(TK_IDENT);

  checkFreshIdent(currentToken->string);
  procObj = createProcedureObject(currentToken->string);
  subId = nextSubId();
  procObj->procAttrs->codeAddress = subId;
  declareObject(procObj);

  enterBlock(procObj->procAttrs->scope);

  compileParams();

  eat(SB_SEMICOLON);

  emitSubLabel("proc", procObj->name, subId);
  compileBlock();

  genProcEpilogue(symtab->currentScope->frameSize);
  eat(SB_SEMICOLON);

  exitBlock();
}

ConstantValue* compileUnsignedConstant(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredConstant(currentToken->string);
    constValue = duplicateConstantValue(obj->constAttrs->value);
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

ConstantValue* compileConstant(void) {
  ConstantValue* constValue;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    constValue = compileConstant2();
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    constValue = compileConstant2();
    constValue->intValue = - constValue->intValue;
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    constValue = makeCharConstant(currentToken->string[0]);
    break;
  default:
    constValue = compileConstant2();
    break;
  }
  return constValue;
}

ConstantValue* compileConstant2(void) {
  ConstantValue* constValue = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    constValue = makeIntConstant(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredConstant(currentToken->string);
    if (obj->constAttrs->value->type == TP_INT)
      constValue = duplicateConstantValue(obj->constAttrs->value);
    else
      error(ERR_UNDECLARED_INT_CONSTANT, currentToken->lineNo, currentToken->colNo);
    break;
  default:
    error(ERR_INVALID_CONSTANT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return constValue;
}

Type* compileType(void) {
  Type* type = NULL;
  Type* elementType;
  int arraySize;
  Object* obj;

  switch (lookAhead->tokenType) {
  case KW_INTEGER:
    eat(KW_INTEGER);
    type = makeIntType();
    break;
  case KW_CHAR:
    eat(KW_CHAR);
    type = makeCharType();
    break;
  case KW_ARRAY:
    eat(KW_ARRAY);
    eat(SB_LSEL);
    eat(TK_NUMBER);

    arraySize = currentToken->value;

    eat(SB_RSEL);
    eat(KW_OF);
    elementType = compileType();
    type = makeArrayType(arraySize, elementType);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    obj = checkDeclaredType(currentToken->string);
    type = duplicateType(obj->typeAttrs->actualType);
    break;
  default:
    error(ERR_INVALID_TYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

Type* compileBasicType(void) {
  Type* type = NULL;

  switch (lookAhead->tokenType) {
  case KW_INTEGER:
    eat(KW_INTEGER);
    type = makeIntType();
    break;
  case KW_CHAR:
    eat(KW_CHAR);
    type = makeCharType();
    break;
  default:
    error(ERR_INVALID_BASICTYPE, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
  return type;
}

void compileParams(void) {
  if (lookAhead->tokenType == SB_LPAR) {
    eat(SB_LPAR);
    compileParam();
    while (lookAhead->tokenType == SB_SEMICOLON) {
      eat(SB_SEMICOLON);
      compileParam();
    }
    eat(SB_RPAR);
  }
}

void compileParam(void) {
  Object* param;
  Type* type;
  enum ParamKind paramKind = PARAM_VALUE;

  if (lookAhead->tokenType == KW_VAR) {
    paramKind = PARAM_REFERENCE;
    eat(KW_VAR);
  }

  eat(TK_IDENT);
  checkFreshIdent(currentToken->string);
  param = createParameterObject(currentToken->string, paramKind);
  eat(SB_COLON);
  type = compileBasicType();
  param->paramAttrs->type = type;
  declareObject(param);
}

void compileStatements(void) {
  compileStatement();
  while (lookAhead->tokenType == SB_SEMICOLON) {
    eat(SB_SEMICOLON);
    compileStatement();
  }
}

void compileStatement(void) {
  switch (lookAhead->tokenType) {
  case TK_IDENT:
    compileAssignSt();
    break;
  case KW_CALL:
    compileCallSt();
    break;
  case KW_BEGIN:
    compileGroupSt();
    break;
  case KW_IF:
    compileIfSt();
    break;
  case KW_WHILE:
    compileWhileSt();
    break;
  case KW_FOR:
    compileForSt();
    break;
    // EmptySt needs to check FOLLOW tokens
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
    break;
    // Error occurs
  default:
    error(ERR_INVALID_STATEMENT, lookAhead->lineNo, lookAhead->colNo);
    break;
  }
}

Type* compileLValue(int* outAddrReg) {
  Object* var;
  Type* varType = NULL;
  int addrReg = REG_NONE;

  eat(TK_IDENT);
  var = checkDeclaredLValueIdent(currentToken->string);

  switch (var->kind) {
  case OBJ_VARIABLE:
    addrReg = genVariableAddress(var);
    if (var->varAttrs->type->typeClass == TP_ARRAY) {
      varType = compileIndexes(var->varAttrs->type, &addrReg);
    } else {
      varType = var->varAttrs->type;
    }
    break;
  case OBJ_PARAMETER:
    if (var->paramAttrs->kind == PARAM_VALUE)
      addrReg = genParameterAddress(var);
    else
      addrReg = genParameterValue(var);
    varType = var->paramAttrs->type;
    break;
  case OBJ_FUNCTION:
    addrReg = genReturnValueAddress(var);
    varType = var->funcAttrs->returnType;
    break;
  default:
    error(ERR_INVALID_LVALUE, currentToken->lineNo, currentToken->colNo);
  }

  *outAddrReg = addrReg;
  return varType;
}

void compileAssignSt(void) {
  Object* leftObjects[256];
  Type* leftTypes[256];
  ExprVal rhsVals[256];
  int leftCount = 0;
  int rightCount = 0;
  Type* expType;
  Object* obj;
  int i;
  int firstAddressGenerated = 0;
  int firstAddrReg = REG_NONE;
  int useStackSpill = 0;

  /* Read LHS target list */
  do {
    eat(TK_IDENT);
    obj = checkDeclaredLValueIdent(currentToken->string);

    if (leftCount >= 256)
      error(ERR_INVALID_STATEMENT, currentToken->lineNo, currentToken->colNo);

    leftObjects[leftCount] = obj;
    if (obj->kind == OBJ_VARIABLE)
      leftTypes[leftCount] = obj->varAttrs->type;
    else if (obj->kind == OBJ_PARAMETER)
      leftTypes[leftCount] = obj->paramAttrs->type;
    else
      leftTypes[leftCount] = obj->funcAttrs->returnType;

    if (leftCount == 0 && obj->kind == OBJ_VARIABLE &&
        leftTypes[leftCount] != NULL &&
        leftTypes[leftCount]->typeClass == TP_ARRAY &&
        lookAhead->tokenType == SB_LSEL) {
      firstAddrReg = genVariableAddress(obj);
      leftTypes[leftCount] = compileIndexes(leftTypes[leftCount], &firstAddrReg);
      firstAddressGenerated = 1;
    } else if (leftTypes[leftCount] != NULL &&
               leftTypes[leftCount]->typeClass == TP_ARRAY) {
      error(ERR_INVALID_LVALUE, currentToken->lineNo, currentToken->colNo);
    }

    leftCount++;
    if (lookAhead->tokenType != SB_COMMA) break;
    eat(SB_COMMA);
  } while (1);

  eat(SB_ASSIGN);

  if (leftCount > 1 && firstAddressGenerated)
    error(ERR_INVALID_LVALUE, currentToken->lineNo, currentToken->colNo);

  /* Single assignment: evaluate RHS into ExprVal and store directly */
  if (leftCount == 1) {
    ExprVal rhsVal = makeRegExpr(REG_NONE);
    if (firstAddressGenerated) {
      int addrReg = firstAddrReg;
      int spilled = 0;

      if (freeRegCount() <= 2) {
        pushRegToStack(addrReg);
        spilled = 1;
      }

      expType = compileExpression(&rhsVal);
      checkTypeEquality(leftTypes[0], expType);

      if (spilled) {
        addrReg = popStackToReg();
      }

      genStoreIndirectExpr(addrReg, rhsVal);
      freeReg(addrReg);
    } else {
      expType = compileExpression(&rhsVal);
      checkTypeEquality(leftTypes[0], expType);
      genStoreToObjectExpr(leftObjects[0], rhsVal);
    }
    return;
  }

  /* Simultaneous assignment: evaluate all RHS expressions first (in registers if possible) */
  if (leftCount > freeRegCount() - 2) {
    useStackSpill = 1;
  }

  do {
    ExprVal rhsVal = makeRegExpr(REG_NONE);
    if (rightCount >= leftCount)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY,
            lookAhead->lineNo, lookAhead->colNo);

    expType = compileExpression(&rhsVal);
    checkTypeEquality(leftTypes[rightCount], expType);

    if (useStackSpill) {
      pushRegToStack(materializeExpr(&rhsVal));
      rhsVals[rightCount] = makeRegExpr(REG_NONE);
    } else {
      rhsVals[rightCount] = rhsVal;
    }
    rightCount++;

    if (lookAhead->tokenType != SB_COMMA) break;
    eat(SB_COMMA);
  } while (1);

  if (rightCount != leftCount)
    error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY,
          lookAhead->lineNo, lookAhead->colNo);

  /* Store evaluated values directly into LHS targets */
  if (useStackSpill) {
    for (i = leftCount - 1; i >= 0; i--) {
      int valReg = popStackToReg();
      genStoreToObject(leftObjects[i], valReg);
      freeReg(valReg);
    }
  } else {
    for (i = 0; i < leftCount; i++) {
      genStoreToObjectExpr(leftObjects[i], rhsVals[i]);
    }
  }
}

void compileCallSt(void) {
  Object* proc;
  ExprVal argVals[MAX_CALL_ARGS];
  int argCount = 0;

  eat(KW_CALL);
  eat(TK_IDENT);

  proc = checkDeclaredProcedure(currentToken->string);
  compileArguments(proc->procAttrs->paramList, argVals, &argCount);

  if (isPredefinedProcedure(proc)) {
    genPredefinedProcedureCallExpr(proc, argVals, argCount);
  } else {
    genUserProcedureCallExpr(proc, argVals, argCount);
  }
}

void compileGroupSt(void) {
  eat(KW_BEGIN);
  compileStatements();
  eat(KW_END);
}

void compileIfSt(void) {
  int elseLabel = newLabel();

  eat(KW_IF);
  compileCondition(elseLabel);
  eat(KW_THEN);

  compileStatement();
  if (lookAhead->tokenType == KW_ELSE) {
    int endLabel = newLabel();
    genJump(endLabel);
    emitLabel(elseLabel);
    eat(KW_ELSE);
    compileStatement();
    emitLabel(endLabel);
  } else {
    emitLabel(elseLabel);
  }
}

void compileWhileSt(void) {
  int startLabel = newLabel();
  int endLabel = newLabel();

  emitLabel(startLabel);
  eat(KW_WHILE);
  compileCondition(endLabel);
  eat(KW_DO);
  compileStatement();
  genJump(startLabel);
  emitLabel(endLabel);
}

void compileForSt(void) {
  int startLabel = newLabel();
  int endLabel = newLabel();
  int addrReg = REG_NONE;
  ExprVal initVal = makeRegExpr(REG_NONE);
  int curReg = REG_NONE;
  ExprVal limitVal = makeRegExpr(REG_NONE);
  int spilledAddr = 0;
  Type* varType;
  Type* type;

  eat(KW_FOR);

  varType = compileLValue(&addrReg);
  eat(SB_ASSIGN);

  type = compileExpression(&initVal);
  checkTypeEquality(varType, type);
  genStoreIndirectExpr(addrReg, initVal);

  if (freeRegCount() <= 3) {
    pushRegToStack(addrReg);
    addrReg = REG_NONE;
    spilledAddr = 1;
  }

  emitLabel(startLabel);
  eat(KW_TO);

  if (spilledAddr) {
    addrReg = popStackToReg();
    curReg = genLoadFromAddr(addrReg);
    pushRegToStack(addrReg);
    addrReg = REG_NONE;
  } else {
    curReg = genLoadFromAddr(addrReg);
  }

  type = compileExpression(&limitVal);
  checkTypeEquality(varType, type);
  genBranchGreaterExpr(makeRegExpr(curReg), limitVal, endLabel);

  eat(KW_DO);
  compileStatement();

  if (spilledAddr) {
    addrReg = popStackToReg();
    curReg = genLoadFromAddr(addrReg);
    genAddImmToReg(curReg, 1);
    genStoreIndirect(addrReg, curReg);
    freeReg(curReg);
    pushRegToStack(addrReg);
    addrReg = REG_NONE;
  } else {
    curReg = genLoadFromAddr(addrReg);
    genAddImmToReg(curReg, 1);
    genStoreIndirect(addrReg, curReg);
    freeReg(curReg);
  }

  genJump(startLabel);
  emitLabel(endLabel);

  if (spilledAddr) {
    addrReg = popStackToReg();
    freeReg(addrReg);
  } else {
    freeReg(addrReg);
  }
}

void compileArgument(Object* param, ExprVal* outVal) {
  Type* type;

  if (param->paramAttrs->kind == PARAM_VALUE) {
    type = compileExpression(outVal);
    checkTypeEquality(type, param->paramAttrs->type);
  } else {
    int addrReg = REG_NONE;
    type = compileLValue(&addrReg);
    checkTypeEquality(type, param->paramAttrs->type);
    *outVal = makeRegExpr(addrReg);
  }
}

void compileArguments(ObjectNode* paramList, ExprVal* argVals, int* argCount) {
  ObjectNode* node = paramList;
  *argCount = 0;

  switch (lookAhead->tokenType) {
  case SB_LPAR:
    eat(SB_LPAR);
    if (node == NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
    compileArgument(node->object, &argVals[*argCount]);
    if (lookAhead->tokenType == SB_COMMA && !argVals[*argCount].isConst && freeRegCount() <= 3) {
      pushRegToStack(argVals[*argCount].reg);
      argVals[*argCount] = makeRegExpr(REG_NONE);
    }
    (*argCount)++;
    node = node->next;

    while (lookAhead->tokenType == SB_COMMA) {
      eat(SB_COMMA);
      if (node == NULL)
        error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
      if (*argCount >= MAX_CALL_ARGS)
        error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);
      compileArgument(node->object, &argVals[*argCount]);
      if (lookAhead->tokenType == SB_COMMA && !argVals[*argCount].isConst && freeRegCount() <= 3) {
        pushRegToStack(argVals[*argCount].reg);
        argVals[*argCount] = makeRegExpr(REG_NONE);
      }
      (*argCount)++;
      node = node->next;
    }

    if (node != NULL)
      error(ERR_PARAMETERS_ARGUMENTS_INCONSISTENCY, currentToken->lineNo, currentToken->colNo);

    eat(SB_RPAR);
    break;
    // Check FOLLOW set
  case SB_TIMES:
  case SB_SLASH:
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    break;
  default:
    error(ERR_INVALID_ARGUMENTS, lookAhead->lineNo, lookAhead->colNo);
  }
}

void compileCondition(int falseLabel) {
  Type* type1;
  Type* type2;
  TokenType op;
  ExprVal v1 = makeRegExpr(REG_NONE);
  ExprVal v2 = makeRegExpr(REG_NONE);
  int spilled = 0;

  type1 = compileExpression(&v1);
  checkBasicType(type1);

  op = lookAhead->tokenType;
  switch (op) {
  case SB_EQ:
    eat(SB_EQ);
    break;
  case SB_NEQ:
    eat(SB_NEQ);
    break;
  case SB_LE:
    eat(SB_LE);
    break;
  case SB_LT:
    eat(SB_LT);
    break;
  case SB_GE:
    eat(SB_GE);
    break;
  case SB_GT:
    eat(SB_GT);
    break;
  default:
    error(ERR_INVALID_COMPARATOR, lookAhead->lineNo, lookAhead->colNo);
  }

  if (!v1.isConst && freeRegCount() <= 2) {
    pushRegToStack(v1.reg);
    spilled = 1;
  }

  type2 = compileExpression(&v2);
  checkTypeEquality(type1, type2);

  if (spilled) {
    v1 = makeRegExpr(popStackToReg());
  }

  genBranchOnFalseExpr(op, v1, v2, falseLabel);
}

Type* compileExpression(ExprVal* outVal) {
  Type* type;

  if (lookAhead->tokenType == KW_SUM) {
    ExprVal accVal = makeRegExpr(REG_NONE);
    eat(KW_SUM);

    type = compileExpression(&accVal);
    checkIntType(type);

    while (lookAhead->tokenType == SB_COMMA) {
      ExprVal nextVal = makeRegExpr(REG_NONE);
      int spilled = 0;
      eat(SB_COMMA);

      if (!accVal.isConst && freeRegCount() <= 2) {
        pushRegToStack(accVal.reg);
        spilled = 1;
      }

      type = compileExpression(&nextVal);
      checkIntType(type);

      if (spilled) {
        accVal = makeRegExpr(popStackToReg());
      }

      accVal = genBinaryExpr(SB_PLUS, accVal, nextVal);
    }

    *outVal = accVal;
    return intType;
  }

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    type = compileExpression2(outVal);
    checkIntType(type);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    type = compileExpression2(outVal);
    checkIntType(type);
    *outVal = genNegExpr(*outVal);
    break;
  default:
    type = compileExpression2(outVal);
  }
  return type;
}

Type* compileExpression2(ExprVal* outVal) {
  Type* type;

  type = compileTerm(outVal);
  type = compileExpression3(type, outVal);

  return type;
}

Type* compileExpression3(Type* argType1, ExprVal* val1) {
  Type* argType2;
  Type* resultType = NULL;
  ExprVal v2 = makeRegExpr(REG_NONE);
  int spilled = 0;

  switch (lookAhead->tokenType) {
  case SB_PLUS:
    eat(SB_PLUS);
    checkIntType(argType1);
    if (!val1->isConst && freeRegCount() <= 2) {
      pushRegToStack(val1->reg);
      spilled = 1;
    }
    argType2 = compileTerm(&v2);
    checkIntType(argType2);
    if (spilled) {
      *val1 = makeRegExpr(popStackToReg());
    }
    *val1 = genBinaryExpr(SB_PLUS, *val1, v2);
    resultType = compileExpression3(argType1, val1);
    break;
  case SB_MINUS:
    eat(SB_MINUS);
    checkIntType(argType1);
    if (!val1->isConst && freeRegCount() <= 2) {
      pushRegToStack(val1->reg);
      spilled = 1;
    }
    argType2 = compileTerm(&v2);
    checkIntType(argType2);
    if (spilled) {
      *val1 = makeRegExpr(popStackToReg());
    }
    *val1 = genBinaryExpr(SB_MINUS, *val1, v2);
    resultType = compileExpression3(argType1, val1);
    break;
    // check the FOLLOW set
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    resultType = argType1;
    break;
  default:
    error(ERR_INVALID_EXPRESSION, lookAhead->lineNo, lookAhead->colNo);
  }
  return resultType;
}

Type* compileTerm(ExprVal* outVal) {
  Type* type;
  type = compileFactor(outVal);
  type = compileTerm2(type, outVal);

  return type;
}

Type* compileTerm2(Type* argType1, ExprVal* val1) {
  Type* argType2;
  Type* resultType = NULL;
  ExprVal v2 = makeRegExpr(REG_NONE);
  int spilled = 0;

  switch (lookAhead->tokenType) {
  case SB_TIMES:
    eat(SB_TIMES);
    checkIntType(argType1);
    if (!val1->isConst && freeRegCount() <= 2) {
      pushRegToStack(val1->reg);
      spilled = 1;
    }
    argType2 = compileFactor(&v2);
    checkIntType(argType2);
    if (spilled) {
      *val1 = makeRegExpr(popStackToReg());
    }
    *val1 = genBinaryExpr(SB_TIMES, *val1, v2);
    resultType = compileTerm2(argType1, val1);
    break;
  case SB_SLASH:
    eat(SB_SLASH);
    checkIntType(argType1);
    if (!val1->isConst && freeRegCount() <= 2) {
      pushRegToStack(val1->reg);
      spilled = 1;
    }
    argType2 = compileFactor(&v2);
    checkIntType(argType2);
    if (spilled) {
      *val1 = makeRegExpr(popStackToReg());
    }
    *val1 = genBinaryExpr(SB_SLASH, *val1, v2);
    resultType = compileTerm2(argType1, val1);
    break;
    // check the FOLLOW set
  case SB_PLUS:
  case SB_MINUS:
  case KW_TO:
  case KW_DO:
  case SB_RPAR:
  case SB_COMMA:
  case SB_EQ:
  case SB_NEQ:
  case SB_LE:
  case SB_LT:
  case SB_GE:
  case SB_GT:
  case SB_RSEL:
  case SB_SEMICOLON:
  case KW_END:
  case KW_ELSE:
  case KW_THEN:
    resultType = argType1;
    break;
  default:
    error(ERR_INVALID_TERM, lookAhead->lineNo, lookAhead->colNo);
  }
  return resultType;
}

/* Check if identifier is already declared so legacy SUM function/variable still works. */
static int isNameDeclared(char* name) {
  Scope* scope = symtab->currentScope;
  while (scope != NULL) {
    if (findObject(scope->objList, name) != NULL) return 1;
    scope = scope->outer;
  }
  return 0;
}

Type* compileFactor(ExprVal* outVal) {
  Type* type = NULL;
  Object* obj;

  switch (lookAhead->tokenType) {
  case TK_NUMBER:
    eat(TK_NUMBER);
    type = intType;
    *outVal = makeConstExpr(currentToken->value);
    break;
  case TK_CHAR:
    eat(TK_CHAR);
    type = charType;
    *outVal = makeConstExpr(currentToken->value);
    break;
  case TK_IDENT:
    eat(TK_IDENT);
    if (strcmp(currentToken->string, "SUM") == 0 &&
        !isNameDeclared(currentToken->string)) {
      ExprVal accVal = makeRegExpr(REG_NONE);
      type = compileExpression(&accVal);
      checkIntType(type);
      while (lookAhead->tokenType == SB_COMMA) {
        ExprVal nextVal = makeRegExpr(REG_NONE);
        int spilled = 0;
        eat(SB_COMMA);
        if (!accVal.isConst && freeRegCount() <= 2) {
          pushRegToStack(accVal.reg);
          spilled = 1;
        }
        type = compileExpression(&nextVal);
        checkIntType(type);
        if (spilled) {
          accVal = makeRegExpr(popStackToReg());
        }
        accVal = genBinaryExpr(SB_PLUS, accVal, nextVal);
      }
      *outVal = accVal;
      type = intType;
      break;
    }
    obj = checkDeclaredIdent(currentToken->string);

    switch (obj->kind) {
    case OBJ_CONSTANT:
      switch (obj->constAttrs->value->type) {
      case TP_INT:
        type = intType;
        *outVal = makeConstExpr(obj->constAttrs->value->intValue);
        break;
      case TP_CHAR:
        type = charType;
        *outVal = makeConstExpr((unsigned char)obj->constAttrs->value->charValue);
        break;
      default:
        break;
      }
      break;
    case OBJ_VARIABLE:
      if (obj->varAttrs->type->typeClass == TP_ARRAY) {
        int addrReg = genVariableAddress(obj);
        type = compileIndexes(obj->varAttrs->type, &addrReg);
        *outVal = makeRegExpr(genLoadIndirect(addrReg));
      } else {
        type = obj->varAttrs->type;
        *outVal = makeRegExpr(genVariableValue(obj));
      }
      break;
    case OBJ_PARAMETER: {
      int reg;
      type = obj->paramAttrs->type;
      reg = genParameterValue(obj);
      if (obj->paramAttrs->kind == PARAM_REFERENCE)
        reg = genLoadIndirect(reg);
      *outVal = makeRegExpr(reg);
      break;
    }
    case OBJ_FUNCTION: {
      ExprVal argVals[MAX_CALL_ARGS];
      int argCount = 0;
      compileArguments(obj->funcAttrs->paramList, argVals, &argCount);
      if (isPredefinedFunction(obj)) {
        *outVal = makeRegExpr(genPredefinedFunctionCall(obj));
      } else {
        *outVal = makeRegExpr(genUserFunctionCallExpr(obj, argVals, argCount));
      }
      type = obj->funcAttrs->returnType;
      break;
    }
    default:
      error(ERR_INVALID_FACTOR, currentToken->lineNo, currentToken->colNo);
      break;
    }
    break;
  case SB_LPAR:
    eat(SB_LPAR);
    type = compileExpression(outVal);
    eat(SB_RPAR);
    break;
  default:
    error(ERR_INVALID_FACTOR, lookAhead->lineNo, lookAhead->colNo);
  }

  return type;
}

Type* compileIndexes(Type* arrayType, int* baseAddrReg) {
  Type* type;

  while (lookAhead->tokenType == SB_LSEL) {
    ExprVal idxVal = makeRegExpr(REG_NONE);
    int spilled = 0;
    eat(SB_LSEL);

    if (freeRegCount() <= 2) {
      pushRegToStack(*baseAddrReg);
      spilled = 1;
    }

    type = compileExpression(&idxVal);
    checkIntType(type);
    checkArrayType(arrayType);

    if (spilled) {
      *baseAddrReg = popStackToReg();
    }

    genArrayIndexStepExpr(*baseAddrReg, idxVal, sizeOfType(arrayType->elementType));

    arrayType = arrayType->elementType;
    eat(SB_RSEL);
  }
  checkBasicType(arrayType);
  return arrayType;
}

int compile(char *fileName) {
  if (openInputStream(fileName) == IO_ERROR)
    return IO_ERROR;

  currentToken = NULL;
  lookAhead = getValidToken();

  initSymTab();

  compileProgram();

  cleanSymTab();
  free(currentToken);
  free(lookAhead);
  closeInputStream();
  return IO_SUCCESS;
}
