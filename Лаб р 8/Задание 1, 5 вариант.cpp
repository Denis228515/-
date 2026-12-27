#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    // Настройка кодировки консоли для корректного ввода/вывода кириллицы
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    string s;
    cout << "Введите строку: ";
    getline(cin, s); // читаем строку целиком, включая пробелы

    cout << "Строка в обратном порядке: ";

    // Идём от последнего символа к нулевому
    for (int i = static_cast<int>(s.length()) - 1; i >= 0; --i) {
        cout << s[i];
    }

    cout << endl;
    return 0;
}
