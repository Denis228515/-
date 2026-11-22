#include <iostream>
#include <windows.h>
using namespace std;

int main() {
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    int number = 0;      // введённое число
    bool hasNumber = false; // введено ли число
    int base = 10;       // выбранная система

    while (true) { // цикл меню
        cout << "\n1. Ввести число  2. Выбрать систему  3. Показать во всех системах  0. Выход\n";
        int choice;
        cin >> choice;

        if (cin.fail()) {              // если ввели букву вместо числа
            cin.clear();               // сбрасываем ошибку
            cin.ignore(10000, '\n');   // чистим буфер
            cout << "Ошибка: нужно число!\n";
            continue;                  // меню заново
        }

        switch (choice) {

        case 1: // Ввод числа
            cout << "Введите число (0-255): ";
            cin >> number;
            if (cin.fail()) {          // ввели не число
                cin.clear();
                cin.ignore(10000, '\n');
                cout << "Ошибка: нужно число!\n";
                break;
            }
            if (number < 0 || number > 255)   // проверка границ
                cout << "Ошибка: число должно быть от 0 до 255!\n";
            else
                hasNumber = true;
            break;

        case 2: // Выбор системы (вложенный switch — подменю)
            cout << "1-двоичная  2-восьмеричная  3-десятичная  4-шестнадцатеричная\n";
            cin >> base;
            switch (base) {
            case 1: base = 2;  break;
            case 2: base = 8;  break;
            case 3: base = 10; break;
            case 4: base = 16; break;
            default: base = 10; cout << "Ошибка, оставлена десятичная.\n";
            }
            cout << "Выбрана система с основанием " << base << endl;
            break;

        case 3: // Вывод во всех системах
            if (!hasNumber) {
                cout << "Сначала введите число (пункт 1)!\n";
                break;
            }
            cout << "Десятичная:    " << dec << number << endl;
            cout << "Восьмеричная:  " << oct << number << endl;
            cout << "Шестнадцатер.: " << hex << number << endl;

            cout << "Двоичная:      ";
            for (int bit = 128; bit > 0; bit /= 2) {  // веса разрядов 128..1
                cout << (number & bit ? 1 : 0);       // есть разряд — 1, нет — 0
            }
            cout << endl;
            break;

        case 0: // Выход
            return 0;

        default: // Неверный пункт меню
            cout << "Ошибка: неверный пункт меню!\n";
        }
    }
}
