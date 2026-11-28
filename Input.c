/* файл реалізації -- введення даних з контролем помилок */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "Input.h"

/* зчитує рядок із клавіатури у буфер line; при завершенні потоку вводу -- завершує програму;
   символ кінця рядка '\n' з буфера прибирається */
static void ReadLine(const char* prompt, char* line, const int size)
{
    printf("%s", prompt);
    if (fgets(line, size, stdin) == NULL)
    {
        printf("\n");
        exit(EXIT_FAILURE);
    }
    line[strcspn(line, "\r\n")] = '\0';
}

int ReadInt(const char* prompt, const int min, const int max)
{
    char line[64];
    while (1)
    {
        char* end;
        long v;
        ReadLine(prompt, line, (int)sizeof(line));
        v = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) end++;      /* пропускаємо пробіли в кінці */
        if (end != line && *end == '\0' && v >= min && v <= max)
            return (int)v;
        printf("  Помилка! Слід ввести ціле число від %d до %d.\n", min, max);
    }
}

void ReadFileName(const char* prompt, char* name, const int size)
{
    char line[256];
    while (1)
    {
        char* b;
        int len;
        ReadLine(prompt, line, (int)sizeof(line));
        b = line;
        while (*b == ' ' || *b == '\t') b++;              /* без пробілів на початку */
        len = (int)strlen(b);
        while (len > 0 && (b[len - 1] == ' ' || b[len - 1] == '\t')) len--;   /* ... і в кінці */
        if (len > 0 && len < size)
        {
            memcpy(name, b, (size_t)len);
            name[len] = '\0';
            return;
        }
        printf("  Помилка! Ім'я файлу має бути непорожнім і не довшим за %d символів.\n", size - 1);
    }
}
