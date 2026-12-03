#include <iostream>
#include <iomanip>
#include <cstdlib> // для rand(), srand()
#include <ctime> // для time()
#include <windows.h>
using namespace std;
int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	const int SIZE = 15; // начальный размер массива
	int arr[SIZE + 1]; // +1 место, чтобы было куда вставить
	// Заполнение массива случайными числами от 0 до 100
	srand(static_cast<unsigned>(time(nullptr)));
	for (int i = 0; i < SIZE; i++) {
		arr[i] = rand() % 101;
	}
	// Вывод исходного массива
	cout << "Исходный массив:" << endl;
	for (int i = 0; i < SIZE; i++) {
		cout << setw(4) << arr[i];
	}
	cout << endl;
	// Ввод индекса с проверкой
	int index;
	std::cout << "Введите индекс для вставки (от 0 до " << SIZE << "): ";
	std::cin >> index;
	// Проверка: пользователь ввёл не число
	if (std::cin.fail()) {
		std::cout << "Ошибка: нужно ввести целое число!" << std::endl;
		return 1;
	}
	// Проверка границ: индекс может быть от 0 до SIZE
	if (index < 0 || index > SIZE) {
		std::cout << "Ошибка: индекс должен быть от 0 до " << SIZE << "!" << std::endl;
		return 1;
	}
	// ===== 3. Ввод самого числа с проверкой =====
	int newValue;
	std::cout << "Введите число для вставки (от 0 до 100): ";
	std::cin >> newValue;
	if (std::cin.fail()) {
		std::cout << "Ошибка: нужно ввести целое число!" << std::endl;
		return 1;
	}
	if (newValue < 0 || newValue > 100) {
		std::cout << "Ошибка: число должно быть в диапазоне 0..100!" << std::endl;
		return 1;
	}
	// ===== 4. Вставка: сдвигаем элементы вправо =====
	// Идём с конца массива до нужного индекса.
	// Каждый элемент переносим на одну позицию правее,
	// освобождая место для нового числа.
	for (int i = SIZE; i > index; i--)
		arr[i] = arr[i - 1];
	// Теперь на месте index пусто — записываем новое число
	arr[index] = newValue;
	// ===== 5. Вывод результата =====
	// Размер массива увеличился на 1: стало SIZE + 1 элементов
	std::cout << "Массив после вставки числа " << newValue
		<< " на позицию " << index << ":" << std::endl;
	for (int i = 0; i <= SIZE; i++)
		std::cout << std::setw(4) << arr[i];
	std::cout << std::endl;
	return 0;
}
