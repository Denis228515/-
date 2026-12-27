#include <iostream>
#include <cstdlib>   // rand(), srand()
#include <ctime>     // time()
#include <windows.h> // SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
void fillRandom(int arr[], int size, int minVal, int maxVal);
void printArray(const int arr[], int size);
void bubbleSort(int arr[], int size);
int binarySearch(const int arr[], int size, int target);

int main() {
    // Настройка кодировки консоли для кириллицы
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Инициализация генератора случайных чисел
    srand(static_cast<unsigned>(time(nullptr)));

    const int SIZE = 10;
    int arr[SIZE];

    // 1. Заполнение и вывод исходного массива
    fillRandom(arr, SIZE, 1, 50);
    cout << "Исходный массив: ";
    printArray(arr, SIZE);

    // 2. Сортировка пузырьком
    bubbleSort(arr, SIZE);
    cout << "Отсортированный массив: ";
    printArray(arr, SIZE);

    // 3. Бинарный поиск элемента (работает только по отсортированному массиву!)
    int target;
    cout << "Введите число для поиска: ";
    cin >> target;

    int index = binarySearch(arr, SIZE, target);
    if (index != -1) {
        cout << "Элемент " << target << " найден, индекс: " << index << endl;
    }
    else {
        cout << "Элемент " << target << " не найден." << endl;
    }

    return 0;
}

// Заполнение массива случайными числами в диапазоне [minVal, maxVal]
void fillRandom(int arr[], int size, int minVal, int maxVal) {
    for (int i = 0; i < size; i++) {
        arr[i] = minVal + rand() % (maxVal - minVal + 1);
    }
}

// Вывод массива на экран (const — массив не изменяется)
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

// Сортировка массива пузырьком по возрастанию
void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false; // флаг: были ли обмены на этом проходе
        for (int j = 0; j < size - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                // Меняем соседние элементы местами
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        // Если обменов не было — массив уже отсортирован, можно выйти досрочно
        if (!swapped) {
            break;
        }
    }
}

// Бинарный поиск элемента в отсортированном массиве
// Возвращает индекс элемента или -1, если элемент не найден
int binarySearch(const int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2; // безопасное вычисление середины

        if (arr[mid] == target) {
            return mid; // элемент найден
        }
        else if (arr[mid] < target) {
            left = mid + 1; // ищем в правой половине
        }
        else {
            right = mid - 1; // ищем в левой половине
        }
    }

    return -1; // элемент отсутствует
}
