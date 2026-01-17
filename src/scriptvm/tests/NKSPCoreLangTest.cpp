/*
 * Copyright (c) 2019 - 2026 Christian Schoenebeck
 *
 * http://www.linuxsampler.org
 *
 * This file is part of LinuxSampler and released under the same terms.
 * See README file for details.
 */

// This file contains automated test cases against the core language of the
// NKSP real-time instrument script engine.

#include "NKSPCoreLangTest_BuiltInFunctions.h"
#include "NKSPCoreLangTest_BuiltInVariables.h"
#include "NKSPCoreLangTest_Operators.h"
#include "NKSPCoreLangTest_Preprocessor.h"
#include "NKSPCoreLangTest_Statements.h"
#include "NKSPCoreLangTest_UserFunctions.h"
#include "NKSPCoreLangTest_Variables.h"

#if !NO_MAIN

int main() {
    testBuiltInExitFunction();
    testStringConcatOperator();
    testNegOperator();
    testPlusOperator();
    testMinusOperator();
    testModuloOperator();
    testMultiplyOperator();
    testDivideOperator();
    testSmallerThanOperator();
    testGreaterThanOperator();
    testSmallerOrEqualOperator();
    testGreaterOrEqualOperator();
    testEqualOperator();
    testUnequalOperator();
    testLogicalAndOperator();
    testLogicalOrOperator();
    testLogicalNotOperator();
    testBitwiseAndOperator();
    testBitwiseOrOperator();
    testBitwiseNotOperator();
    testPrecedenceOfOperators();
    testSelectCase();
    testPreproc();
    testIntVarDeclaration();
    testIntArrayVarDeclaration();
    testRealVarDeclaration();
    testRealArrayVarDeclaration();
    testStringVarDeclaration();
    testLocalIntVarDeclaration();
    testLocalIntArrayVarDeclaration();
    testLocalRealVarDeclaration();
    testLocalRealArrayVarDeclaration();
    testLocalStringVarDeclaration();
    testUserFunctionsBasics();
    testUserFunctionsIntReturnValue();
    testUserFunctionsRealReturnValue();
    testUserFunctionsIntArrayReturnValue();
    testUserFunctionsRealArrayReturnValue();
    testUserFunctionsMetricUnitPrefixReturnValue();
    testUserFunctionsStringReturnValue();
    testUserFunctionsArgsBasic();
    testUserFunctionsArgsInit();
    testUserFunctionsArgsStdUnits();
    testUserFunctionsArgsFinalness();
    testBuiltInMinFunction();
    testBuiltInMaxFunction();
    testBuiltInAbsFunction();
    testBuiltInIncFunction();
    testBuiltInDecFunction();
    testBuiltInInRangeFunction();
    testBuiltInRandomFunction();
    testBuiltInShiftLeftFunction();
    testBuiltInShiftRightFunction();
    testBuiltInMsbFunction();
    testBuiltInLsbFunction();
    testBuiltInIntToRealFunction();
    testBuiltInRealFunction();
    testBuiltInRealToIntFunction();
    testBuiltInIntFunction();
    testBuiltInRoundFunction();
    testBuiltInCeilFunction();
    testBuiltInFloorFunction();
    testBuiltInSqrtFunction();
    testBuiltInLogFunction();
    testBuiltInLog2Function();
    testBuiltInLog10Function();
    testBuiltInExpFunction();
    testBuiltInPowFunction();
    testBuiltInSinFunction();
    testBuiltInCosFunction();
    testBuiltInTanFunction();
    testBuiltInAsinFunction();
    testBuiltInAcosFunction();
    testBuiltInAtanFunction();
    testBuiltInArrayEqualFunction();
    testBuiltInSortFunction();
    testBuiltInNumElementsFunction();
    testBuiltInSearchFunction();
    testIfStatement();
    testWhileStatement();
    testBuiltInVars();
    std::cout << "\nAll tests passed successfully. :-)\n";
    return 0;
}

#endif // !NO_MAIN
