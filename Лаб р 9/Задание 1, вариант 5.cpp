#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототип функции (объявление до main)
int square(int x);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int number;
    cout << "Введите целое число: ";
    cin >> number;

    // Вызов функции и сохранение результата
    int result = square(number);

    cout << "Квадрат числа " << number << " равен " << result << endl;

    // Демонстрация вызова функции прямо в выражении
    cout << "Квадрат числа 7: " << square(7) << endl;

    return 0;
}
// Определение функции (тело функции)
int square(int x) {
    return x * x;
}
