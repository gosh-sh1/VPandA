// Повышенный уровень

#include <iostream>
#include <cstddef>

using namespace std;

template <typename T>
class SharedPointer {
    // Все владельцы объекта используют один счётчик
    T* ptr;
    size_t* count;

    // Только последний владелец освобождает объект и счётчик
    void release() {
        if (count && --(*count) == 0) {
            delete ptr;
            delete count;
            cout << "Объект и счётчик освобождены\n";
        }
    }

public:
    // Пустой указатель не владеет объектом
    SharedPointer() : ptr(nullptr), count(nullptr) {
        cout << "Конструктор по умолчанию\n";
    }

    // Принимаем во владение одиночный объект, созданный через new
    explicit SharedPointer(T* p) : ptr(p), count(nullptr) {
        try {
            if (ptr) count = new size_t(1);
        } catch (...) {
            delete ptr;
            throw;
        }
        cout << "Конструктор с указателем\n";
    }

    // При копировании увеличиваем число владельцев
    SharedPointer(const SharedPointer& other)
        : ptr(other.ptr), count(other.count) {
        if (count) ++(*count);
        cout << "Конструктор копирования\n";
    }

    // При присваивании освобождаем прежний ресурс
    SharedPointer& operator=(const SharedPointer& other) {
        if (this != &other) {
            release();
            ptr = other.ptr;
            count = other.count;
            if (count) ++(*count);
        }
        return *this;
    }

    ~SharedPointer() {
        cout << "Деструктор SharedPointer\n";
        release();
    }

    // Доступ к объекту и числу владельцев
    T* get() const { return ptr; }
    size_t use_count() const { return count ? *count : 0; }
};

int main() {
    // Проверяем пустой указатель и первого владельца
    SharedPointer<int> empty;
    cout << "Пустой указатель, владельцев " << empty.use_count() << '\n';
    SharedPointer<int> a(new int(14));
    cout << "Владельцев " << a.use_count() << '\n';
    {
        // Копия и исходный указатель обращаются к одному числу
        SharedPointer<int> b(a);
        cout << "После копирования " << a.use_count() << '\n';
        *b.get() = 42;
        cout << "Значение через a равно " << *a.get() << '\n';

        // При присваивании прежнее число удаляется
        SharedPointer<int> c(new int(7));
        c = b;
        cout << "После присваивания " << c.use_count() << '\n';
    }
    // После уничтожения b и c остаётся один владелец
    cout << "После выхода из блока " << a.use_count() << '\n';
    return 0;
}