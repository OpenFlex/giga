#include "NKSPTest.h"
#include <iostream>

#define TEST_ASSERT CPPUNIT_ASSERT
#define NO_MAIN 1
#define SILENT_TEST 1
#include "../scriptvm/tests/NKSPTest.cpp"

CPPUNIT_TEST_SUITE_REGISTRATION(NKSPTest);

// NKSPTest

void NKSPTest::printTestSuiteName() {
    cout << "\b \nRunning NKSP Tests: " << flush;
}

void NKSPTest::testNKSPBuiltInExitFunction() {
    testBuiltInExitFunction();
}

void NKSPTest::testNKSPStringConcatOperator() {
    testStringConcatOperator();
}

void NKSPTest::testNKSPNegOperator() {
    testNegOperator();
}

void NKSPTest::testNKSPPlusOperator() {
    testPlusOperator();
}

void NKSPTest::testNKSPMinusOperator() {
    testMinusOperator();
}

void NKSPTest::testNKSPModuloOperator() {
    testModuloOperator();
}

void NKSPTest::testNKSPMultiplyOperator() {
    testMultiplyOperator();
}

void NKSPTest::testNKSPDivideOperator() {
    testDivideOperator();
}

void NKSPTest::testNKSPSmallerThanOperator() {
    testSmallerThanOperator();
}

void NKSPTest::testNKSPGreaterThanOperator() {
    testGreaterThanOperator();
}

void NKSPTest::testNKSPSmallerOrEqualOperator() {
    testSmallerOrEqualOperator();
}

void NKSPTest::testNKSPGreaterOrEqualOperator() {
    testGreaterOrEqualOperator();
}

void NKSPTest::testNKSPEqualOperator() {
    testEqualOperator();
}

void NKSPTest::testNKSPUnequalOperator() {
    testUnequalOperator();
}

void NKSPTest::testNKSPLogicalAndOperator() {
    testLogicalAndOperator();
}

void NKSPTest::testNKSPLogicalOrOperator() {
    testLogicalOrOperator();
}

void NKSPTest::testNKSPLogicalNotOperator() {
    testLogicalNotOperator();
}

void NKSPTest::testNKSPBitwiseAndOperator() {
    testBitwiseAndOperator();
}

void NKSPTest::testNKSPBitwiseOrOperator() {
    testBitwiseOrOperator();
}

void NKSPTest::testNKSPBitwiseNotOperator() {
    testBitwiseNotOperator();
}

void NKSPTest::testNKSPPrecedenceOfOperators() {
    testPrecedenceOfOperators();
}

void NKSPTest::testNKSPBuiltInMinFunction() {
    testBuiltInMinFunction();
}

void NKSPTest::testNKSPBuiltInMaxFunction() {
    testBuiltInMaxFunction();
}

void NKSPTest::testNKSPBuiltInAbsFunction() {
    testBuiltInAbsFunction();
}

void NKSPTest::testNKSPBuiltInIncFunction() {
    testBuiltInIncFunction();
}

void NKSPTest::testNKSPBuiltInDecFunction() {
    testBuiltInDecFunction();
}

void NKSPTest::testNKSPBuiltInInRangeFunction() {
    testBuiltInInRangeFunction();
}

void NKSPTest::testNKSPBuiltInRandomFunction() {
    testBuiltInRandomFunction();
}

void NKSPTest::testNKSPBuiltInShiftLeftFunction() {
    testBuiltInShiftLeftFunction();
}

void NKSPTest::testNKSPBuiltInShiftRightFunction() {
    testBuiltInShiftRightFunction();
}

void NKSPTest::testNKSPBuiltInIntToRealFunction() {
    testBuiltInIntToRealFunction();
}

void NKSPTest::testNKSPBuiltInRealFunction() {
    testBuiltInRealFunction();
}

void NKSPTest::testNKSPBuiltInRealToIntFunction() {
    testBuiltInRealToIntFunction();
}

void NKSPTest::testNKSPBuiltInIntFunction() {
    testBuiltInIntFunction();
}

void NKSPTest::testNKSPBuiltInArrayEqualFunction() {
    testBuiltInArrayEqualFunction();
}

void NKSPTest::testNKSPBuiltInSortFunction() {
    testBuiltInSortFunction();
}

void NKSPTest::testNKSPBuiltInNumElementsFunction() {
    testBuiltInNumElementsFunction();
}

void NKSPTest::testNKSPBuiltInSearchFunction() {
    testBuiltInSearchFunction();
}

void NKSPTest::testNKSPIfStatement() {
    testIfStatement();
}

void NKSPTest::testNKSPWhileStatement() {
    testWhileStatement();
}
