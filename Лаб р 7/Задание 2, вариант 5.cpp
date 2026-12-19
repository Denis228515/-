#include <iostream>
#include <windows.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	// Объявление матрицы
	const int ROWS = 3;
	const int COLS = 6;
	int matrix[ROWS][COLS];
	// Запонение случайными числами 10..99
	srand(static_cast<unsigned>(time(nullptr)));
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			matrix[i][j] = 10 + rand() % 90;
		}
	}
	// Вывод матрицы
	cout << "Матрица " << ROWS << "х" << COLS << ":" << endl;
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			cout << setw(6) << matrix[i][j];
		}
		cout << endl;
	}
	// Подсчет четных и нечетных
	int evenCount = 0;
	int oddCount = 0;
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			if (matrix[i][j] % 2 == 0) {
				evenCount++;
			}
			else {
				oddCount++;
			}
		}
	}
	// Вывод результата
	cout << "Количество четных элементов: " << evenCount << endl;
	cout << "Количество нечетных элементов: " << oddCount << endl;
	return 0;
}
