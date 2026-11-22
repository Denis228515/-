#include <iostream>
#include <windows.h>
#include <cmath>
#include <iomanip>
using namespace std;
int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	double a, b, h; // a - начало интервала, b - конец, h - шаг
	cout << "Введите начало интервала a: ";
	cin >> a;
	cout << "Введите конец интервала b: ";
	cin >> b;
	cout << "Введите шаг h: ";
	cin >> h;
	if (a > b) { // Проверка корректности ввода
		cout << "Ошибка: начало интервала не может быть больше конца!" << endl;
		return 1;
	}
	if (h <= 0) {
		cout << "Ошибка: шаг не может быть отрицательным или равным 0!" << endl;
		return 1;
	}
	cout << "=========================" << endl; // Вывод шапки таблицы
	cout << "   x      |   y=ln(x)  " << endl;
	cout << "=========================" << endl;
	cout << fixed << setprecision(4); // Настройка форматирования вывода
	int negativecount = 0;
	for (double x = a; x <= b + 1e-9; x += h) { // Цикл табуляции: от a до b с шагом h
		if (x <= 0) {
			cout << "Ошибка! x>0 должен быть" << endl;
			continue;
		}
		double y = log(x); // вычисляем значение функции
		cout << setw(8) << x << "|" << setw(12) << y << endl;
		if (y < 0) { //Количество отрицательных значений
			negativecount++;
		}
	}
	cout << "=========================" << endl;
	cout << "Количество отрицательных значений функции: " << negativecount << endl;
	return 0;
}
