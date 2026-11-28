#include <iostream>
#include <iomanip>
#include <cmath>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

int main() {
    SetConsoleCP(65001); // кодировка ввода — UTF-8
    SetConsoleOutputCP(65001);

    int c;
    do { // меню показывается минимум один раз — поэтому do-while
        cout << "\n1-sin(x) 2-cos(x) 3-x^2+2x+1 4-e^x 5-ln(x) 0-выход: ";
        cin >> c;

        if (cin.fail()) { // защита от букв: снимаем ошибку, чистим буфер
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            c = -1;
        }
        if (c == 0) break;
        if (c < 1 || c > 5) { cout << "Нет такой функции.\n"; continue; }

        double a, b, h;
        cout << "Введите начало интервала a, конец b и шаг h через пробел: ";
        cin >> a >> b >> h;

        if (cin.fail()) { // та же защита для чисел
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка: нужны числа.\n";
            continue;
        }
        if (a > b || h <= 0) { cout << "Ошибка: нужно a <= b и h > 0.\n"; continue; }

        double sum = 0, minY = 0, maxY = 0, xMin = 0, xMax = 0;
        bool first = true; // чтобы инициализировать min/max первым значением

        cout << fixed << setprecision(4);
        cout << "\n   x      |   f(x)\n---------------------\n";

        // 1e-9 — запас на погрешность double: без него последняя точка
        // может "не дойти" до b из-за накопления ошибки при x += h
        for (double x = a; x <= b + 1e-9; x += h) {
            double y = 0;
            bool gap = false; // true — точка разрыва функции
            switch (c) {
            case 1: y = sin(x); break;
            case 2: y = cos(x); break;
            case 3: y = (x + 1) * (x + 1); break;
            case 4: y = exp(x); break;
            case 5: if (x <= 0) gap = true; else y = log(x); break;
            }
            if (gap) { cout << setw(8) << x << "  |  разрыв\n"; continue; }

            cout << setw(8) << x << "  | " << setw(8) << y << "\n";
            sum += y;

            if (first) { minY = maxY = y; xMin = xMax = x; first = false; }
            if (y < minY) { minY = y; xMin = x; }
            if (y > maxY) { maxY = y; xMax = x; }
        }

        cout << "---------------------\n"
            << "Сумма:    " << sum
            << "\nМинимум:  f(" << xMin << ") = " << minY
            << "\nМаксимум: f(" << xMax << ") = " << maxY << "\n";
    } while (true);

    cout << "Программа завершена.\n";
    return 0;
}
