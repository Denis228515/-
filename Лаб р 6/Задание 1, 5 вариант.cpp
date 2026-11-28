#include <iostream>
#include <iomanip>
#include <windows.h>
using namespace std;
int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	const int SIZE = 10;
	int arr[SIZE];
	// ========== ЗАПОЛНЕНИЕ МАССИВА ==========
	cout << "Введите " << SIZE << " целых чисел:" << endl;
	for (int i = 0; i < SIZE; i++) {
		cout << "arr[" << i << "]:";
		cin >> arr[i];
	}
	// ========== ВЫВОД МАССИВА ==========
	cout << "\nВведенный массив: " << endl;
	for (int i = 0; i < SIZE; i++) {
		cout << setw(4) << arr[i];
	}
	cout << endl;
	// Подсчёт чётных чисел
	int evenCount = 0;
	for (int i = 0; i < SIZE; i++) {
		if (arr[i] % 2 == 0) {
			evenCount++;
		}
	}
	cout << "Количество четных элментов = " << evenCount << endl;
	return 0;
}
