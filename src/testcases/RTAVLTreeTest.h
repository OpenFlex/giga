#ifndef LS_RTAVLTREETESTS_H
#define LS_RTAVLTREETESTS_H

#include <cppunit/TestFixture.h>
#include <cppunit/extensions/HelperMacros.h>

#ifdef HAVE_CONFIG_H
# include <config.h>
#endif

class RTAVLTreeTest : public CppUnit::TestFixture {
    CPPUNIT_TEST_SUITE(RTAVLTreeTest);
    CPPUNIT_TEST(printTestSuiteName);
    CPPUNIT_TEST(testRTAVLTreeInsertAndEraseWithSelectedNumbers);
    CPPUNIT_TEST(testRTAVLTreeInsertAndEraseWithRandomNumbers);
    CPPUNIT_TEST(testRTAVLTreeTwinsWithRandomNumbers);
    CPPUNIT_TEST_SUITE_END();

    public:
        void printTestSuiteName();
        void testRTAVLTreeInsertAndEraseWithSelectedNumbers();
        void testRTAVLTreeInsertAndEraseWithRandomNumbers();
        void testRTAVLTreeTwinsWithRandomNumbers();
};

#endif // LS_RTAVLTREETESTS_H
