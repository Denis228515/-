#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
int countEven(const int arr[], int size);
void printArray(const int arr[], int size);
void inputArray(int arr[], int size);

int main() {
    // Настройка кодировки консоли для кириллицы
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int size;
    cout << "Введите количество элементов массива: ";
    cin >> size;

    if (size <= 0) {
        cout << "Размер массива должен быть положительным." << endl;
        return 1;
    }

    // Выделяем динамический массив под нужный размер
    int* arr = new int[size];

    // Ввод и вывод массива через функции
    inputArray(arr, size);
    cout << "Введённый массив: ";
    printArray(arr, size);

    // Вызов функции подсчёта чётных элементов
    int evenCount = countEven(arr, size);
    cout << "Количество чётных элементов: " << evenCount << endl;

    // Освобождаем память
    delete[] arr;

    return 0;
}

// Функция подсчёта чётных элементов массива
// const — массив только для чтения, size — его размер
int countEven(const int arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] % 2 == 0) {
            count++;
        }
    }
    return count;
}

// Функция ввода массива с клавиатуры
void inputArray(int arr[], int size) {
    cout << "Введите " << size << " целых чисел:" << endl;
    for (int i = 0; i < size; i++) {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }
}

// Функция вывода массива
void printArray(const int arr[], int size) {
    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
}
