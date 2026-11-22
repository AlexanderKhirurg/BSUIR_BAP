// Задание 2, вариант 13.
// Сумма двоичных чисел, заданных в естественной форме.
// Сложение выполняется в дополнительном коде.
// Сложность алгоритма: O(n), где n - длина большего числа.

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

// Перевод числа вида -101 в дополнительный код из width бит
char* NaturalToAdditional(const char* number, int width) {
    int begin = number[0] == '-' ? 1 : 0;
    int length = TextLength(number);                    // O(n)
    char* code = new char[width + 1];
    code[width] = '\0';
    for (int i = width - 1, j = length - 1; i >= 0; i--, j--) { // O(n)
        code[i] = j >= begin ? number[j] : '0';
    }
    if (number[0] == '-') {
        InvertAndAddOne(code, 0, width);                // O(n)
    }
    return code;
}

// Сложение кодов, перенос из знакового разряда отбрасывается
char* AddAdditional(const char* first, const char* second, int width) {
    char* sum = new char[width + 1];
    sum[width] = '\0';
    int carry = 0;
    for (int i = width - 1; i >= 0; i--) {              // O(n)
        int bits = (first[i] - '0') + (second[i] - '0') + carry;
        sum[i] = (char)('0' + (bits & 1));
        carry = bits >> 1;
    }
    return sum;
}

char* AdditionalToNatural(const char* code, int width) {
    // Один символ под знак и один под конец строки
    char* number = new char[width + 2];
    number[0] = code[0] == '1' ? '-' : '+';
    for (int i = 0; i <= width; i++) {                  // O(n)
        number[i + 1] = code[i];
    }
    if (code[0] == '1') {
        InvertAndAddOne(number, 1, width + 1);          // O(n)
    }
    NormalizeNumber(number);                            // O(n)
    return number;
}

void Task2(int systemBase) {
    char* first = nullptr;
    char* second = nullptr;
    ReadNumber("Введите первое двоичное число (например, -101)", first, systemBase);    // O(n)
    ReadNumber("Введите второе двоичное число", second, systemBase);                    // O(n)

    int firstLength = TextLength(first);                // O(n)
    int secondLength = TextLength(second);              // O(n)
    // Два запасных разряда: под знак и под перенос
    int width = (firstLength > secondLength ? firstLength : secondLength) + 2;

    char* firstCode = NaturalToAdditional(first, width);        // O(n)
    char* secondCode = NaturalToAdditional(second, width);      // O(n)
    char* sumCode = AddAdditional(firstCode, secondCode, width);    // O(n)
    char* sum = AdditionalToNatural(sumCode, width);            // O(n)

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Сложение в дополнительном коде                                |\n"
            "├───────────────────────────────────────────────────────────────┤\n";
    cout << "| Первое число:    " << first << "\n";         // O(n)
    cout << "| Второе число:    " << second << "\n";        // O(n)
    cout << "| Код первого:     " << firstCode << "\n";     // O(n)
    cout << "| Код второго:     " << secondCode << "\n";    // O(n)
    cout << "| Код суммы:       " << sumCode << "\n";       // O(n)
    cout << "| Сумма:           " << sum << "\n";           // O(n)
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] first;
    delete[] second;
    delete[] firstCode;
    delete[] secondCode;
    delete[] sumCode;
    delete[] sum;
}
