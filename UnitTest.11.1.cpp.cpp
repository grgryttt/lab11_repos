#include "pch.h"
#include "CppUnitTest.h"
#include <fstream>
#include "../PR.11.1.c/Search.cpp"
#include "../PR.11.1.c/TextFile.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest11_1
{
    TEST_CLASS(UnitTest11_1)
    {
    public:

        // допоміжна функція -- створює тимчасовий текстовий файл із указаним вмістом
        static void WriteTXT(const char* fname, const char* content)
        {
            std::ofstream fout(fname);
            fout << content;
        }

        // ---------- IsPairAaBbCc ----------
        TEST_METHOD(TestIsPair_True)
        {
            Assert::IsTrue(IsPairAaBbCc('a', 'a'));
            Assert::IsTrue(IsPairAaBbCc('b', 'b'));
            Assert::IsTrue(IsPairAaBbCc('c', 'c'));
        }

        TEST_METHOD(TestIsPair_False)
        {
            Assert::IsFalse(IsPairAaBbCc('a', 'b'));   // різні букви
            Assert::IsFalse(IsPairAaBbCc('d', 'd'));   // однакові, але не a, b, c
            Assert::IsFalse(IsPairAaBbCc('A', 'A'));   // великі букви
        }

        // ---------- HasPairAaBbCc ----------
        TEST_METHOD(TestHasPair_Aa)
        {
            WriteTXT("test_aa.txt", "hello\nbaad day\n");
            Assert::IsTrue(HasPairAaBbCc("test_aa.txt"));
        }

        TEST_METHOD(TestHasPair_Bb)
        {
            WriteTXT("test_bb.txt", "abba\n");
            Assert::IsTrue(HasPairAaBbCc("test_bb.txt"));
        }

        TEST_METHOD(TestHasPair_CcInLastLine)
        {
            WriteTXT("test_cc.txt", "one\ntwo\nthree\nsucc");
            Assert::IsTrue(HasPairAaBbCc("test_cc.txt"));
        }

        TEST_METHOD(TestHasPair_None)
        {
            WriteTXT("test_none.txt", "abc abc\nddd eee\n");
            Assert::IsFalse(HasPairAaBbCc("test_none.txt"));
        }

        TEST_METHOD(TestHasPair_AcrossLines)
        {
            // 'a' в кінці одного рядка і 'a' на початку наступного -- НЕ сусідні символи
            WriteTXT("test_lines.txt", "xxa\naxx\n");
            Assert::IsFalse(HasPairAaBbCc("test_lines.txt"));
        }

        TEST_METHOD(TestHasPair_EmptyFile)
        {
            WriteTXT("test_empty.txt", "");
            Assert::IsFalse(HasPairAaBbCc("test_empty.txt"));
        }

        TEST_METHOD(TestHasPair_NoFile)
        {
            Assert::IsFalse(HasPairAaBbCc("no_such_file_11_1.txt"));
        }
    };
}
