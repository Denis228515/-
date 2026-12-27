#include <iostream>
#include <string>
#include <stdexcept> // std::out_of_range
#include <windows.h> // для SetConsoleCP / SetConsoleOutputCP

using namespace std;

template <typename T>
class Vector {
private:
    T* data;        // указатель на динамический массив
    size_t sz;      // текущее количество элементов
    size_t cap;     // текущая вместимость (выделенная память)

    // Вспомогательный метод изменения вместимости (перевыделение памяти)
    void resize(size_t newCap) {
        T* newData = new T[newCap];
        for (size_t i = 0; i < sz; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        cap = newCap;
    }

public:
    // 1. Конструктор по умолчанию
    Vector() : data(nullptr), sz(0), cap(0) {
        cout << "Vector() [по умолчанию] создан (size=0, cap=0)" << endl;
    }

    // 2. Параметризованный конструктор: count элементов со значением value
    Vector(size_t count, const T& value = T()) : sz(count), cap(count) {
        if (cap > 0) {
            data = new T[cap];
            for (size_t i = 0; i < sz; i++) {
                data[i] = value;
            }
        }
        else {
            data = nullptr;
        }
        cout << "Vector(" << count << ", value) [параметризованный] создан (size="
            << sz << ", cap=" << cap << ")" << endl;
    }

    // 3. Конструктор копирования (ГЛУБОКАЯ КОПИЯ)
    Vector(const Vector& other) : sz(other.sz), cap(other.cap) {
        if (cap > 0) {
            data = new T[cap]; // выделяем НОВУЮ память
            for (size_t i = 0; i < sz; i++) {
                data[i] = other.data[i]; // копируем элементы
            }
        }
        else {
            data = nullptr;
        }
        cout << "Vector(const Vector&) [копирование]: глубокая копия (size="
            << sz << ", cap=" << cap << ")" << endl;
    }

    // 4. Оператор присваивания копированием (дополняет правило трёх)
    Vector& operator=(const Vector& other) {
        if (this == &other) {
            return *this; // защита от самоприсваивания
        }

        delete[] data; // освобождаем старую память

        sz = other.sz;
        cap = other.cap;
        if (cap > 0) {
            data = new T[cap];
            for (size_t i = 0; i < sz; i++) {
                data[i] = other.data[i];
            }
        }
        else {
            data = nullptr;
        }

        cout << "Vector::operator= [присваивание]: глубокая копия (size="
            << sz << ", cap=" << cap << ")" << endl;
        return *this;
    }

    // 5. Деструктор
    ~Vector() {
        cout << "~Vector() уничтожен (size=" << sz << ", cap=" << cap << ")" << endl;
        delete[] data;
        data = nullptr;
    }

    // ==================== МЕТОДЫ ====================
    void push_back(const T& value) {
        if (sz == cap) {
            size_t newCap = (cap == 0) ? 1 : cap * 2;
            resize(newCap);
        }
        data[sz] = value;
        sz++;
    }

    void pop_back() {
        if (sz > 0) {
            sz--;
        }
    }

    // Доступ с проверкой границ
    T& at(size_t index) {
        if (index >= sz) {
            throw out_of_range("Индекс вне диапазона (at)");
        }
        return data[index];
    }

    const T& at(size_t index) const {
        if (index >= sz) {
            throw out_of_range("Индекс вне диапазона (at const)");
        }
        return data[index];
    }

    size_t size() const { return sz; }
    size_t capacity() const { return cap; }
    bool empty() const { return sz == 0; }

    // Указатель на внутренний буфер — для демонстрации глубокого копирования
    const T* dataPtr() const { return data; }

    // Вывод содержимого
    void print() const {
        cout << "[";
        for (size_t i = 0; i < sz; i++) {
            cout << data[i];
            if (i + 1 < sz) cout << ", ";
        }
        cout << "] (size=" << sz << ", capacity=" << cap
            << ", data=" << data << ")" << endl;
    }
};

// Функция для демонстрации вызова конструктора копирования при передаче по значению
void processByValue(Vector<int> v) {
    cout << "--- Внутри processByValue (копия) ---" << endl;
    v.push_back(999);
    v.print();
    cout << "--- Выход из processByValue (деструктор копии) ---" << endl;
}

int main() {
    // Настройка кодировки консоли для корректной работы с кириллицей
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    cout << "=== 1. Создание вектора и работа методов ===" << endl;
    Vector<int> v1;
    v1.push_back(10);
    v1.push_back(20);
    v1.push_back(30);
    v1.print();

    cout << "\nДобавление ещё элементов (проверка роста capacity):" << endl;
    v1.push_back(40);
    v1.push_back(50);
    v1.print();

    cout << "\npop_back():" << endl;
    v1.pop_back();
    v1.print();

    cout << "\nДоступ через at(1): " << v1.at(1) << endl;
    v1.at(1) = 25; // изменение через at()
    v1.print();

    cout << "\n=== 2. Конструктор копирования (глубокая копия) ===" << endl;
    Vector<int> v2 = v1;
    v2.print();

    cout << "\nАдреса буферов:" << endl;
    cout << "v1.data = " << v1.dataPtr() << endl;
    cout << "v2.data = " << v2.dataPtr() << endl;
    cout << "(Адреса РАЗНЫЕ — глубокая копия)" << endl;

    // Изменяем v1 — v2 не должен измениться
    v1.at(0) = 777;
    v1.push_back(888);
    cout << "\nПосле изменения v1:" << endl;
    cout << "v1: "; v1.print();
    cout << "v2: "; v2.print();

    cout << "\n=== 3. Передача по значению (вызов копирования) ===" << endl;
    processByValue(v2);

    cout << "\n=== 4. Оператор присваивания (правило трёх) ===" << endl;
    Vector<int> v3;
    v3.push_back(1);
    v3 = v1; // вызов operator=
    cout << "v3: "; v3.print();

    cout << "\n=== 5. Шаблон с другим типом (string) ===" << endl;
    Vector<string> words(2, "Привет");
    words.push_back("Мир");
    words.print();

    cout << "\n=== 6. Обработка исключения out_of_range ===" << endl;
    try {
        cout << v1.at(100) << endl; // вызовет исключение
    }
    catch (const out_of_range& e) {
        cout << "Поймано исключение: " << e.what() << endl;
    }

    cout << "\n=== 7. Конец main (вызов деструкторов) ===" << endl;
    return 0;
}
