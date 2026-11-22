// Задание 1, вариант 13.
// Вывести порядковый номер слова максимальной длины
// и номер позиции строки, с которой оно начинается.

#include "Lab6.h"
#include "ConsoleUtils.h"

#include <iostream>

using namespace std;

void FindLongestWord(const char* text, int& number, int& position,
                     int& length, int& startByte) {
    number = 0;
    position = 0;
    length = 0;
    startByte = 0;

    int i = 0;              // номер байта
    int symbol = 1;         // номер символа, считаем с единицы
    int currentNumber = 0;
    while (text[i] != '\0') {
        if (text[i] == ' ') {
            i++;
            symbol++;
            continue;
        }
        // Началось новое слово, идём до его конца
        currentNumber++;
        int wordStart = i;
        int wordLength = 0;
        while (text[i] != '\0' && text[i] != ' ') {
            i += SymbolBytes(text, i);
            wordLength++;
        }
        // При равной длине остаётся первое слово
        if (wordLength > length) {
            number = currentNumber;
            position = symbol;
            length = wordLength;
            startByte = wordStart;
        }
        symbol += wordLength;
    }
}

void Task1(char* text) {
    int number = 0;
    int position = 0;
    int length = 0;
    int startByte = 0;
    while (true) {
        ReadText(text, MAX_SYMBOLS);
        FindLongestWord(text, number, position, length, startByte);
        if (number > 0) {
            break;
        }
        PrintError("Ошибка: В тексте нет слов");
    }

    cout << "\n╭───────────────────────────────────────────────────────────────╮\n"
            "| Исходный текст и результат                                    |\n"
            "├───────────────────────────────────────────────────────────────┤\n"
            "| Текст: " << text << "\n"
            "| Самое длинное слово: ";
    for (int i = startByte; text[i] != '\0' && text[i] != ' '; i++) {
        cout << text[i];
    }
    cout << "\n| Длина слова: " << length << "\n"
            "| Порядковый номер слова: " << number << "\n"
            "| Начинается с позиции: " << position << "\n"
            "╰───────────────────────────────────────────────────────────────╯\n\n";
}
