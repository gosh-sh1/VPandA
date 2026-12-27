//Варииант 14
// Базовый уровень

#include <iostream>
#include <string>

using namespace std;

class Product {
    // Данные о товаре
    string name;
    double price;
    int quantity;

public:
    // Создание товара без параметров и с заданными значениями
    Product() : name("Без названия"), price(0), quantity(0) {
        cout << "Конструктор по умолчанию\n";
    }

    Product(const string& n, double p, int q)
        : name(n), price(p), quantity(q) {
        cout << "Конструктор с параметрами для товара " << name << '\n';
    }

    // Вывод данных и расчёт общей стоимости
    void print() const {
        cout << name << ", " << price << " руб. за шт., "
                  << quantity << " шт., всего " << price * quantity << " руб.\n";
    }

    ~Product() {
        cout << "Деструктор товара " << name << '\n';
    }
};

int main() {
    // Объекты уничтожаются в порядке, обратном созданию
    Product first;
    Product second("Тетрадь", 45.5, 4);
    first.print();
    second.print();
    return 0;
}
