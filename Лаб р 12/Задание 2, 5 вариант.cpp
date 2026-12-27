#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
void removeZeros(int*& arr, int& size);
void printArray(const int* arr, int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0) {
        cout << "Ошибка: размер массива должен быть положительным!" << endl;
        return 1;
    }

    // Выделение динамической памяти под массив переменного размера
    int* arr = new int[size];

    // Ввод элементов
    cout << "Введите " << size << " целых чисел:" << endl;
    for (int i = 0; i < size; i++) {
        cout << "arr[" << i << "] = ";
        cin >> arr[i];
    }

    // Вывод исходного массива
    cout << "\nИсходный массив: ";
    printArray(arr, size);
    cout << "Текущий размер: " << size << endl;

    // Удаление всех нулевых элементов с изменением размера
    removeZeros(arr, size);

    // Вывод результата
    cout << "\nМассив после удаления нулей: ";
    printArray(arr, size);
    cout << "Новый размер: " << size << endl;

    // Освобождение памяти (если массив ещё существует)
    delete[] arr;
    arr = nullptr;

    return 0;
}

// Удаляет все нулевые элементы, динамически изменяя размер массива.
// arr передаётся по ссылке (int*&), чтобы функция могла изменить
// исходный указатель в main; size передаётся по ссылке, чтобы обновить размер.
void removeZeros(int*& arr, int& size) {
    if (arr == nullptr || size <= 0) return;

    // 1. Подсчитываем количество ненулевых элементов
    int newSize = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] != 0) {
            newSize++;
        }
    }

    // Если нулей нет — перевыделение памяти не требуется
    if (newSize == size) {
        cout << "Нулевых элементов нет — массив не изменён." << endl;
        return;
    }

    // Если все элементы были нулевыми — освобождаем память
    if (newSize == 0) {
        delete[] arr;
        arr = nullptr;
        size = 0;
        return;
    }

    // 2. Выделяем новый динамический массив нужного размера
    int* newArr = new int[newSize];

    // 3. Копируем только ненулевые элементы
    int j = 0;
    for (int i = 0; i < size; i++) {
        if (arr[i] != 0) {
            newArr[j] = arr[i];
            j++;
        }
    }

    // 4. Освобождаем старую память и перенаправляем указатель
    delete[] arr;
    arr = newArr;
    size = newSize;
}

// Вывод динамического массива
void printArray(const int* arr, int size) {
    if (arr == nullptr || size <= 0) {
        cout << "[] (пусто)" << endl;
        return;
    }

    cout << "[";
    for (int i = 0; i < size; i++) {
        cout << arr[i];
        if (i < size - 1) cout << ", ";
    }
    cout << "]" << endl;
}
