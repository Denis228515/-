#include <iostream>
#include <string>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

class Student {
private:
    string name;   // имя студента
    int age;       // возраст
    double grade;  // средний балл

public:
    // 1. Конструктор по умолчанию
    Student() : name("Неизвестно"), age(0), grade(0.0) {
        cout << "Student() [по умолчанию] создан: "
            << name << endl;
    }

    // 2. Параметризованный конструктор (со списком инициализации)
    Student(const string& name, int age, double grade)
        : name(name), age(age), grade(grade) {
        cout << "Student(\"" << name << "\", " << age << ", " << grade
            << ") [параметризованный] создан" << endl;
    }

    // 3. Конструктор копирования
    Student(const Student& other)
        : name(other.name), age(other.age), grade(other.grade) {
        cout << "Student(const Student&) [копирование]: скопирован "
            << name << endl;
    }

    // 4. Деструктор
    ~Student() {
        cout << "~Student() уничтожен: " << name << endl;
    }

    // Метод установки значений
    void set(const string& name, int age, double grade) {
        this->name = name;
        this->age = age;
        this->grade = grade;
    }

    // Метод вывода информации
    void print() const {
        cout << "Студент: " << name
            << " | Возраст: " << age
            << " | Средний балл: " << grade << endl;
    }
};

// Функция для демонстрации передачи объекта по значению (вызовет копирование)
void printByValue(Student s) {
    cout << "Внутри printByValue: ";
    s.print();
}

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== 1. Создание объектов разными конструкторами ===" << endl;

    Student s1;                              // конструктор по умолчанию
    Student s2("Головко Денис", 18, 4.8);    // параметризованный
    Student s3 = s2;                         // конструктор копирования

    cout << "\n=== 2. Вывод объектов ===" << endl;
    s1.print();
    s2.print();
    s3.print();

    cout << "\n=== 3. Передача по значению (копирование) ===" << endl;
    printByValue(s2);

    cout << "\n=== 4. Изменение объекта через set() ===" << endl;
    s1.set("Иванов Иван", 19, 4.2);
    s1.print();

    cout << "\n=== 5. Конец main (деструкторы вызываются автоматически) ===" << endl;

    return 0;
}
