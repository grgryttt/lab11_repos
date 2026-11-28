#include "pch.h"
#include "CppUnitTest.h"
#include <stdio.h>
#pragma warning(disable : 4996)          // fopen -- без попереджень про "небезпечні" функції
extern "C" {
#include "../PR.11.1/Search.h"
}
#include "../PR.11.1/Search.c"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1_C
{
    TEST_CLASS(UnitTest11_1_C)
    {
    public:

        // допоміжна функція -- створює тимчасовий текстовий файл із указаним вмістом
        static void WriteTXT(const char* fname, const char* content)
        {
            FILE* f = fopen(fname, "w");
            fputs(content, f);
            fclose(f);
        }

        // ---------- IsPairAaBbCc ----------
        TEST_METHOD(TestIsPair_True)
        {
            Assert::AreEqual(1, IsPairAaBbCc('a', 'a'));
            Assert::AreEqual(1, IsPairAaBbCc('b', 'b'));
            Assert::AreEqual(1, IsPairAaBbCc('c', 'c'));
        }

        TEST_METHOD(TestIsPair_False)
        {
            Assert::AreEqual(0, IsPairAaBbCc('a', 'b'));   // різні букви
            Assert::AreEqual(0, IsPairAaBbCc('d', 'd'));   // однакові, але не a, b, c
            Assert::AreEqual(0, IsPairAaBbCc('A', 'A'));   // великі букви
        }

        // ---------- HasPairAaBbCc ----------
        TEST_METHOD(TestHasPair_Aa)
        {
            WriteTXT("test_aa_c.txt", "hello\nbaad day\n");
            Assert::AreEqual(1, HasPairAaBbCc("test_aa_c.txt"));
        }

        TEST_METHOD(TestHasPair_Bb)
        {
            WriteTXT("test_bb_c.txt", "abba\n");
            Assert::AreEqual(1, HasPairAaBbCc("test_bb_c.txt"));
        }

        TEST_METHOD(TestHasPair_CcInLastLine)
        {
            WriteTXT("test_cc_c.txt", "one\ntwo\nthree\nsucc");
            Assert::AreEqual(1, HasPairAaBbCc("test_cc_c.txt"));
        }

        TEST_METHOD(TestHasPair_None)
        {
            WriteTXT("test_none_c.txt", "abc abc\nddd eee\n");
            Assert::AreEqual(0, HasPairAaBbCc("test_none_c.txt"));
        }

        TEST_METHOD(TestHasPair_AcrossLines)
        {
            // 'a' в кінці одного рядка і 'a' на початку наступного -- НЕ сусідні символи
            WriteTXT("test_lines_c.txt", "xxa\naxx\n");
            Assert::AreEqual(0, HasPairAaBbCc("test_lines_c.txt"));
        }

        TEST_METHOD(TestHasPair_EmptyFile)
        {
            WriteTXT("test_empty_c.txt", "");
            Assert::AreEqual(0, HasPairAaBbCc("test_empty_c.txt"));
        }

        TEST_METHOD(TestHasPair_NoFile)
        {
            Assert::AreEqual(0, HasPairAaBbCc("no_such_file_11_1_c.txt"));
        }
    };
}
