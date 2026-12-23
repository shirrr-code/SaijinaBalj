#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab1/Lab1.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        TEST_METHOD(TestMethod1)
        {
            Assert::AreEqual(0.0008, R(0.25, 0.0), 0.01);
        }

        TEST_METHOD(TestMethod2)
        {
            Assert::AreEqual(0.0, S(0.0, 1.0), 0.01);
        }

        TEST_METHOD(TestMethod3)
        {
            Assert::AreEqual(4.414, S(0.25, 0.0), 0.01);
        }

        TEST_METHOD(TestMethod4)
        {
            Assert::AreEqual(4.414, C(0.25, 0.0), 0.01);
        }
    };
}