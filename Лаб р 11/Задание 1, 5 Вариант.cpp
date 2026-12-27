#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототип функции
void makeAbsolute(int* ptr);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int number;
    cout << "Введите целое число: ";
    cin >> number;

    cout << "Исходное значение: " << number << endl;
    cout << "Адрес переменной: " << &number << endl;

    // Передаём в функцию адрес переменной number
    makeAbsolute(&number);

    cout << "После makeAbsolute: " << number << endl;

    return 0;
}

// Определение функции
// ptr — указатель на переменную из main
void makeAbsolute(int* ptr) {
    // Всегда проверяем указатель перед разыменованием
    if (ptr != nullptr) {
        if (*ptr < 0) {
            *ptr = -*ptr; // меняем знак непосредственно в исходной переменной
        }
    }
}
