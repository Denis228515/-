#include <iostream>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
void fillArray(int* arr, int size, int minVal, int maxVal);
void printArray(const int* arr, int size);
void swapPointers(int* a, int* b);
void bubbleSort(int* arr, int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned>(time(nullptr)));

    const int SIZE = 10;
    int arr[SIZE];

    // 1. Заполнение массива через указатель
    fillArray(arr, SIZE, 1, 50);

    cout << "Исходный массив:        ";
    printArray(arr, SIZE);

    // 2. Сортировка пузырьком через указатели
    bubbleSort(arr, SIZE);

    cout << "Отсортированный массив: ";
    printArray(arr, SIZE);

    return 0;
}

// Заполнение массива случайными числами через указатель
void fillArray(int* arr, int size, int minVal, int maxVal) {
    if (arr == nullptr || size <= 0) return;

    for (int* p = arr; p < arr + size; p++) {
        *p = minVal + rand() % (maxVal - minVal + 1);
    }
}

// Вывод массива через указатель (const — массив не изменяется)
void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) return;

    for (const int* p = arr; p < arr + size; p++) {
        cout << *p << " ";
    }
    cout << endl;
}

// Обмен значений двух элементов через указатели
void swapPointers(int* a, int* b) {
    if (a == nullptr || b == nullptr) return;

    int temp = *a; // сохраняем значение по адресу a
    *a = *b;       // в a записываем значение по адресу b
    *b = temp;     // в b записываем сохранённое значение
}

// Сортировка массива пузырьком по возрастанию через указатели
void bubbleSort(int* arr, int size) {
    if (arr == nullptr || size <= 1) return;

    // Внешний цикл: количество проходов
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false; // флаг: были ли обмены на проходе

        // Внутренний цикл через движущийся указатель p
        // Каждый проход сокращает неотсортированную часть на 1 элемент справа
        for (int* p = arr; p < arr + size - 1 - i; p++) {
            // Сравниваем текущий элемент *p и следующий *(p + 1)
            if (*p > *(p + 1)) {
                swapPointers(p, p + 1); // передаём адреса соседних элементов
                swapped = true;
            }
        }

        // Если обменов не было — массив уже отсортирован
        if (!swapped) break;
    }
}
