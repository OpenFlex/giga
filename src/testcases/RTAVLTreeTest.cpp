#include "RTAVLTreeTest.h"
#include <iostream>

#define TEST_ASSERT CPPUNIT_ASSERT
#define NO_MAIN 1
#define SILENT_TEST 1
#include "../common/RTAVLTreeTest.cpp"

using namespace std;

CPPUNIT_TEST_SUITE_REGISTRATION(RTAVLTreeTest);

// RTAVLTreeTest

void RTAVLTreeTest::printTestSuiteName() {
    cout << "\b \nRunning RTAVLTree Tests: " << flush;
}

void RTAVLTreeTest::testRTAVLTreeInsertAndEraseWithSelectedNumbers() {
    testTreeInsertAndEraseWithSelectedNumbers();
}

void RTAVLTreeTest::testRTAVLTreeInsertAndEraseWithRandomNumbers() {
    testTreeInsertAndEraseWithRandomNumbers();
}

void RTAVLTreeTest::testRTAVLTreeTwinsWithRandomNumbers() {
    testTwinsWithRandomNumbers();
}
