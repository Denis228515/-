#include <iostream>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
int fillAndSum(int arr[], int size, int min, int max, int& minVal, int& maxVal);
void printArray(const int arr[], int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned>(time(nullptr)));

    const int SIZE = 10;
    int arr[SIZE];

    int minVal, maxVal;

    // Функция заполняет массив, возвращает сумму,
    // а минимум и максимум записывает через ссылки
    int sum = fillAndSum(arr, SIZE, 10, 99, minVal, maxVal);

    // Вывод результатов
    cout << "Заполненный массив: ";
    printArray(arr, SIZE);

    cout << "Сумма элементов: " << sum << endl;
    cout << "Минимум: " << minVal << endl;
    cout << "Максимум: " << maxVal << endl;

    return 0;
}

// Заполняет массив случайными числами в диапазоне [min, max]
// Возвращает сумму всех элементов
// minVal и maxVal — ссылки, через них возвращаются минимум и максимум
int fillAndSum(int arr[], int size, int min, int max, int& minVal, int& maxVal) {
    if (size <= 0) {
        minVal = maxVal = 0;
        return 0;
    }

    int sum = 0;

    // Заполняем первый элемент и инициализируем minVal/maxVal
    arr[0] = min + rand() % (max - min + 1);
    sum += arr[0];
    minVal = arr[0];
    maxVal = arr[0];

    // Заполняем остальные элементы и обновляем статистику
    for (int i = 1; i < size; i++) {
        arr[i] = min + rand() % (max - min + 1);
        sum += arr[i];

        if (arr[i] < minVal) minVal = arr[i];
        if (arr[i] > maxVal) maxVal = arr[i];
    }

    return sum;
}

// Вывод массива (const защищает от случайного изменения)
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
