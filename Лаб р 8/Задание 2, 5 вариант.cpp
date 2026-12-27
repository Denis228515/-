// Лабораторная работа №8. Вариант 5 (средний уровень)
// Задание: заменить все цифры в строке на символ '#'
#include <iostream>
#include <string>
#include <cctype>
#include <windows.h>

using namespace std;

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    string s;
    cout << "Введите строку: ";
    getline(cin, s); // читаем строку целиком, включая пробелы

    string modified = s;
    int replacedCount = 0; // счётчик замен

    // Посимвольный проход по строке с изменением символов (char& c)
    for (char& c : modified) {
        if (isdigit(static_cast<unsigned char>(c))) {
            c = '#';
            replacedCount++;
        }
    }

    cout << "\nИсходная строка:  \"" << s << "\"\n";
    cout << "Изменённая строка: \"" << modified << "\"\n";
    cout << "Заменено цифр: " << replacedCount << "\n";

    return 0;
}
