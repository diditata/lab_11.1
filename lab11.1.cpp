#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <string>
#include "Windows.h"

using namespace std;

bool HasSQorQS(const char* fname)
{
    ifstream fin(fname);            // відкриваємо файл
    if (!fin.is_open())
        throw runtime_error("Не вдалося відкрити файл");

    string s;
    while (getline(fin, s))         // читаємо рядок
    {
        for (size_t i = 0; i + 1 < s.length(); i++)
        {
            if ((s[i] == 'S' && s[i + 1] == 'Q') ||
                (s[i] == 'Q' && s[i + 1] == 'S'))
            {
                return true;       // знайшли пару
            }
        }
    }
    return false;                   // пара не знайдена
}

// Функція для виведення файлу на екран (для перевірки)
void PrintTXT(const char* fname)
{
    ifstream fin(fname);
    string s;
    while (getline(fin, s))
    {
        cout << s << endl;
    }
    cout << endl;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    char fname[100];
    cout << "Enter file name: ";
    cin >> fname;
    try
    {
        cout << "Вміст файлу " << fname << ":\n\n";
        PrintTXT(fname);           // показуємо вміст файлу

        bool found = HasSQorQS(fname);

        if (found)
            cout << "У файлі є пара 'SQ' або 'QS'." << endl;
        else
            cout << "У файлі немає пари 'SQ' або 'QS'." << endl;
    }
    catch (const exception& ex)
    {
        cout << "Помилка: " << ex.what() << endl;
    }

    return 0;
}
