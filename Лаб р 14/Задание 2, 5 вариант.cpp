#include <iostream>
#include <string>
#include <iomanip>   // для setprecision
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

class Student {
private:
    string name;
    int age;
    double* grades; // динамический массив оценок
    int count;      // текущее количество оценок
    int capacity;   // вместимость массива

    // Вспомогательный метод изменения размера динамического массива
    void resize(int newCapacity) {
        double* newGrades = new double[newCapacity];
        for (int i = 0; i < count; i++) {
            newGrades[i] = grades[i];
        }
        delete[] grades;
        grades = newGrades;
        capacity = newCapacity;
    }

public:
    // 1. Конструктор по умолчанию
    Student() : name("Неизвестно"), age(0), count(0), capacity(2) {
        grades = new double[capacity];
        cout << "Student() [по умолчанию] создан" << endl;
    }

    // 2. Параметризованный конструктор
    Student(const string& name, int age)
        : name(name), age(age), count(0), capacity(2) {
        grades = new double[capacity];
        cout << "Student(\"" << name << "\", " << age
            << ") [параметризованный] создан" << endl;
    }

    // 3. Конструктор копирования (ГЛУБОКАЯ КОПИЯ динамического массива)
    Student(const Student& other)
        : name(other.name), age(other.age),
        count(other.count), capacity(other.capacity) {

        // Выделяем НОВУЮ память под копию массива
        grades = new double[capacity];
        for (int i = 0; i < count; i++) {
            grades[i] = other.grades[i];
        }

        cout << "Student(const Student&) [копирование]: скопирован \""
            << name << "\" (массив оценок скопирован в новую память)" << endl;
    }

    // 4. Деструктор — освобождает динамическую память
    ~Student() {
        cout << "~Student(): \"" << name << "\" уничтожен, память оценок освобождена" << endl;
        delete[] grades;
        grades = nullptr;
    }

    // Добавление оценки с динамическим расширением при необходимости
    void addGrade(double grade) {
        if (grade < 0.0 || grade > 100.0) {
            cout << "Ошибка: оценка " << grade << " вне диапазона [0; 100]" << endl;
            return;
        }

        if (count == capacity) {
            resize(capacity * 2); // динамическое изменение размера
        }
        grades[count] = grade;
        count++;
    }

    // Средний балл
    double getAverage() const {
        if (count == 0) return 0.0;
        double sum = 0.0;
        for (int i = 0; i < count; i++) {
            sum += grades[i];
        }
        return sum / count;
    }

    // Геттер для демонстрации адреса динамического массива
    const double* getGradesPtr() const {
        return grades;
    }

    // Вывод информации
    void print() const {
        cout << "Студент: " << name
            << " | Возраст: " << age << endl;

        cout << "Оценки (" << count << "): ";
        if (count == 0) {
            cout << "нет";
        }
        else {
            for (int i = 0; i < count; i++) {
                cout << grades[i] << " ";
            }
        }
        cout << endl;

        cout << fixed << setprecision(2)
            << "Средний балл: " << getAverage()
            << " | Адрес массива оценок: " << grades << endl;
    }
};

// Функция для демонстрации вызова конструктора копирования при передаче по значению
void printByValue(Student s) {
    cout << "--- Внутри printByValue (копия объекта) ---" << endl;
    s.print();
    cout << "--- Выход из printByValue (деструктор копии) ---" << endl;
}

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== 1. Создание исходного объекта ===" << endl;
    Student s1("Головко Денис", 18);
    s1.addGrade(90);
    s1.addGrade(85.5);
    s1.addGrade(100);
    s1.print();

    cout << "\n=== 2. Вызов конструктора копирования ===" << endl;
    Student s2 = s1; // вызов конструктора копирования
    s2.print();

    cout << "\n=== 3. Проверка глубокого копирования ===" << endl;
    cout << "Адрес массива s1: " << s1.getGradesPtr() << endl;
    cout << "Адрес массива s2: " << s2.getGradesPtr() << endl;
    cout << "(Адреса должны быть РАЗНЫМИ — это глубокая копия!)" << endl;

    // Изменяем s1 — s2 не должен измениться
    s1.addGrade(50);
    cout << "\nПосле добавления оценки 50 в s1:" << endl;
    cout << "s1: "; s1.print();
    cout << "s2: "; s2.print();

    cout << "\n=== 4. Передача объекта по значению (вызов копирования) ===" << endl;
    printByValue(s2);

    cout << "\n=== 5. Конец main (вызов деструкторов) ===" << endl;
    return 0;
}
