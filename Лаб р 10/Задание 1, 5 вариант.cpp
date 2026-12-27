#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототип функции
// Принимает ссылку на int, поэтому может изменить исходную переменную
void makeAbsolute(int& value);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int number;
    cout << "Введите целое число: ";
    cin >> number;

    cout << "Исходное значение: " << number << endl;

    // Передаём переменную по ссылке
    makeAbsolute(number);

    cout << "После makeAbsolute: " << number << endl;

    return 0;
}

// Определение функции
// value — это ссылка (псевдоним) на переменную из main
void makeAbsolute(int& value) {
    if (value < 0) {
        value = -value; // меняем знак непосредственно в исходной переменной
    }
}
