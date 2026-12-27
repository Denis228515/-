#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототип функции подсчёта чётных элементов
int countEven(const int* arr, int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    // Проверка корректности размера
    if (size <= 0) {
        cout << "Ошибка: размер массива должен быть положительным!" << endl;
        return 1;
    }

    // ==================== ВЫДЕЛЕНИЕ ДИНАМИЧЕСКОЙ ПАМЯТИ ====================
    // Размер массива известен только во время выполнения программы
    int* arr = new int[size];

    // ==================== ВВОД ЭЛЕМЕНТОВ ====================
    cout << "Введите " << size << " целых чисел:" << endl;
    for (int i = 0; i < size; i++) {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }

    // ==================== ВЫВОД МАССИВА ====================
    cout << "\nВведённый массив: [";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]" << endl;

    // ==================== ПОДСЧЁТ ЧЁТНЫХ ЭЛЕМЕНТОВ ====================
    int evenCount = countEven(arr, size);
    cout << "Количество чётных элементов: " << evenCount << endl;

    // ==================== ОСВОБОЖДЕНИЕ ПАМЯТИ ====================
    delete[] arr;   // обязательно delete[] для массивов!
    arr = nullptr;  // хорошая практика: обнуляем указатель

    return 0;
}

// Функция подсчёта чётных элементов динамического массива
// const int* arr — массив только для чтения (функция его не изменяет)
int countEven(const int* arr, int size) {
    if (arr == nullptr || size <= 0) {
        return 0;
    }

    int count = 0;
    for (int i = 0; i < size; i++) {
        // Чётное число — то, что делится на 2 без остатка
        // (в C++ работает и для отрицательных чётных, например -4 % 2 == 0)
        if (arr[i] % 2 == 0) {
            count++;
        }
    }
    return count;
}
