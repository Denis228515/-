#include <iostream>
#include <string>
#include <vector>
#include <cctype>    // isdigit
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

class BigInteger {
private:
    // Закрытые поля (полная инкапсуляция)
    vector<int> digits; // цифры числа, младшие разряды в начале (little-endian)
    int sign;           // знак числа: 1 для положительных/нуля, -1 для отрицательных

    // Удаление ведущих нулей (нормализация)
    void normalize() {
        while (digits.size() > 1 && digits.back() == 0) {
            digits.pop_back();
        }
        // Если число равно нулю, знак всегда +1 (нет "-0")
        if (digits.size() == 1 && digits[0] == 0) {
            sign = 1;
        }
    }

    // Сравнение модулей двух чисел (по цифрам)
    // Возвращает: -1 если |a| < |b|, 0 если равны, 1 если |a| > |b|
    static int compareMagnitude(const vector<int>& a, const vector<int>& b) {
        if (a.size() != b.size()) {
            return (a.size() < b.size()) ? -1 : 1;
        }
        for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i) {
            if (a[i] != b[i]) {
                return (a[i] < b[i]) ? -1 : 1;
            }
        }
        return 0;
    }

    // Сложение модулей (a >= 0, b >= 0)
    static vector<int> addMag(const vector<int>& a, const vector<int>& b) {
        vector<int> result;
        int carry = 0;
        size_t maxSize = max(a.size(), b.size());

        for (size_t i = 0; i < maxSize || carry; ++i) {
            int sum = carry;
            if (i < a.size()) sum += a[i];
            if (i < b.size()) sum += b[i];

            result.push_back(sum % 10);
            carry = sum / 10;
        }
        return result;
    }

    // Вычитание модулей (предполагается |a| >= |b|)
    static vector<int> subMag(const vector<int>& a, const vector<int>& b) {
        vector<int> result;
        int borrow = 0;

        for (size_t i = 0; i < a.size(); ++i) {
            int diff = a[i] - borrow - (i < b.size() ? b[i] : 0);
            if (diff < 0) {
                diff += 10;
                borrow = 1;
            }
            else {
                borrow = 0;
            }
            result.push_back(diff);
        }

        // Убираем ведущие нули
        while (result.size() > 1 && result.back() == 0) {
            result.pop_back();
        }
        return result;
    }

    // Умножение модулей (a >= 0, b >= 0)
    static vector<int> mulMag(const vector<int>& a, const vector<int>& b) {
        vector<int> result(a.size() + b.size(), 0);

        for (size_t i = 0; i < a.size(); ++i) {
            int carry = 0;
            for (size_t j = 0; j < b.size() || carry; ++j) {
                int current = result[i + j] + a[i] * (j < b.size() ? b[j] : 0) + carry;
                result[i + j] = current % 10;
                carry = current / 10;
            }
        }

        while (result.size() > 1 && result.back() == 0) {
            result.pop_back();
        }
        return result;
    }

public:
    // Конструктор по умолчанию: число 0
    BigInteger() : digits(1, 0), sign(1) {}

    // Конструктор из строки с валидацией
    BigInteger(const string& str) {
        digits = { 0 };
        sign = 1;
        set(str);
    }

    // Установка значения из строки с проверкой корректности
    void set(const string& str) {
        if (str.empty()) {
            throw invalid_argument("Ошибка: пустая строка!");
        }

        int pos = 0;
        int newSign = 1;

        // Проверка знака
        if (str[0] == '-') {
            newSign = -1;
            pos = 1;
        }
        else if (str[0] == '+') {
            pos = 1;
        }

        if (pos >= static_cast<int>(str.size())) {
            throw invalid_argument("Ошибка: строка не содержит цифр!");
        }

        // Проверка, что все оставшиеся символы — цифры
        for (int i = pos; i < static_cast<int>(str.size()); ++i) {
            if (!isdigit(static_cast<unsigned char>(str[i]))) {
                throw invalid_argument("Ошибка: недопустимый символ '" + string(1, str[i]) + "'");
            }
        }

        // Заполняем массив цифр в обратном порядке (младшие в начале)
        digits.clear();
        for (int i = static_cast<int>(str.size()) - 1; i >= pos; --i) {
            digits.push_back(str[i] - '0');
        }

        sign = newSign;
        normalize();
    }

    // Геттеры
    int getSign() const { return sign; }
    size_t getDigitsCount() const { return digits.size(); }
    bool isZero() const { return digits.size() == 1 && digits[0] == 0; }

    // Преобразование в строку
    string toString() const {
        string result;
        if (sign == -1 && !isZero()) {
            result += '-';
        }
        for (int i = static_cast<int>(digits.size()) - 1; i >= 0; --i) {
            result += static_cast<char>('0' + digits[i]);
        }
        return result;
    }

    // Вывод числа
    void print() const {
        cout << toString() << endl;
    }

    // Унарный минус
    BigInteger operator-() const {
        BigInteger copy = *this;
        if (!copy.isZero()) {
            copy.sign = -copy.sign;
        }
        return copy;
    }

    // Сложение
    BigInteger operator+(const BigInteger& other) const {
        BigInteger result;

        if (this->sign == other.sign) {
            result.digits = addMag(this->digits, other.digits);
            result.sign = this->sign;
        }
        else {
            int cmp = compareMagnitude(this->digits, other.digits);
            if (cmp == 0) {
                return BigInteger("0");
            }
            else if (cmp > 0) {
                result.digits = subMag(this->digits, other.digits);
                result.sign = this->sign;
            }
            else {
                result.digits = subMag(other.digits, this->digits);
                result.sign = other.sign;
            }
        }

        result.normalize();
        return result;
    }

    // Вычитание (a - b = a + (-b))
    BigInteger operator-(const BigInteger& other) const {
        return *this + (-other);
    }

    // Умножение
    BigInteger operator*(const BigInteger& other) const {
        BigInteger result;
        if (this->isZero() || other.isZero()) {
            return BigInteger("0");
        }

        result.digits = mulMag(this->digits, other.digits);
        result.sign = this->sign * other.sign;
        result.normalize();
        return result;
    }

    // Сравнение: возвращает -1, 0, 1
    int compare(const BigInteger& other) const {
        if (this->sign != other.sign) {
            return (this->sign < other.sign) ? -1 : 1;
        }

        // Если знаки одинаковые, сравниваем модули
        int cmpMag = compareMagnitude(this->digits, other.digits);
        if (this->sign == 1) {
            return cmpMag;
        }
        else {
            return -cmpMag; // для отрицательных всё наоборот
        }
    }

    // Операторы сравнения
    bool operator==(const BigInteger& other) const { return compare(other) == 0; }
    bool operator!=(const BigInteger& other) const { return compare(other) != 0; }
    bool operator<(const BigInteger& other) const { return compare(other) < 0; }
    bool operator>(const BigInteger& other) const { return compare(other) > 0; }
    bool operator<=(const BigInteger& other) const { return compare(other) <= 0; }
    bool operator>=(const BigInteger& other) const { return compare(other) >= 0; }

    // Дружественный оператор вывода
    friend ostream& operator<<(ostream& os, const BigInteger& num) {
        os << num.toString();
        return os;
    }
};

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        cout << "=== Демонстрация класса BigInteger ===" << endl;

        BigInteger a("12345678901234567890");
        BigInteger b("98765432109876543210");
        BigInteger c("-50000000000000000000");

        cout << "a = " << a << endl;
        cout << "b = " << b << endl;
        cout << "c = " << c << endl;

        cout << "\nСложение:" << endl;
        cout << "a + b = " << (a + b) << endl;
        cout << "a + c = " << (a + c) << endl;

        cout << "\nВычитание:" << endl;
        cout << "b - a = " << (b - a) << endl;
        cout << "a - c = " << (a - c) << endl;
        cout << "a - b = " << (a - b) << endl;

        cout << "\nУмножение:" << endl;
        BigInteger small1("12345");
        BigInteger small2("6789");
        cout << "12345 * 6789 = " << (small1 * small2) << endl;
        cout << "a * c = " << (a * c) << endl;

        cout << "\nСравнение:" << endl;
        cout << "a < b: " << (a < b ? "да" : "нет") << endl;
        cout << "b > a: " << (b > a ? "да" : "нет") << endl;
        cout << "a == b: " << (a == b ? "да" : "нет") << endl;
        cout << "c < a: " << (c < a ? "да" : "нет") << endl;

        // Проверка валидации
        cout << "\n=== Проверка валидации ===" << endl;
        try {
            BigInteger bad("12abc");
            cout << bad << endl;
        }
        catch (const invalid_argument& e) {
            cout << "Поймано исключение: " << e.what() << endl;
        }

    }
    catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}
