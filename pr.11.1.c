/* Лабораторна робота № 11.1. Пошук символів у текстовому файлі (C, варіант 30) */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#ifdef _WIN32
#include <Windows.h>                          /* забезпечення відображення кирилиці */
#endif
#include "Input.h"
#include "TextFile.h"
#include "Search.h"

#define NAME_SIZE 256                         /* розмір буфера для імені файлу */

int main()
{
    char fname[NAME_SIZE];                    /* ім'я текстового файлу */
    int menuItem;

#ifdef _WIN32
    SetConsoleCP(1251);                       /* встановлення сторінки win-cp1251 в потік вводу */
    SetConsoleOutputCP(1251);                 /* встановлення сторінки win-cp1251 в потік виводу */
#endif

    ReadFileName("Введіть ім'я текстового файлу (наприклад, t.txt): ", fname, NAME_SIZE);

    do {
        printf("\n\n\n");
        printf("Виберіть дію:\n\n");
        printf(" [1] - змінити ім'я файлу (зараз: %s)\n", fname);
        printf(" [2] - вивід вмісту файлу на екран\n");
        printf(" [3] - чи є у файлі пара сусідніх букв \"aa\" або \"bb\" або \"cc\"\n\n");
        printf(" [0] - вихід та завершення роботи програми\n\n");
        menuItem = ReadInt("Введіть значення: ", 0, 3);
        printf("\n\n\n");

        switch (menuItem)
        {
        case 1:
            ReadFileName("Введіть ім'я текстового файлу: ", fname, NAME_SIZE);
            break;
        case 2:
            if (!PrintTXT(fname))
                printf("Файл \"%s\" відкрити не вдалося!\n", fname);
            break;
        case 3:
            if (!FileExists(fname))
                printf("Файл \"%s\" відкрити не вдалося!\n", fname);
            else if (HasPairAaBbCc(fname))
                printf("У файлі Є пара сусідніх букв \"aa\" або \"bb\" або \"cc\".\n");
            else
                printf("У файлі НЕМАЄ пари сусідніх букв \"aa\" або \"bb\" або \"cc\".\n");
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    return 0;
}

