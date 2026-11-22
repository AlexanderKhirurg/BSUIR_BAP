// Задание 3, вариант 13.
// Определить все символы, входящие в строку.
// Стандартные функции работы со строками не используются.

#include "Lab6.h"

#include <iostream>

using namespace std;

// Записывает в positions начало первого вхождения каждого символа
int FindUniqueSymbols(const char* text, int* positions) {
    int count = 0;
    for (int i = 0; text[i] != '\0'; i += SymbolBytes(text, i)) {
        bool found = false;
        for (int j = 0; j < count && !found; j++) {
            found = SymbolCode(text, i) == SymbolCode(text, positions[j]);
        }
        if (!found) {
            positions[count] = i;
            count++;
        }
    }
    return count;
}

void PrintSymbol(const char* text, int index) {
    if (text[index] == ' ') {
        cout << "«пробел»";
        return;
    }
    cout << "«";
    int bytes = SymbolBytes(text, index);
    for (int i = 0; i < bytes; i++) {
        cout << text[index + i];
    }
    cout << "»";
}

void Task3(char* text) {
    ReadText(text, MAX_SYMBOLS);
    int* positions = new int[MAX_SYMBOLS];
    int count = FindUniqueSymbols(text, positions);

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Исходный текст и результат                                    |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Строка: " << text << "\n"
            "| Различных символов: " << count << "\n"
            "| Строка состоит из символов: ";
    for (int i = 0; i < count; i++) {
        if (i > 0) {
            cout << (i + 1 == count ? " и " : ", ");
        }
        PrintSymbol(text, positions[i]);
    }
    cout << "\n╰───────────────────────────────────────────────────────────────╯\n\n";

    delete[] positions;
}
