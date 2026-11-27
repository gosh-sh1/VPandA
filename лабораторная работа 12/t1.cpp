#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");
    
    int size;

    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0)
    {
        cout << "Ошибка: размер должен быть положительным." << endl;
        return 1;
    }

    int* arr = new int[size];

    cout << "Введите элементы массива:" << endl;
    for (int i = 0; i < size; i++)
    {
        cin >> arr[i];
    }

    int threshold;
    cout << "Введите пороговое число: ";
    cin >> threshold;

    int count = 0;

    for (int i = 0; i < size; i++)
    {
        if (arr[i] < threshold)
        {
            count++;
        }
    }

    cout << "Исходный массив: ";
    for (int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
    cout << "Количество элементов меньше "
         << threshold << ": " << count << endl;

    delete[] arr;
    arr = nullptr;

    return 0;
}
