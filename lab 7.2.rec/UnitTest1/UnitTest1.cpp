#include "pch.h"
#include "CppUnitTest.h"
#include "..\lab 7.2.rec\lab 7.2.rec.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestRecursion
{
    TEST_CLASS(UnitTest1)
    {
    public:
        TEST_METHOD(TestFindMinOfMaxRecursive)
        {
            int rows = 3;
            int cols = 4;
            int** testMatrix = new int* [rows];
            for (int i = 0; i < rows; i++)
                testMatrix[i] = new int[cols];

            testMatrix[0] = new int[4] { 10, 65, 20, 90 };
            testMatrix[1] = new int[4] { 30, 40, 25, 45 };
            testMatrix[2] = new int[4] { 40, 55, 35, 70 };


            int minOfMax = 0;
            bool firstFound = false;
            bool success = FindMinOfMaxRecursive(testMatrix, rows, cols, 1, minOfMax, firstFound);

            Assert::IsTrue(success);
            Assert::AreEqual(65, minOfMax);

            for (int i = 0; i < rows; i++)
                delete[] testMatrix[i];
            delete[] testMatrix;
        }
    };
}