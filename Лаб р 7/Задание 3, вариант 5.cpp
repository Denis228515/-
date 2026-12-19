#include <iostream>
#include <windows.h>
#include <iomanip>
#include <cstdlib>
#include <ctime>
using namespace std;
int main() {
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	const int N = 4;
	int matrix[N][N]; // Исходная матрица
	int rotated[N][N]; // Матрица после поворота на 90
	// Заполнение случайными числами
	srand(static_cast<unsigned>(time(nullptr)));
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			matrix[i][j] = rand() % 101; // Числа от 0 до 100
		}
	}
	// Вывод исходной матрицы
	cout << "Исходная матрица 4х4: " << endl;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cout << setw(6) << matrix[i][j];
		}
		cout << endl;
	}
	// Поворот на 90
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			rotated[j][N - 1 - i] = matrix[i][j];
		}
	}
	// Матрица, повернутая на 90
	cout << "Матрица, повернутая на 90: " << endl;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < N; j++) {
			cout << setw(6) << rotated[i][j];
		}
		cout << endl;
	}
	return 0;
}
