/* файл реалізації -- пошук символів у текстовому файлі */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "Search.h"

int IsPairAaBbCc(const char x, const char y)
{
    return x == y && (x == 'a' || x == 'b' || x == 'c');
}

int HasPairAaBbCc(const char* fname)
{
    FILE* f = fopen(fname, "r");      /* відкрили файл для читання */
    int c;
    int prev = EOF;                   /* попередній символ у поточному рядку (EOF -- його ще немає) */
    int found = 0;

    if (f == NULL)
        return 0;

    while (!found && (c = fgetc(f)) != EOF)     /* послідовний перегляд символів файлу */
    {
        if (c == '\n')
            prev = EOF;               /* новий рядок -- сусіднього символу ліворуч немає */
        else
        {
            if (prev != EOF && IsPairAaBbCc((char)prev, (char)c))
                found = 1;            /* пару знайдено -- далі шукати не треба */
            prev = c;
        }
    }

    fclose(f);
    return found;
}
