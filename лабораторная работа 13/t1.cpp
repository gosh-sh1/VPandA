//Варииант 14
//Базовый уровень

#include <iostream>
#include <string>

using namespace std;

class Product {
public:
    string name;   // Название товара
    double price;  // Цена одной единицы
    int quantity;  // Количество

    // Устанавливает данные товара.
    void set(string name, double price, int quantity) {
        this->name = name;
        this->price = price;
        this->quantity = quantity;
    }

    // Выводит данные товара.
    void print() {
        cout << "Название: " << name << endl;
        cout << "Цена: " << price << endl;
        cout << "Количество: " << quantity << endl;
    }

    // Возвращает общую стоимость товара.
    double totalCost() {
        return price * quantity;
    }
};

int main() {
    Product product;

    product.set("Тетрадь", 50, 4);

    product.print();

    cout << "Общая стоимость: "
        << product.totalCost() << endl;

    return 0;
}
