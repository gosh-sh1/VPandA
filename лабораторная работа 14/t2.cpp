// Средний уровень

#include <iostream>

using namespace std;

class Temperature {
    // Температура в градусах Цельсия
    double celsius;

public:
    // Начальная температура
    Temperature() : celsius(0) {
        cout << "Конструктор по умолчанию\n";
    }

    explicit Temperature(double value) : celsius(value) {
        cout << "Конструктор с параметром " << celsius << '\n';
    }

    // Копируем значение из другого объекта
    Temperature(const Temperature& other) : celsius(other.celsius) {
        cout << "Конструктор копирования " << celsius << '\n';
    }

    // Изменение и вывод температуры
    void increase(double delta) { celsius += delta; }
    void print() const { cout << celsius << " °C\n"; }

    ~Temperature() {
        cout << "Деструктор " << celsius << '\n';
    }
};

// При передаче по значению создаётся копия исходного объекта
Temperature warmed(Temperature t) {
    t.increase(5);
    cout << "Возвращаем изменённую температуру\n";
    return t;
}

int main() {
    // Явный вызов конструктора копирования
    Temperature zero;
    Temperature original(18.5);
    Temperature copy(original);

    // Копирование при передаче и возврате из функции
    Temperature result = warmed(copy);
    cout << "Исходная температура ";
    original.print();
    cout << "Копия до нагрева ";
    copy.print();
    cout << "После нагрева ";
    result.print();
    return 0;
}