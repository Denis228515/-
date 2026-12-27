#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

class MyVector {
private:
    int* data;      // указатель на динамический массив
    int size;       // текущее количество элементов
    int capacity;   // вместимость (сколько элементов может хранить без перевыделения)

    // Изменение вместимости (перевыделение памяти)
    void resize(int newCapacity) {
        int* newData = new int[newCapacity];

        // Копируем существующие элементы
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }

        // Освобождаем старую память
        delete[] data;

        data = newData;
        capacity = newCapacity;
    }

public:
    // Конструктор
    MyVector(int initialCapacity = 2) {
        if (initialCapacity < 1) initialCapacity = 1;
        data = new int[initialCapacity];
        size = 0;
        capacity = initialCapacity;
    }

    // Конструктор копирования (глубокая копия)
    MyVector(const MyVector& other) {
        size = other.size;
        capacity = other.capacity;
        data = new int[capacity];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    // Деструктор — освобождает память
    ~MyVector() {
        delete[] data;
        data = nullptr;
    }

    // Добавление элемента в конец
    void push_back(int value) {
        if (size == capacity) {
            resize(capacity * 2); // увеличиваем вместимость в 2 раза
        }
        data[size] = value;
        size++;
    }

    // Удаление последнего элемента
    void pop_back() {
        if (size > 0) {
            size--; // просто уменьшаем размер; ячейка остаётся в выделенном буфере
        }
    }

    // Вставка элемента по индексу (0 <= index <= size)
    void insert(int index, int value) {
        if (index < 0 || index > size) {
            cout << "Ошибка: неверный индекс для insert!" << endl;
            return;
        }

        if (size == capacity) {
            resize(capacity * 2);
        }

        // Сдвигаем элементы вправо, начиная с конца
        for (int i = size; i > index; i--) {
            data[i] = data[i - 1];
        }

        data[index] = value;
        size++;
    }

    // Удаление элемента по индексу (0 <= index < size)
    void erase(int index) {
        if (index < 0 || index >= size) {
            cout << "Ошибка: неверный индекс для erase!" << endl;
            return;
        }

        // Сдвигаем элементы влево
        for (int i = index; i < size - 1; i++) {
            data[i] = data[i + 1];
        }

        size--;
    }

    // Доступ по индексу для чтения/записи
    int& operator[](int index) {
        return data[index];
    }

    // Константный доступ по индексу
    const int& operator[](int index) const {
        return data[index];
    }

    int getSize() const { return size; }
    int getCapacity() const { return capacity; }

    // Вывод содержимого
    void print() const {
        cout << "[";
        for (int i = 0; i < size; i++) {
            cout << data[i];
            if (i < size - 1) cout << ", ";
        }
        cout << "] (size=" << size << ", capacity=" << capacity << ")" << endl;
    }
};

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    MyVector vec;
    cout << "Создан пустой вектор:" << endl;
    vec.print();

    // 1. push_back
    cout << "\n--- push_back(10, 20, 30) ---" << endl;
    vec.push_back(10);
    vec.push_back(20);
    vec.push_back(30);
    vec.print();

    // 2. insert
    cout << "\n--- insert(1, 15) ---" << endl;
    vec.insert(1, 15); // [10, 15, 20, 30]
    vec.print();

    cout << "\n--- insert(0, 5) ---" << endl;
    vec.insert(0, 5);  // [5, 10, 15, 20, 30]
    vec.print();

    // 3. pop_back
    cout << "\n--- pop_back() ---" << endl;
    vec.pop_back();    // удаляет 30
    vec.print();

    // 4. erase
    cout << "\n--- erase(2) ---" << endl;
    vec.erase(2);      // удаляет 15 -> [5, 10, 20]
    vec.print();

    // 5. Демонстрация перевыделения памяти при большом количестве push_back
    cout << "\n--- Добавление 10 элементов подряд ---" << endl;
    for (int i = 100; i < 110; i++) {
        vec.push_back(i);
    }
    vec.print();

    // 6. Обращение по индексу
    cout << "\nПервый элемент: " << vec[0] << endl;
    cout << "Последний элемент: " << vec[vec.getSize() - 1] << endl;

    return 0;
}
