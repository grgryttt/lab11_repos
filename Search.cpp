// файл реалізації -- пошук символів у текстовому файлі

#include <fstream>
#include <string>
#include "Search.h"

using namespace std;

bool IsPairAaBbCc(const char x, const char y)
{
    return x == y && (x == 'a' || x == 'b' || x == 'c');
}

bool HasPairAaBbCc(const char* fname)
{
    ifstream fin(fname);                      // відкрили файл для читання
    if (!fin.is_open())
        return false;

    string s;
    while (getline(fin, s))                   // послідовний перегляд рядків файлу
        for (size_t j = 0; j + 1 < s.size(); j++)   // перегляд пар s[j], s[j+1]
            if (IsPairAaBbCc(s[j], s[j + 1]))
                return true;                  // пару знайдено -- далі шукати не треба

    return false;                             // перегляд закінчено, пари немає
}
