// Задание 1, вариант 13.
// Перевод из дополнительного кода в прямой код.
// Сложность алгоритма: O(n), где n - количество бит.

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

void ReadAdditionalCode(char*& code, int& length) {
    while (true) {
        PrintFrame("Введите дополнительный код (первый бит - знаковый)");
        cout << "> ";
        ReadLine(code, length);                         // O(n)
        bool correct = length >= 2;
        for (int i = 0; i < length && correct; i++) {   // O(n)
            correct = code[i] == '0' || code[i] == '1';
        }
        if (correct) {
            return;
        }
        PrintError("Ошибка: Нужны только 0 и 1, не меньше двух бит");
        delete[] code;
    }
}

char* AdditionalToDirect(const char* code, int length) {
    char* direct = new char[length + 2];

    // Код 100...0 - наименьшее число, его модуль не помещается
    // в ту же разрядную сетку, поэтому добавляется один бит
    bool smallest = code[0] == '1';
    for (int i = 1; i < length && smallest; i++) {      // O(n)
        smallest = code[i] == '0';
    }

    int shift = smallest ? 1 : 0;
    direct[0] = code[0];
    for (int i = 0; i <= length; i++) {                 // O(n)
        direct[i + shift] = code[i];
    }
    // У положительных чисел прямой и дополнительный коды совпадают
    if (code[0] == '1' && !smallest) {
        InvertAndAddOne(direct, 1, length);             // O(n)
    }
    return direct;
}

void Task1(int systemBase) {
    char* code = nullptr;
    int length = 0;
    ReadAdditionalCode(code, length);                   // O(n)
    char* direct = AdditionalToDirect(code, length);    // O(n)

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Перевод из дополнительного кода в прямой                      |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Основание системы счисления: " << systemBase << "\n"
            "| Число " << (code[0] == '1' ? "отрицательное" : "положительное") << "\n";
    cout << "| Дополнительный код: " << code << "\n";    // O(n)
    cout << "| Прямой код:         " << direct << "\n";  // O(n)
    if (TextLength(direct) > length) {                  // O(n)
        cout << "| Модуль не поместился в сетку, добавлен один бит\n";
    }
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] code;
    delete[] direct;
}
