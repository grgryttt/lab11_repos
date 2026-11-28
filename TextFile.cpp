// файл реалізації -- допоміжні дії з текстовим файлом

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include "TextFile.h"

using namespace std;

bool FileExists(const char* fname)
{
    ifstream fin(fname);          // спроба відкрити файл для читання
    return fin.is_open();
}

bool PrintTXT(const char* fname)
{
    ifstream fin(fname);          // відкрили файл для читання
    if (!fin.is_open())
        return false;

    string s;
    int i = 0;
    while (getline(fin, s))       // послідовно читаємо логічні рядки
        cout << setw(3) << ++i << ": " << s << endl;

    if (i == 0)
        cout << "  (файл порожній)" << endl;
    return true;
}
