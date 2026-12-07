#include "pch.h"
#include "CppUnitTest.h"

#include <fstream>
#include <vector>
#include <cstdio>
#include <iostream>
#include "../lab_12.1.C++.cpp"
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;
// виведення вмісту бінарного файлу на екран
// повертає false, якщо файл не вдалося відкрити
bool PrintBIN(const char* fname)
{
    ifstream fin(fname, ios::binary);       // відкрили файл для зчитування
    if (!fin.is_open())
        return false;

    int x;
    while (fin.read((char*)&x, sizeof(x)))  // поки можна прочитати число
    cout << x << " ";
    cout << endl;
    return true;
}

// запис у файл gname сум: перша непарна, сума перших двох непарних, ...
// повертає кількість записаних чисел або -1, якщо файл fname не відкрився
int ProcessBIN(const char* fname, const char* gname)
{
    ifstream f(fname, ios::binary);         // файл для зчитування
    if (!f.is_open())
        return -1;
    ofstream g(gname, ios::binary);         // файл для запису

    int x;
    int sum = 0;                            // сума непарних, знайдених досі
    int count = 0;                          // кількість записаних сум
    while (f.read((char*)&x, sizeof(x)))
    {
        if (x % 2 != 0)                     // якщо число непарне
        {
            sum += x;                       // додаємо його до суми
            g.write((char*)&sum, sizeof(sum)); // записуємо поточну суму
            count++;
        }
    }
    return count;
}

// ---------- Unit-тести ----------

namespace UnitTest121
{
    // допоміжна функція: записує числа у бінарний файл
    static void WriteInts(const char* name, const vector<int>& a)
    {
        ofstream f(name, ios::binary);
        for (int x : a)
            f.write((char*)&x, sizeof(x));
    }

    // допоміжна функція: читає всі числа з бінарного файлу
    static vector<int> ReadInts(const char* name)
    {
        vector<int> a;
        ifstream f(name, ios::binary);
        int x;
        while (f.read((char*)&x, sizeof(x)))
            a.push_back(x);
        return a;
    }

    TEST_CLASS(UnitTest121)
    {
    public:

        // Перевірка звичайного випадку
        TEST_METHOD(TestProcessBIN)
        {
            WriteInts("tmp_in.bin", { 2, 3, 4, 5, 6, 7 });

            Assert::AreEqual(3, ProcessBIN("tmp_in.bin", "tmp_out.bin"));
            Assert::IsTrue(ReadInts("tmp_out.bin") == vector<int>{ 3, 8, 15 });

            remove("tmp_in.bin");
            remove("tmp_out.bin");
        }

        // Перевірка від'ємних непарних чисел
        TEST_METHOD(TestNegativeOdd)
        {
            WriteInts("tmp_in.bin", { -3, 4, 5, -1 });

            Assert::AreEqual(3, ProcessBIN("tmp_in.bin", "tmp_out.bin"));
            Assert::IsTrue(ReadInts("tmp_out.bin") == vector<int>{ -3, 2, 1 });

            remove("tmp_in.bin");
            remove("tmp_out.bin");
        }

        // Перевірка, коли всі числа непарні
        TEST_METHOD(TestAllOdd)
        {
            WriteInts("tmp_in.bin", { 1, 1, 1 });

            Assert::AreEqual(3, ProcessBIN("tmp_in.bin", "tmp_out.bin"));
            Assert::IsTrue(ReadInts("tmp_out.bin") == vector<int>{ 1, 2, 3 });

            remove("tmp_in.bin");
            remove("tmp_out.bin");
        }

        // Перевірка, коли непарних чисел немає
        TEST_METHOD(TestNoOdd)
        {
            WriteInts("tmp_in.bin", { 2, 4, 6 });

            Assert::AreEqual(0, ProcessBIN("tmp_in.bin", "tmp_out.bin"));
            Assert::IsTrue(ReadInts("tmp_out.bin").empty());

            remove("tmp_in.bin");
            remove("tmp_out.bin");
        }

        // Перевірка порожнього файлу
        TEST_METHOD(TestEmptyFile)
        {
            WriteInts("tmp_in.bin", {});

            Assert::AreEqual(0, ProcessBIN("tmp_in.bin", "tmp_out.bin"));
            Assert::IsTrue(ReadInts("tmp_out.bin").empty());

            remove("tmp_in.bin");
            remove("tmp_out.bin");
        }

        // Перевірка відсутнього файлу
        TEST_METHOD(TestMissingFile)
        {
            Assert::AreEqual(-1, ProcessBIN("no_such_file.bin", "tmp_out.bin"));
            Assert::IsFalse(PrintBIN("no_such_file.bin"));
        }
    };
}