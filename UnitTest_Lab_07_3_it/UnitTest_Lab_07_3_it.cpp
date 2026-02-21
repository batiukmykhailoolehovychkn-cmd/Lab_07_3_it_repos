#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_07_3_it/Lab_07_3_it.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestLab073it
{
    TEST_CLASS(UnitTestLab073it)
    {
    public:

        // Тест 1: Перевірка обчислення характеристики стовпця
        // Характеристика = сума модулів від’ємних непарних елементів
        TEST_METHOD(TestColCharacteristic)
        {
            int rowCount = 3;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[1];

            a[0][0] = -3; // Від'ємне непарне (рахуємо |-3| = 3)
            a[1][0] = -2; // Від'ємне парне (ігноруємо)
            a[2][0] = -5; // Від'ємне непарне (рахуємо |-5| = 5)

            int result = ColCharacteristic(a, rowCount, 0);

            Assert::AreEqual(8, result); // 3 + 5 = 8

            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 2: Перевірка суми елементів у стовпцях з від'ємними числами
        TEST_METHOD(TestPart2_SumNegCols)
        {
            int rowCount = 2;
            int colCount = 2;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[colCount];

            // Стовпець 0: має від'ємне (-1), сума стовпця = 4
            a[0][0] = -1; a[1][0] = 5;
            // Стовпець 1: не має від'ємних, ігноруємо
            a[0][1] = 2;  a[1][1] = 3;

            int result = Part2_SumNegCols(a, rowCount, colCount);

            Assert::AreEqual(4, result);

            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }

        // Тест 3: Перевірка сортування стовпців
        TEST_METHOD(TestPart1_SortByChar)
        {
            int rowCount = 2;
            int colCount = 2;
            int** a = new int* [rowCount];
            for (int i = 0; i < rowCount; i++) a[i] = new int[colCount];

            // Стовпець 0: char = |-3| = 3
            a[0][0] = -3; a[1][0] = 0;
            // Стовпець 1: char = |-1| = 1
            a[0][1] = -1; a[1][1] = 0;

            // Після сортування за зростанням характеристики:
            // Стовпець 1 (char 1) має стати першим, Стовпець 0 (char 3) — другим.
            Part1_SortByChar(a, rowCount, colCount);

            Assert::AreEqual(-1, a[0][0]);
            Assert::AreEqual(-3, a[0][1]);

            for (int i = 0; i < rowCount; i++) delete[] a[i];
            delete[] a;
        }
    };
}