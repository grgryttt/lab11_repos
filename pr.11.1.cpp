// Лабораторна робота № 11.1. Пошук символів у текстовому файлі (C++, варіант 30)

#include <iostream>
#include <string>
#ifdef _WIN32
#include <Windows.h>                          // забезпечення відображення кирилиці
#endif
#include "Input.h"
#include "TextFile.h"
#include "Search.h"

using namespace std;

int main()
{
#ifdef _WIN32
    SetConsoleCP(1251);                       // встановлення сторінки win-cp1251 в потік вводу
    SetConsoleOutputCP(1251);                 // встановлення сторінки win-cp1251 в потік виводу
#endif

    string fname = ReadFileName("Введіть ім'я текстового файлу (наприклад, t.txt): ");
    int menuItem;

    do {
        cout << endl << endl << endl;
        cout << "Виберіть дію:" << endl << endl;
        cout << " [1] - змінити ім'я файлу (зараз: " << fname << ")" << endl;
        cout << " [2] - вивід вмісту файлу на екран" << endl;
        cout << " [3] - чи є у файлі пара сусідніх букв \"aa\" або \"bb\" або \"cc\"" << endl << endl;
        cout << " [0] - вихід та завершення роботи програми" << endl << endl;
        menuItem = ReadInt("Введіть значення: ", 0, 3);
        cout << endl << endl << endl;

        switch (menuItem)
        {
        case 1:
            fname = ReadFileName("Введіть ім'я текстового файлу: ");
            break;
        case 2:
            if (!PrintTXT(fname.c_str()))
                cout << "Файл \"" << fname << "\" відкрити не вдалося!" << endl;
            break;
        case 3:
            if (!FileExists(fname.c_str()))
                cout << "Файл \"" << fname << "\" відкрити не вдалося!" << endl;
            else if (HasPairAaBbCc(fname.c_str()))
                cout << "У файлі Є пара сусідніх букв \"aa\" або \"bb\" або \"cc\"." << endl;
            else
                cout << "У файлі НЕМАЄ пари сусідніх букв \"aa\" або \"bb\" або \"cc\"." << endl;
            break;
        case 0:
            break;
        }
    } while (menuItem != 0);

    return 0;
}
