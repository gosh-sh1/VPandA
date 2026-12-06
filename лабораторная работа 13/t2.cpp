//Средний уровень

#include <iostream>
#include <cmath>

using namespace std;

class Complex {
private:
    double re;  // Действительная часть
    double im;  // Мнимая часть

public:
    // Устанавливает действительную и мнимую части числа.
    void set(double re, double im) {
        this->re = re;
        this->im = im;
    }

    // Возвращает действительную часть.
    double getRe() {
        return re;
    }

    // Возвращает мнимую часть.
    double getIm() {
        return im;
    }

    // Выводит комплексное число.
    void print() {
        cout << re;

        if (im < 0) {
            cout << " - " << -im << "i";
        }
        else {
            cout << " + " << im << "i";
        }

        cout << endl;
    }

    // Возвращает сумму текущего числа и other.
    Complex add(const Complex& other) {
        Complex result;

        result.set(
            re + other.re,
            im + other.im
        );

        return result;
    }

    // Возвращает разность текущего числа и other.
    Complex subtract(const Complex& other) {
        Complex result;

        result.set(
            re - other.re,
            im - other.im
        );

        return result;
    }

    // Возвращает произведение текущего числа и other.
    Complex multiply(const Complex& other) {
        Complex result;

        result.set(
            re * other.re - im * other.im,
            re * other.im + im * other.re
        );

        return result;
    }

    // Возвращает модуль комплексного числа.
    double abs() {
        return sqrt(re * re + im * im);
    }
};

int main() {
    Complex first, second;

    first.set(3, 4);
    second.set(1, 2);

    cout << "Первое число: ";
    first.print();

    cout << "Второе число: ";
    second.print();

    Complex sum = first.add(second);
    Complex difference = first.subtract(second);
    Complex product = first.multiply(second);

    cout << "Сумма: ";
    sum.print();

    cout << "Разность: ";
    difference.print();

    cout << "Произведение: ";
    product.print();

    cout << "Модуль первого числа: "
        << first.abs() << endl;

    return 0;
}
