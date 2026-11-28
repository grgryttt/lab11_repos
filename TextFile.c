/* файл реалізації -- допоміжні дії з текстовим файлом */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include "TextFile.h"

int FileExists(const char* fname)
{
    FILE* f = fopen(fname, "r");      /* спроба відкрити файл для читання */
    if (f == NULL)
        return 0;
    fclose(f);
    return 1;
}

int PrintTXT(const char* fname)
{
    FILE* f = fopen(fname, "r");      /* відкрили файл для читання */
    int c;
    int line = 0;                     /* номер поточного логічного рядка */
    int atStart = 1;                  /* чи ми на початку нового рядка */

    if (f == NULL)
        return 0;

    while ((c = fgetc(f)) != EOF)     /* послідовне читання символів файлу */
    {
        if (atStart)
        {
            printf("%3d: ", ++line);
            atStart = 0;
        }
        putchar(c);
        if (c == '\n')
            atStart = 1;
    }
    if (line == 0)
        printf("  (файл порожній)");
    else if (!atStart)
        printf("\n");                 /* остання строка без символу '\n' */

    fclose(f);
    return 1;
}
