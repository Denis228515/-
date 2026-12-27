#include <iostream>
#include <string>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Определение класса Student
class Student {
public:
    // Открытые поля (данные объекта)
    string name;   // имя студента
    int age;       // возраст
    double grade;  // средний балл

    // Метод для установки значений полей
    void set(string name, int age, double grade) {
        this->name = name;   // this->name — поле класса, name — параметр
        this->age = age;
        this->grade = grade;
    }

    // Метод для вывода информации о студенте
    void print() {
        cout << "Студент: " << name
            << " | Возраст: " << age
            << " | Средний балл: " << grade << endl;
    }
};

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1. Создание объектов класса Student
    Student s1;
    Student s2;

    // 2. Установка значений через метод set()
    s1.set("Головко Денис", 18, 4.8);
    s2.set("Иванов Иван", 19, 4.2);

    // 3. Вывод информации через метод print()
    cout << "=== Информация о студентах ===" << endl;
    s1.print();
    s2.print();

    // 4. Демонстрация прямого доступа к открытым (public) полям
    cout << "\n=== Прямой доступ к полям ===" << endl;
    cout << "Имя первого студента: " << s1.name << endl;

    s1.age = 19;       // напрямую меняем открытое поле
    s1.grade = 5.0;
    cout << "После изменения полей s1:" << endl;
    s1.print();

    // 5. Массив объектов
    cout << "\n=== Массив студентов ===" << endl;
    Student group[3];
    group[0].set("Антонова Анна", 18, 4.9);
    group[1].set("Бабаян Артём", 18, 4.5);
    group[2].set("Бахов Тамерлан", 19, 4.3);

    for (int i = 0; i < 3; i++) {
        group[i].print();
    }

    return 0;
}
