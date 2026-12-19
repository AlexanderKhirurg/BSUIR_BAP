#include <iostream>

using namespace std;

void printMemory(int step, int a, int b, int temp) {
    if (step == 0) {
        cout << "Начальное состояние памяти:\n";
    } else {
        cout << "После шага " << step << ":\n";
    }
    cout << "  Ячейка A    (адрес: " << &a << ") = " << a << "\n";
    cout << "  Ячейка B    (адрес: " << &b << ") = " << b << "\n";
    cout << "  Ячейка TEMP (адрес: " << &temp << ") = " << temp << "\n";
    cout << "-------------------------------------------\n";
}

int main() {

    int a = 0;
    int b = 0;
    int temp = 0;

    cout << "Введите первое целое число (A): ";
    cin >> a;
    cout << "Введите второе целое число (B): ";
    cin >> b;
    cout << "\n";

    printMemory(0, a, b, temp);

    temp = a;
    printMemory(1, a, b, temp);

    a = b;
    printMemory(2, a, b, temp);

    b = temp;
    printMemory(3, a, b, temp);

    cout << "Алгоритм успешно завершен!\n";

    return 0;
}
