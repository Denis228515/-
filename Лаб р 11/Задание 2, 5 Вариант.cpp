#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
void fillArray(int* arr, int size, int value);
void printArray(const int* arr, int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    const int SIZE = 10;
    int arr[SIZE];

    int value;
    cout << "Введите значение для заполнения массива: ";
    cin >> value;

    // Заполняем массив через указатель (имя массива передаётся как указатель на 1-й элемент)
    fillArray(arr, SIZE, value);

    // Вывод массива
    cout << "Массив после заполнения: ";
    printArray(arr, SIZE);

    return 0;
}

// Заполняет массив из size элементов значением value через указатель
void fillArray(int* arr, int size, int value) {
    // Проверка на корректность указателя и размера
    if (arr == nullptr || size <= 0) {
        return;
    }

    // Вариант 1: через индекс (arr[i] эквивалентно *(arr + i))
    for (int i = 0; i < size; i++) {
        *(arr + i) = value;
    }

    // Вариант 2: движущимся указателем (эквивалентно)
    // for (int* p = arr; p < arr + size; p++) {
    //     *p = value;
    // }
}

// Вывод массива (const — функция не изменяет элементы)
void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) return;

    for (int i = 0; i < size; i++) {
        cout << *(arr + i) << " ";
    }
    cout << endl;
}
