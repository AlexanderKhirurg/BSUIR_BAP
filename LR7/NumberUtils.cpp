// Общие функции для работы с числами, записанными в виде строк.
// Обозначения в комментариях: n - длина числа.

#include "Lab7.h"
#include "ConsoleUtils.h"

#include <cstdio>
#include <iostream>

using namespace std;

int TextLength(const char* text) {
    int length = 0;
    while (text[length] != '\0') {                      // O(n)
        length++;
    }
    return length;
}

// Массив каждый раз увеличивается вдвое, поэтому все копирования
// вместе занимают O(n), и весь ввод тоже O(n)
void ReadLine(char*& line, int& length) {
    StopIfInputEnded(cin);
    int capacity = 16;
    length = 0;
    line = new char[capacity];
    int c = cin.get();
    while (c != '\n' && c != EOF) {                     // O(n)
        if (c != '\r') {
            if (length + 1 == capacity) {
                capacity += capacity;
                char* bigger = new char[capacity];
                for (int i = 0; i < length; i++) {      // O(n)
                    bigger[i] = line[i];
                }
                delete[] line;
                line = bigger;
            }
            line[length] = (char)c;
            length++;
        }
        c = cin.get();
    }
    line[length] = '\0';
}

int DigitValue(const char* number, int index) {
    char c = number[index];
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    if (c >= 'A' && c <= 'Z') {
        return c - 'A' + 10;
    }
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 10;
    }
    return -1;
}

char DigitSymbol(int value) {
    if (value < 10) {
        return (char)('0' + value);
    }
    return (char)('A' + value - 10);
}

void NormalizeNumber(char* number) {
    bool negative = number[0] == '-';
    int from = (number[0] == '-' || number[0] == '+') ? 1 : 0;
    while (number[from] == '0' && number[from + 1] != '\0') {   // O(n)
        from++;
    }
    if (number[from] == '0') {
        negative = false;           // минус у нуля не нужен
    }
    int to = 0;
    if (negative) {
        number[to] = '-';
        to++;
    }
    while (number[from] != '\0') {                      // O(n)
        number[to] = number[from];
        to++;
        from++;
    }
    number[to] = '\0';
}

void ReadNumber(const char* prompt, char*& number, int base) {
    while (true) {
        PrintFrame(prompt);
        cout << "> ";
        int length = 0;
        ReadLine(number, length);                       // O(n)

        int begin = (number[0] == '-' || number[0] == '+') ? 1 : 0;
        bool correct = length > begin;
        for (int i = begin; i < length && correct; i++) {   // O(n)
            int value = DigitValue(number, i);
            correct = value >= 0 && value < base;
            if (correct) {
                number[i] = DigitSymbol(value);     // буквы делаем большими
            }
        }
        if (correct) {
            NormalizeNumber(number);                    // O(n)
            return;
        }
        PrintError("Ошибка: Это не целое число в нужной системе счисления");
        delete[] number;
    }
}

void InvertAndAddOne(char* bits, int begin, int length) {
    for (int i = begin; i < length; i++) {              // O(n)
        bits[i] = bits[i] == '0' ? '1' : '0';
    }
    // Прибавляем единицу: 1 превращается в 0, пока не встретится 0
    int i = length - 1;
    while (i >= begin && bits[i] == '1') {              // O(n)
        bits[i] = '0';
        i--;
    }
    if (i >= begin) {
        bits[i] = '1';
    }
}
