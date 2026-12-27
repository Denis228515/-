#include <iostream>
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

// Прототипы функций
double evaluatePolyAndDeriv(const double coeffs[], int size, double x, double& derivValue);
void printPolynomial(const double coeffs[], int size);

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int degree;
    cout << "Введите степень полинома (0..9): ";
    cin >> degree;

    if (degree < 0 || degree > 9) {
        cout << "Некорректная степень полинома." << endl;
        return 1;
    }

    const int MAX_TERMS = 10;
    double coeffs[MAX_TERMS];
    int size = degree + 1; // количество коэффициентов: от a0 до an

    cout << "Введите коэффициенты полинома (от a0 до a" << degree << "):" << endl;
    for (int i = 0; i < size; i++) {
        cout << "a[" << i << "] = ";
        cin >> coeffs[i];
    }

    double x;
    cout << "Введите точку x: ";
    cin >> x;

    // Вызов функции:
    // значение полинома возвращается через return,
    // производная записывается в переменную deriv через ссылку
    double deriv = 0.0;
    double value = evaluatePolyAndDeriv(coeffs, size, x, deriv);

    cout << "\nПолином: ";
    printPolynomial(coeffs, size);

    cout << "P(" << x << ") = " << value << endl;
    cout << "P'(" << x << ") = " << deriv << endl;

    return 0;
}

// Функция вычисляет значение полинома и его производную в точке x.
// Параметры:
//   coeffs[] - массив коэффициентов (a0, a1, ..., an)
//   size     - количество коэффициентов (степень + 1)
//   x        - точка, в которой вычисляются значения
//   derivValue - ссылка, через которую возвращается значение производной
// Возвращает: значение полинома P(x)
double evaluatePolyAndDeriv(const double coeffs[], int size, double x, double& derivValue) {
    double value = 0.0;      // значение полинома P(x)
    derivValue = 0.0;        // значение производной P'(x)

    double power = 1.0;      // x^i (текущая степень)
    double prevPower = 1.0;  // x^(i-1) — нужна для производной

    for (int i = 0; i < size; i++) {
        // Добавляем слагаемое a_i * x^i
        value += coeffs[i] * power;

        // Производная от a_i * x^i равна i * a_i * x^(i-1)
        if (i > 0) {
            derivValue += i * coeffs[i] * prevPower;
        }

        // Готовим степени для следующей итерации
        prevPower = power;
        power *= x;
    }

    return value;
}

// Красивый вывод полинома (для наглядности)
// Коэффициенты выводятся в порядке a0 + a1*x + a2*x^2 + ...
void printPolynomial(const double coeffs[], int size) {
    for (int i = 0; i < size; i++) {
        if (i > 0 && coeffs[i] >= 0) {
            cout << " + ";
        }
        else if (i > 0 && coeffs[i] < 0) {
            cout << " - ";
            // Чтобы не выводить два минуса, берём модуль вручную
            // (не используем std::abs, чтобы не подключать <cmath>)
        }

        double c = (i > 0 && coeffs[i] < 0) ? -coeffs[i] : coeffs[i];
        cout << c;

        if (i == 1) cout << "*x";
        else if (i > 1) cout << "*x^" << i;
    }
    cout << endl;
}
