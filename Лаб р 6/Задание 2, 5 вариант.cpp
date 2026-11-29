#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <windows.h>
using namespace std;
int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	const int SIZE = 15;
	int arr[SIZE];
	srand(static_cast<unsigned>(time(nullptr)));
	for (int i = 0; i < SIZE; i++) {
		arr[i] = -100 + rand() % 201;
	}
	cout << "Сгенерированный массив:" << endl;
	for (int i = 0; i < SIZE; i++) {
		cout << setw(5) << arr[i];
		if ((i + 1) % 5 == 0) cout << endl;
	}
	cout << endl;
	int a, b;
	cout << "Введите левую границу a: ";
	cin >> a;
	cout << "Введите правую границу b: ";
	cin >> b;
	int k = 0;
	cout << "Элементы интервала [" << a << ", " << b << "]:" << endl;
	for (int i = 0; i < SIZE; i++) {
		if (arr[i] >= a && arr[i] <= b) {
			cout << setw(5) << arr[i];
			k++;
		}
	}
	cout << endl;
	cout << "Количество элементов в интервале: " << k << endl;
	return 0;
}
