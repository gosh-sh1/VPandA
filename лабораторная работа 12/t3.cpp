#include <iostream>
#include <string>
#include <clocale>

using namespace std;

struct Student
{
    string name;
    double average;
};

int main()
{
    setlocale(LC_ALL, "Russian");
  
    int size;

    cout << "Введите количество студентов: ";
    cin >> size;

    if (size <= 0)
    {
        cout << "Ошибка: количество студентов должно быть положительным." << endl;
        return 1;
    }

    Student* students = new Student[size];

    for (int i = 0; i < size; i++)
    {
        cout << "Студент " << i + 1 << endl;

        cout << "Введите имя: ";
        cin >> students[i].name;

        cout << "Введите средний балл: ";
        cin >> students[i].average;
    }

    string searchName;
    cout << "Введите имя студента для поиска: ";
    cin >> searchName;

    bool found = false;

    for (int i = 0; i < size; i++)
    {
        if (students[i].name == searchName)
        {
            cout << "Студент найден." << endl;
            cout << "Имя: " << students[i].name << endl;
            cout << "Средний балл: " << students[i].average << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "Студент не найден." << endl;
    }

    // Сортировка по среднему баллу по убыванию.
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (students[j].average < students[j + 1].average)
            {
                Student temp = students[j];
                students[j] = students[j + 1];
                students[j + 1] = temp;
            }
        }
    }

    cout << endl << "Список студентов после сортировки:" << endl;

    for (int i = 0; i < size; i++)
    {
        cout << students[i].name
             << " — средний балл: "
             << students[i].average << endl;
    }

    delete[] students;
    students = nullptr;

    return 0;
}
