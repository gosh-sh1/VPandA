//Повышенный уровень

#include <iostream>

using namespace std;

class Cache {
private:
    // Одна запись кэша.
    class Entry {
    public:
        int key;    // Ключ
        int value;  // Значение
    };

    Entry* entries;  // Динамический массив записей
    int capacity;    // Максимальный размер
    int size;        // Текущее количество записей

    // Ищет ключ и возвращает его индекс.
    // Если ключ отсутствует, возвращает -1.
    int findIndex(int key) {
        for (int i = 0; i < size; i++) {
            if (entries[i].key == key) {
                return i;
            }
        }

        return -1;
    }

    // Перемещает использованную запись в конец массива.
    void moveToEnd(int index) {
        Entry current = entries[index];

        for (int i = index; i < size - 1; i++) {
            entries[i] = entries[i + 1];
        }

        entries[size - 1] = current;
    }

public:
    // Создаёт пустой кэш.
    Cache() {
        entries = nullptr;
        capacity = 0;
        size = 0;
    }

    // Запрещаем копирование объекта с динамическим массивом.
    Cache(const Cache&) = delete;
    Cache& operator=(const Cache&) = delete;

    // Освобождает память.
    ~Cache() {
        delete[] entries;
    }

    // Устанавливает положительную ёмкость.
    // При изменении ёмкости прежние записи удаляются.
    bool setCapacity(int capacity) {
        if (capacity <= 0) {
            cout << "Ошибка: ёмкость должна быть больше нуля."
                << endl;
            return false;
        }

        Entry* newEntries = new Entry[capacity];

        delete[] entries;

        entries = newEntries;
        this->capacity = capacity;
        size = 0;

        return true;
    }

    // Возвращает максимальную ёмкость.
    int getCapacity() {
        return capacity;
    }

    // Возвращает текущее количество записей.
    int getSize() {
        return size;
    }

    // Добавляет запись или изменяет существующее значение.
    bool put(int key, int value) {
        if (capacity == 0) {
            cout << "Ошибка: сначала задайте ёмкость кэша."
                << endl;
            return false;
        }

        int index = findIndex(key);

        // Если ключ найден, обновляем значение.
        if (index != -1) {
            entries[index].value = value;
            moveToEnd(index);
            return true;
        }

        // Если кэш заполнен, удаляем первую запись.
        if (size == capacity) {
            for (int i = 0; i < size - 1; i++) {
                entries[i] = entries[i + 1];
            }

            size--;
        }

        // Добавляем новую запись в конец.
        entries[size].key = key;
        entries[size].value = value;
        size++;

        return true;
    }

    // Находит значение по ключу и перемещает запись в конец.
    // Возвращает false, если ключ не найден.
    bool get(int key, int& value) {
        int index = findIndex(key);

        if (index == -1) {
            return false;
        }

        value = entries[index].value;
        moveToEnd(index);

        return true;
    }

    // Выводит записи от самой давно использованной
    // до самой недавно использованной.
    void print() {
        cout << "Кэш: ";

        if (size == 0) {
            cout << "пуст";
        }
        else {
            for (int i = 0; i < size; i++) {
                cout << "(" << entries[i].key
                    << ", " << entries[i].value << ") ";
            }
        }

        cout << endl;
    }
};

int main() {
    Cache cache;

    cache.setCapacity(3);

    cache.put(1, 10);
    cache.put(2, 20);
    cache.put(3, 30);

    cout << "После добавления трёх записей:" << endl;
    cache.print();

    int value;

    if (cache.get(1, value)) {
        cout << "Значение ключа 1: " << value << endl;
    }

    cout << "После обращения к ключу 1:" << endl;
    cache.print();

    // При добавлении ключа 4 будет удалён ключ 2.
    cache.put(4, 40);

    cout << "После добавления ключа 4:" << endl;
    cache.print();

    if (!cache.get(2, value)) {
        cout << "Ключ 2 отсутствует в кэше." << endl;
    }

    // Создание динамического объекта.
    Cache* dynamicCache = new Cache;

    dynamicCache->setCapacity(2);
    dynamicCache->put(5, 50);
    dynamicCache->print();

    // Освобождение памяти динамического объекта.
    delete dynamicCache;

    return 0;
}
