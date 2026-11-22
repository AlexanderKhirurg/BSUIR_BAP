// Задание 3.
// Сложение и вычитание чисел в заданной системе счисления
// столбиком, без перевода в другую систему.
// Сложность алгоритма: O(n), где n - длина большего числа.

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

// Сравнение чисел без знака: 1 - первое больше, -1 - меньше, 0 - равны
int CompareMagnitudes(const char* first, const char* second) {
    int firstLength = TextLength(first);                // O(n)
    int secondLength = TextLength(second);              // O(n)
    if (firstLength != secondLength) {
        return firstLength > secondLength ? 1 : -1;
    }
    for (int i = 0; i < firstLength; i++) {             // O(n)
        int difference = DigitValue(first, i) - DigitValue(second, i);
        if (difference != 0) {
            return difference > 0 ? 1 : -1;
        }
    }
    return 0;
}

// Складывает числа без знака и ставит результату нужный знак
char* AddMagnitudes(const char* first, const char* second, int base, bool negative) {
    int i = TextLength(first) - 1;                      // O(n)
    int j = TextLength(second) - 1;                     // O(n)
    int size = (i > j ? i : j) + 2;         // с местом под перенос
    char* result = new char[size + 2];      // ещё знак и конец строки
    result[0] = negative ? '-' : '+';
    result[size + 1] = '\0';
    int carry = 0;
    for (int k = size; k >= 1; k--) {                   // O(n)
        int sum = carry;
        if (i >= 0) {
            sum += DigitValue(first, i);
        }
        if (j >= 0) {
            sum += DigitValue(second, j);
        }
        carry = sum >= base ? 1 : 0;
        result[k] = DigitSymbol(carry == 1 ? sum - base : sum);
        i--;
        j--;
    }
    NormalizeNumber(result);                            // O(n)
    return result;
}

// Вычитает из большего числа без знака меньшее
char* SubtractMagnitudes(const char* first, const char* second, int base, bool negative) {
    int size = TextLength(first);                       // O(n)
    int j = TextLength(second) - 1;                     // O(n)
    char* result = new char[size + 2];
    result[0] = negative ? '-' : '+';
    result[size + 1] = '\0';
    int borrow = 0;
    for (int i = size - 1; i >= 0; i--) {               // O(n)
        int difference = DigitValue(first, i) - borrow;
        if (j >= 0) {
            difference -= DigitValue(second, j);
        }
        borrow = difference < 0 ? 1 : 0;
        result[i + 1] = DigitSymbol(borrow == 1 ? difference + base : difference);
        j--;
    }
    NormalizeNumber(result);                            // O(n)
    return result;
}

char* AddNumbers(const char* first, const char* second, int base) {
    bool firstNegative = first[0] == '-';
    bool secondNegative = second[0] == '-';
    // Пропускаем минус, дальше работаем только с цифрами
    const char* a = firstNegative ? first + 1 : first;
    const char* b = secondNegative ? second + 1 : second;
    if (firstNegative == secondNegative) {
        return AddMagnitudes(a, b, base, firstNegative);        // O(n)
    }
    if (CompareMagnitudes(a, b) >= 0) {                         // O(n)
        return SubtractMagnitudes(a, b, base, firstNegative);   // O(n)
    }
    return SubtractMagnitudes(b, a, base, secondNegative);      // O(n)
}

char* SubtractNumbers(const char* first, const char* second, int base) {
    bool firstNegative = first[0] == '-';
    bool secondNegative = second[0] == '-';
    const char* a = firstNegative ? first + 1 : first;
    const char* b = secondNegative ? second + 1 : second;
    if (firstNegative != secondNegative) {
        return AddMagnitudes(a, b, base, firstNegative);        // O(n)
    }
    if (CompareMagnitudes(a, b) >= 0) {                         // O(n)
        return SubtractMagnitudes(a, b, base, firstNegative);   // O(n)
    }
    return SubtractMagnitudes(b, a, base, !firstNegative);      // O(n)
}

int ReadBase(int maxBase) {
    while (true) {
        PrintFrame("Введите основание системы счисления (от 2 до 36)");
        int base = ReadMenuChoice(maxBase);
        if (base >= 2) {
            return base;
        }
        PrintError("Ошибка: Основание должно быть не меньше 2");
    }
}

void Task3(int maxBase) {
    int base = ReadBase(maxBase);
    char* first = nullptr;
    char* second = nullptr;
    ReadNumber("Введите первое число", first, base);    // O(n)
    ReadNumber("Введите второе число", second, base);   // O(n)
    char* sum = AddNumbers(first, second, base);                // O(n)
    char* difference = SubtractNumbers(first, second, base);    // O(n)

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Сложение и вычитание                                          |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Основание: " << base << "\n";
    cout << "| Первое число: " << first << "\n";        // O(n)
    cout << "| Второе число: " << second << "\n";       // O(n)
    cout << "| Сумма:        " << sum << "\n";          // O(n)
    cout << "| Разность:     " << difference << "\n";   // O(n)
    cout << "╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] first;
    delete[] second;
    delete[] sum;
    delete[] difference;
}
