#include <iostream>
#include <windows.h>
#include <iomanip>
using namespace std;
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	// Объявление матрицы
	const int ROWS = 4;
	const int COLS = 3;
	int matrix[ROWS][COLS];
	// Запонение с клавиатуры
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			cout << "matrix[" << i << "][" << j << "] = ";
			cin >> matrix[i][j];
		}
	}
	// Вывод матрицы
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			cout << setw(6) << matrix[i][j];
		}
		cout << endl;
	}
	// Поиск минимума
	int minVal = matrix[0][0];
	int minRow = 0;
	int minCol = 0;
	for (int i = 0; i < ROWS; i++) {
		for (int j = 0; j < COLS; j++) {
			if (matrix[i][j] < minVal) {
				minVal = matrix[i][j];
				minRow = i;
				minCol = j;
			}
		}
	}
	// Вывод результата
	cout << "Минимальный элемент: matrix [" << minRow << "][" << minCol << "] = " << minVal << endl;
	return 0;
}
