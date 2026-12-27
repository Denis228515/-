#include <iostream>
#include <string>
#include <vector>
#include <iomanip>   // для setprecision
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

class Student {
private:
    // Закрытые поля — доступны только внутри класса (инкапсуляция)
    string name;
    int age;
    vector<double> grades; // список оценок

public:
    // Конструктор по умолчанию
    Student() {
        name = "Неизвестно";
        age = 0;
    }

    // Конструктор с параметрами
    Student(const string& name, int age) {
        this->name = name;
        setAge(age);
    }

    // ==================== СЕТТЕРЫ ====================
    void setName(const string& name) {
        if (!name.empty()) {
            this->name = name;
        }
    }

    void setAge(int age) {
        // Простая проверка корректности возраста
        if (age >= 0 && age <= 120) {
            this->age = age;
        }
        else {
            cout << "Ошибка: некорректный возраст (" << age << "). Установлен 0." << endl;
            this->age = 0;
        }
    }

    // ==================== ГЕТТЕРЫ ====================
    string getName() const {
        return name;
    }

    int getAge() const {
        return age;
    }

    const vector<double>& getGrades() const {
        return grades;
    }

    // ==================== ДОПОЛНИТЕЛЬНАЯ ЛОГИКА ====================
    // Добавление оценки с проверкой диапазона (0..100)
    void addGrade(double grade) {
        if (grade >= 0.0 && grade <= 100.0) {
            grades.push_back(grade);
        }
        else {
            cout << "Ошибка: оценка " << grade
                << " вне допустимого диапазона [0; 100]." << endl;
        }
    }

    // Средний балл (если оценок нет — возвращает 0.0)
    double getAverage() const {
        if (grades.empty()) {
            return 0.0;
        }

        double sum = 0.0;
        for (double g : grades) {
            sum += g;
        }
        return sum / grades.size();
    }

    // Вывод информации о студенте
    void print() const {
        cout << "Студент: " << name
            << " | Возраст: " << age << endl;

        cout << "Оценки (" << grades.size() << "): ";
        if (grades.empty()) {
            cout << "нет";
        }
        else {
            for (double g : grades) {
                cout << g << " ";
            }
        }
        cout << endl;

        cout << fixed << setprecision(2)
            << "Средний балл: " << getAverage() << endl;
    }
};

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // 1. Создание объекта с помощью конструктора с параметрами
    Student s1("Головко Денис", 18);

    // 2. Добавление оценок
    s1.addGrade(90);
    s1.addGrade(85.5);
    s1.addGrade(100);

    // Попытка добавить некорректную оценку (проверка логики)
    s1.addGrade(150); // будет отклонена

    // 3. Вывод информации
    cout << "=== Информация о студенте s1 ===" << endl;
    s1.print();

    // 4. Использование геттеров
    cout << "\nЧерез геттеры:" << endl;
    cout << "Имя: " << s1.getName() << endl;
    cout << "Возраст: " << s1.getAge() << endl;
    cout << "Средний балл: " << s1.getAverage() << endl;

    // 5. Создание второго объекта и работа с сеттерами
    Student s2;
    s2.setName("Иванов Иван");
    s2.setAge(19);
    s2.addGrade(75);
    s2.addGrade(80);

    cout << "\n=== Информация о студенте s2 ===" << endl;
    s2.print();

    // 6. Студент без оценок
    Student s3("Петров Пётр", 20);
    cout << "\n=== Студент без оценок ===" << endl;
    s3.print();

    // Демонстрация инкапсуляции:
    // s1.age = 25;      // ОШИБКА компиляции: age — private
    // s1.grades.push_back(10); // ОШИБКА: grades — private

    return 0;
}
