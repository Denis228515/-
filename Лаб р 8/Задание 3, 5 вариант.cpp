#include <iostream>
#include <string>
#include <windows.h>

using namespace std;

int main() {
    // Кодировка 1251, чтобы русские буквы в std::string занимали 1 байт
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    string s;
    cout << "Введите строку: ";
    getline(cin, s); // читаем строку целиком, включая пробелы

    // Массив счётчиков для всех возможных кодов символов (0..255)
    int freq[256] = { 0 };

    // Проходим по строке. unsigned char нужен, чтобы коды >127
    // (русские буквы в 1251) не стали отрицательными индексами
    for (unsigned char c : s) {
        freq[c]++;
    }

    cout << "\n=== Таблица частоты символов ===\n";
    cout << "Символ\tКоличество\n";
    cout << "----------------------\n";

    // Выводим только те символы, которые реально встречались
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            if (i == ' ') {
                cout << "(пробел)\t" << freq[i] << "\n";
            }
            else if (i == '\t') {
                cout << "(таб)\t\t" << freq[i] << "\n";
            }
            else {
                cout << static_cast<char>(i) << "\t\t" << freq[i] << "\n";
            }
        }
    }

    return 0;
}
